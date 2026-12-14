#include "ft8_engine.h"
#include "qmx_cat.h"
#include "qmx_usb_host.h"
#include "time_sync.h"
#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <Arduino.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <common/monitor.h>
#include <ft8/decode.h>
#include <ft8/encode.h>
#include <ft8/message.h>
#include <ft8/constants.h>

namespace {

// 6 kHz lock-free audio ring buffer (2048 floats = 8 KB = 0.34 s headroom)
constexpr size_t kFt8RingSize = 2048;
static float*            s_ring6k     = nullptr;
static volatile uint32_t s_ring_head  = 0;
static volatile uint32_t s_ring_tail  = 0;

// ft8_lib monitor & frame accumulator (6000 Hz -> 960 samples/block FT8, 288 samples/block FT4)
constexpr int            kFt8SampleRate = 6000;
constexpr int            kMaxBlockSize  = 960;
static monitor_t         s_mon;
static bool              s_mon_ready    = false;
static ftx_protocol_t    s_mon_proto    = FTX_PROTOCOL_FT8;
static volatile bool     s_reconfig_req = false;
static ftx_protocol_t    s_target_proto = FTX_PROTOCOL_FT8;

static float             s_frame_buf[kMaxBlockSize];
static int               s_frame_pos    = 0;

// Compact 64-entry callsign hash table for ft8_lib non-standard callsigns
constexpr int kHashTableSize = 64;
struct HashEntry {
    uint32_t n22;
    char     call[12];
};
static HashEntry s_hash_tbl[kHashTableSize];
static int       s_hash_next = 0;

static void hash_save(const char* callsign, uint32_t n22) {
    if (!callsign || !callsign[0]) return;
    for (int i = 0; i < kHashTableSize; ++i) {
        if (s_hash_tbl[i].n22 == n22 && strcmp(s_hash_tbl[i].call, callsign) == 0) {
            return;
        }
    }
    s_hash_tbl[s_hash_next].n22 = n22;
    strncpy(s_hash_tbl[s_hash_next].call, callsign, sizeof(s_hash_tbl[0].call) - 1);
    s_hash_tbl[s_hash_next].call[sizeof(s_hash_tbl[0].call) - 1] = '\0';
    s_hash_next = (s_hash_next + 1) % kHashTableSize;
}

static bool hash_lookup(ftx_callsign_hash_type_t type, uint32_t hash, char* callsign) {
    for (int i = 0; i < kHashTableSize; ++i) {
        if (!s_hash_tbl[i].call[0]) continue;
        uint32_t v = s_hash_tbl[i].n22;
        bool match = false;
        if (type == FTX_CALLSIGN_HASH_22_BITS)      match = (v == hash);
        else if (type == FTX_CALLSIGN_HASH_12_BITS) match = ((v >> 10) == hash);
        else if (type == FTX_CALLSIGN_HASH_10_BITS) match = ((v >> 12) == hash);
        if (match) {
            strcpy(callsign, s_hash_tbl[i].call);
            return true;
        }
    }
    return false;
}

static ftx_callsign_hash_interface_t s_hash_if = {
    .lookup_hash = hash_lookup,
    .save_hash   = hash_save
};

static bool init_monitor_for_proto(ftx_protocol_t proto) {
    if (s_mon_ready) {
        monitor_free(&s_mon);
        s_mon_ready = false;
    }
    monitor_config_t cfg = {
        .f_min       = FT8_F_MIN_HZ,
        .f_max       = FT8_F_MAX_HZ,
        .sample_rate = kFt8SampleRate,
        .time_osr    = FT8_TIME_OSR,
        .freq_osr    = FT8_FREQ_OSR,
        .protocol    = proto
    };
    monitor_init(&s_mon, &cfg);
    s_mon_proto = proto;
    s_mon_ready = (s_mon.wf.mag != nullptr && s_mon.fft_cfg != nullptr);
    s_frame_pos = 0;
    return s_mon_ready;
}

static int split_tokens(const char* text, char tok[4][16]) {
    int count = 0;
    const char* p = text;
    while (*p && count < 4) {
        while (*p == ' ') p++;
        if (!*p) break;
        int len = 0;
        while (*p && *p != ' ' && len < 15) {
            tok[count][len++] = (char)toupper((unsigned char)*p++);
        }
        tok[count][len] = '\0';
        count++;
    }
    return count;
}

static bool is_grid4(const char* s) {
    return strlen(s) == 4 &&
           s[0] >= 'A' && s[0] <= 'R' &&
           s[1] >= 'A' && s[1] <= 'R' &&
           isdigit((unsigned char)s[2]) &&
           isdigit((unsigned char)s[3]);
}

static bool is_snr_token(const char* s, bool* has_r, int8_t* val) {
    const char* p = s;
    bool r = false;
    if (*p == 'R') { r = true; p++; }
    if ((*p == '+' || *p == '-') && isdigit((unsigned char)p[1]) && isdigit((unsigned char)p[2]) && p[3] == '\0') {
        int v = atoi(p);
        if (has_r) *has_r = r;
        if (val)   *val   = (int8_t)v;
        return true;
    }
    return false;
}

// Extract transmitting station's callsign from a decoded FT8/FT4 message for Worked-B4 lookup
static void extract_sender_call(const char* text, char* out_call, size_t out_len) {
    out_call[0] = '\0';
    char tok[4][16];
    int n = split_tokens(text, tok);
    if (n < 2) return;
    const char* sender = nullptr;
    if (strcmp(tok[0], "CQ") == 0) {
        // "CQ CALL GRID" or "CQ POTA CALL GRID"
        sender = (n >= 4) ? tok[2] : tok[1];
    } else {
        sender = tok[1];
    }
    if (sender) {
        strncpy(out_call, sender, out_len - 1);
        out_call[out_len - 1] = '\0';
    }
}

// Auto-QSO state progression when a decoded message is addressed to MYCALL
static void handle_qso_auto_advance(const Ft8DecodedMsg& m) {
    if (!m.is_for_me || !g_app.cfg.ft8_auto_seq) return;

    char tok[4][16];
    int n = split_tokens(m.text, tok);
    if (n < 2) return;

    char mycall[12];
    app_state_lock();
    strncpy(mycall, g_app.cfg.callsign, sizeof(mycall) - 1);
    mycall[sizeof(mycall) - 1] = '\0';
    app_state_unlock();

    if (strcmp(tok[0], mycall) != 0) return;
    const char* their = tok[1];
    const char* extra = (n >= 3) ? tok[2] : "";

    bool   has_r  = false;
    int8_t rpt    = 0;
    bool   is_rpt = is_snr_token(extra, &has_r, &rpt);
    bool   log_now = false;

    app_state_lock();
    if (g_app.qso_step == QsoStep::CALL_CQ || strcmp(g_app.dx_call, their) == 0 || g_app.dx_call[0] == '\0') {
        strncpy(g_app.dx_call, their, sizeof(g_app.dx_call) - 1);
        g_app.dx_call[sizeof(g_app.dx_call) - 1] = '\0';
        g_app.dx_snr_rx = m.snr;
        g_app.cfg.ft8_tx_even = (m.slot_parity == 1);
        g_app.ft8_tx_cycles = 0;

        if (strcmp(extra, "RR73") == 0 || strcmp(extra, "RRR") == 0) {
            g_app.qso_step = QsoStep::SEND_73;
            g_app.ft8_tx_enabled = true;
            log_now = true;
        } else if (strcmp(extra, "73") == 0) {
            g_app.qso_step = QsoStep::IDLE;
            g_app.ft8_tx_enabled = false;
            log_now = true;
        } else if (is_rpt && has_r) {
            g_app.dx_snr_tx = rpt;
            g_app.qso_step  = QsoStep::SEND_RR73;
            g_app.ft8_tx_enabled = true;
            log_now = true;
        } else if (is_rpt && !has_r) {
            g_app.dx_snr_tx = rpt;
            g_app.qso_step  = QsoStep::SEND_RRPT;
            g_app.ft8_tx_enabled = true;
        } else if (is_grid4(extra)) {
            strncpy(g_app.dx_grid, extra, sizeof(g_app.dx_grid) - 1);
            g_app.dx_grid[sizeof(g_app.dx_grid) - 1] = '\0';
            g_app.qso_step = QsoStep::SEND_RPT;
            g_app.ft8_tx_enabled = true;
        }
    }
    app_state_unlock();

    ft8_engine_build_tx_message();

    if (log_now) {
        const char* mode_str = m.is_ft4 ? "FT4" : "FT8";
        storage_log_qso_adif(g_app.dx_call, g_app.dx_grid, g_app.radio_freq_hz,
                             mode_str, g_app.dx_snr_rx, g_app.dx_snr_tx);
    }
}

static void push_decoded_msg(const Ft8DecodedMsg& m) {
    app_state_lock();
    g_app.ft8_msgs[g_app.ft8_msg_head] = m;
    g_app.ft8_msg_head = (g_app.ft8_msg_head + 1) % FT8_MAX_HISTORY;
    if (g_app.ft8_msg_count < FT8_MAX_HISTORY) g_app.ft8_msg_count++;
    g_app.ft8_decoded_total++;
    g_app.ui_dirty = true;
    app_state_unlock();

    handle_qso_auto_advance(m);
}

static float compute_median(float* arr, int n) {
    // Simple insertion sort for small n (<= FT8_MAX_DECODED_MSGS)
    for (int i = 1; i < n; ++i) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    if (n & 1) return arr[n / 2];
    return 0.5f * (arr[n / 2 - 1] + arr[n / 2]);
}

// Run ft8_lib decode on the accumulated FT8 or FT4 slot waterfall
static void run_ftx_decode(uint8_t slot_parity) {
    int min_blocks = (s_mon_proto == FTX_PROTOCOL_FT4) ? 40 : 25;
    if (!s_mon_ready || s_mon.wf.num_blocks < min_blocks) return;

    g_app.ft8_decoding = true;
    g_app.ui_dirty = true;

    static ftx_candidate_t candidates[FT8_MAX_CANDIDATES];
    static uint16_t seen_hashes[FT8_MAX_DECODED_MSGS];
    static float    slot_dts[FT8_MAX_DECODED_MSGS];
    int seen_cnt = 0;

    int num_cands = ftx_find_candidates(&s_mon.wf, FT8_MAX_CANDIDATES, candidates, 10);

    char mycall[12];
    uint8_t cur_band;
    app_state_lock();
    strncpy(mycall, g_app.cfg.callsign, sizeof(mycall) - 1);
    mycall[sizeof(mycall) - 1] = '\0';
    cur_band = g_app.cfg.band_idx;
    app_state_unlock();

    uint32_t utc_now = time_sync_utc_seconds();
    bool is_ft4 = (s_mon_proto == FTX_PROTOCOL_FT4);

    for (int i = 0; i < num_cands && seen_cnt < FT8_MAX_DECODED_MSGS; ++i) {
        const ftx_candidate_t* cand = &candidates[i];
        ftx_message_t message;
        ftx_decode_status_t status;
        if (!ftx_decode_candidate(&s_mon.wf, cand, FT8_LDPC_ITERATIONS, &message, &status)) {
            continue;
        }

        bool dup = false;
        for (int j = 0; j < seen_cnt; ++j) {
            if (seen_hashes[j] == message.hash) { dup = true; break; }
        }
        if (dup) continue;
        seen_hashes[seen_cnt] = message.hash;

        char text[FTX_MAX_MESSAGE_LENGTH + 2];
        ftx_message_offsets_t offsets;
        if (ftx_message_decode(&message, &s_hash_if, text, &offsets) != FTX_MESSAGE_RC_OK) {
            continue;
        }

        float freq_hz = (s_mon.min_bin + cand->freq_offset + (float)cand->freq_sub / s_mon.wf.freq_osr) / s_mon.symbol_period;
        float dt_sec  = (cand->time_offset + (float)cand->time_sub / s_mon.wf.time_osr) * s_mon.symbol_period - 0.5f;
        int snr_db    = (int)(cand->score * 0.5f - 24.0f);
        if (snr_db < -24) snr_db = -24;
        if (snr_db > +20) snr_db = +20;

        slot_dts[seen_cnt++] = dt_sec;

        char sender[12];
        extract_sender_call(text, sender, sizeof(sender));

        Ft8DecodedMsg m = {};
        m.timestamp_sec = utc_now;
        m.snr           = (int8_t)snr_db;
        m.dt            = dt_sec;
        m.freq_hz       = (uint16_t)freq_hz;
        m.slot_parity   = slot_parity;
        m.is_ft4        = is_ft4;
        strncpy(m.text, text, sizeof(m.text) - 1);
        m.text[sizeof(m.text) - 1] = '\0';
        m.is_cq        = (strncmp(m.text, "CQ ", 3) == 0);
        m.is_for_me    = (mycall[0] != '\0' && strstr(m.text, mycall) != nullptr && !m.is_cq);
        m.is_worked_b4 = (sender[0] != '\0' && storage_is_worked_b4(sender, cur_band));

        push_decoded_msg(m);

        if ((i & 3) == 3) vTaskDelay(1);
    }

    // Update Auto-DT median offset for GPS-free clock synchronization
    if (seen_cnt > 0) {
        float med = compute_median(slot_dts, seen_cnt);
        app_state_lock();
        g_app.ft8_median_dt    = med;
        g_app.ft8_median_dt_ok = true;
        app_state_unlock();
    }

    g_app.ft8_decoding = false;
    g_app.ui_dirty = true;
}

// Execute a full FT8 (79 sym @ 160ms) or FT4 (105 sym @ 48ms) TX via QMX+ CAT TA;
static void run_ftx_tx(bool is_ft4) {
    if (!qmx_usb_is_cat_ready()) {
        app_set_toast("TX Failed: No QMX+ CAT", 2000);
        g_app.ft8_tx_enabled = false;
        return;
    }

    char tx_text[36];
    float base_hz = 1500.0f;
    app_state_lock();
    strncpy(tx_text, g_app.ft8_tx_msg, sizeof(tx_text) - 1);
    tx_text[sizeof(tx_text) - 1] = '\0';
    base_hz = (float)g_app.cfg.ft8_tx_hz;
    app_state_unlock();

    if (tx_text[0] == '\0') return;

    ftx_message_t msg;
    ftx_message_init(&msg);
    if (ftx_message_encode(&msg, &s_hash_if, tx_text) != FTX_MESSAGE_RC_OK) {
        app_set_toast("FTx Encode Error!", 2200);
        g_app.ft8_tx_enabled = false;
        return;
    }

    uint8_t tones[FT4_NN]; // 105 >= 79
    int     num_sym;
    int64_t sym_us;
    float   tone_spacing;
    float   slot_sec;

    if (is_ft4) {
        ft4_encode(msg.payload, tones);
        num_sym      = FT4_NN;
        sym_us       = FT4_SYMBOL_US;
        tone_spacing = FT4_TONE_SPACING_HZ;
        slot_sec     = FT4_SLOT_TIME;
    } else {
        ft8_encode(msg.payload, tones);
        num_sym      = FT8_NN;
        sym_us       = 160000LL;
        tone_spacing = FT8_TONE_SPACING_HZ;
        slot_sec     = FT8_SLOT_TIME;
    }

    // Wait until standard TX start offset (+0.48s into the slot)
    while (time_sync_slot_elapsed_sec_for(slot_sec) < 0.48f &&
           g_app.ft8_tx_enabled && is_ftx_mode(g_app.cfg.mode)) {
        vTaskDelay(pdMS_TO_TICKS(5));
    }
    if (!g_app.ft8_tx_enabled || !is_ftx_mode(g_app.cfg.mode)) return;

    g_app.ft8_tx_active    = true;
    g_app.ft8_tx_symbol    = 0;
    g_app.ft8_tx_total_sym = (uint8_t)num_sym;
    g_app.ui_dirty         = true;

    qmx_cat_tx_on();
    vTaskDelay(pdMS_TO_TICKS(5));

    const int64_t t_start_us = esp_timer_get_time();
    for (int sym = 0; sym < num_sym; ++sym) {
        if (!g_app.ft8_tx_enabled || g_app.swr_tripped ||
            !qmx_usb_is_cat_ready() || !is_ftx_mode(g_app.cfg.mode)) {
            break;
        }
        g_app.ft8_tx_symbol = (uint8_t)sym;
        float tone_hz = base_hz + (float)tones[sym] * tone_spacing;
        qmx_cat_set_tone(tone_hz);

        int64_t target_us = t_start_us + (int64_t)(sym + 1) * sym_us;
        while (true) {
            if (g_app.swr_tripped || !g_app.ft8_tx_enabled) break;
            int64_t rem = target_us - esp_timer_get_time();
            if (rem <= 0) break;
            if (rem > 12000) {
                vTaskDelay(pdMS_TO_TICKS((rem - 4000) / 1000));
            } else if (rem > 1000) {
                vTaskDelay(1);
            } else {
                delayMicroseconds((uint32_t)rem);
                break;
            }
        }
    }

    qmx_cat_tone_off_and_rx();

    app_state_lock();
    g_app.ft8_tx_active = false;
    g_app.ft8_tx_symbol = 0;
    g_app.ft8_tx_cycles++;
    if (g_app.qso_step == QsoStep::SEND_73) {
        g_app.qso_step = QsoStep::IDLE;
        g_app.ft8_tx_enabled = false;
    } else if (g_app.ft8_tx_cycles >= 6) {
        g_app.ft8_tx_enabled = false;
        g_app.qso_step = QsoStep::IDLE;
    }
    g_app.ui_dirty = true;
    app_state_unlock();
}

// Background FT8/FT4 DSP + Slot Scheduler Task (Core 0)
static void ftx_task(void* arg) {
    uint32_t last_slot    = 0xFFFFFFFFU;
    bool     decoded_this = false;
    bool     tx_done_this = false;

    while (true) {
        // Handle safe protocol switch (FT8 <-> FT4) on this task's thread
        if (s_reconfig_req) {
            s_reconfig_req = false;
            ftx_protocol_t target = s_target_proto;
            if (target != s_mon_proto || !s_mon_ready) {
                init_monitor_for_proto(target);
            } else if (s_mon_ready) {
                monitor_reset(&s_mon);
            }
            s_ring_tail  = s_ring_head;
            s_frame_pos  = 0;
            last_slot    = 0xFFFFFFFFU;
            decoded_this = false;
            tx_done_this = false;
        }

        OpMode cur_mode = g_app.cfg.mode;
        if (!is_ftx_mode(cur_mode)) {
            s_ring_tail = s_ring_head;
            s_frame_pos = 0;
            vTaskDelay(pdMS_TO_TICKS(50));
            continue;
        }

        bool  is_ft4      = (cur_mode == OpMode::FT4);
        float slot_sec    = is_ft4 ? FT4_SLOT_TIME : FT8_SLOT_TIME;
        float dec_trig_s  = is_ft4 ? FT4_DECODE_TRIGGER_S : FT8_DECODE_TRIGGER_S;
        int   max_blocks  = is_ft4 ? FT4_MAX_BLOCKS : FT8_MAX_BLOCKS;
        int   block_size  = s_mon_ready ? s_mon.block_size : (is_ft4 ? 288 : 960);

        uint32_t cur_slot    = time_sync_slot_index_for(slot_sec);
        uint8_t  slot_parity = time_sync_slot_parity_for(slot_sec);
        float    elapsed     = time_sync_slot_elapsed_sec_for(slot_sec);

        if (cur_slot != last_slot) {
            last_slot    = cur_slot;
            decoded_this = false;
            tx_done_this = false;
            s_frame_pos  = 0;
            if (s_mon_ready) monitor_reset(&s_mon);
            g_app.ui_dirty = true;
        }

        uint8_t my_parity = g_app.cfg.ft8_tx_even ? 0 : 1;
        if (g_app.ft8_tx_enabled && !tx_done_this && slot_parity == my_parity && elapsed < 1.0f) {
            tx_done_this = true;
            run_ftx_tx(is_ft4);
            s_ring_tail = s_ring_head;
            s_frame_pos = 0;
            continue;
        }

        bool got_data = false;
        while (s_ring_tail != s_ring_head) {
            float sample = s_ring6k[s_ring_tail];
            s_ring_tail = (s_ring_tail + 1) % kFt8RingSize;
            got_data = true;

            if (!decoded_this && !g_app.ft8_tx_active && s_mon_ready && s_mon.wf.num_blocks < max_blocks) {
                s_frame_buf[s_frame_pos++] = sample;
                if (s_frame_pos >= block_size) {
                    monitor_process(&s_mon, s_frame_buf);
                    s_frame_pos = 0;
                }
            }
        }

        if (!decoded_this && !tx_done_this && elapsed >= dec_trig_s) {
            decoded_this = true;
            run_ftx_decode(slot_parity);
            if (s_mon_ready) monitor_reset(&s_mon);
            s_frame_pos = 0;
        }

        if (!got_data) {
            vTaskDelay(pdMS_TO_TICKS(8));
        }
    }
}

} // namespace

bool ft8_engine_init() {
    s_ring6k = (float*)calloc(kFt8RingSize, sizeof(float));
    if (!s_ring6k) return false;

    ftx_protocol_t init_proto = (g_app.cfg.mode == OpMode::FT4)
                                    ? FTX_PROTOCOL_FT4
                                    : FTX_PROTOCOL_FT8;
    if (!init_monitor_for_proto(init_proto)) return false;

    ft8_engine_build_tx_message();
    xTaskCreatePinnedToCore(ftx_task, "ftx_dsp", 8192, nullptr, 2, nullptr, 0);
    return true;
}

void ft8_engine_reconfigure_protocol(OpMode mode) {
    if (!is_ftx_mode(mode)) return;
    s_target_proto = (mode == OpMode::FT4) ? FTX_PROTOCOL_FT4 : FTX_PROTOCOL_FT8;
    s_reconfig_req = true;
}

void ft8_engine_push_6k(const float* samples, size_t count) {
    if (!s_ring6k || !samples) return;
    for (size_t i = 0; i < count; ++i) {
        uint32_t next = (s_ring_head + 1) % kFt8RingSize;
        if (next != s_ring_tail) {
            s_ring6k[s_ring_head] = samples[i];
            s_ring_head = next;
        }
    }
}

const char* ft8_engine_cq_mod_str(uint8_t mod) {
    switch ((CqModifier)mod) {
        case CqModifier::DX:   return "DX";
        case CqModifier::POTA: return "POTA";
        case CqModifier::SOTA: return "SOTA";
        case CqModifier::NONE:
        default:               return "";
    }
}

void ft8_engine_cycle_cq_modifier() {
    app_state_lock();
    g_app.cfg.cq_modifier = (uint8_t)((g_app.cfg.cq_modifier + 1) % 4);
    uint8_t m = g_app.cfg.cq_modifier;
    app_state_unlock();

    storage_save_config(&g_app.cfg);
    ft8_engine_build_tx_message();

    char toast[28];
    const char* s = ft8_engine_cq_mod_str(m);
    if (s[0]) snprintf(toast, sizeof(toast), "CQ Type: CQ %s", s);
    else      snprintf(toast, sizeof(toast), "CQ Type: Standard CQ");
    app_set_toast(toast, 1800);
}

void ft8_engine_build_tx_message() {
    app_state_lock();
    const char* my   = g_app.cfg.callsign;
    const char* grid = g_app.cfg.grid;
    const char* dx   = g_app.dx_call;
    const char* mod  = ft8_engine_cq_mod_str(g_app.cfg.cq_modifier);
    int8_t      snr  = g_app.dx_snr_rx;

    switch (g_app.qso_step) {
        case QsoStep::IDLE:
        case QsoStep::CALL_CQ:
            if (mod[0] != '\0') {
                snprintf(g_app.ft8_tx_msg, sizeof(g_app.ft8_tx_msg), "CQ %s %s %s", mod, my, grid);
            } else {
                snprintf(g_app.ft8_tx_msg, sizeof(g_app.ft8_tx_msg), "CQ %s %s", my, grid);
            }
            break;
        case QsoStep::REPLY_GRID:
            snprintf(g_app.ft8_tx_msg, sizeof(g_app.ft8_tx_msg), "%s %s %s", dx, my, grid);
            break;
        case QsoStep::SEND_RPT:
            snprintf(g_app.ft8_tx_msg, sizeof(g_app.ft8_tx_msg), "%s %s %+03d", dx, my, (int)snr);
            break;
        case QsoStep::SEND_RRPT:
            snprintf(g_app.ft8_tx_msg, sizeof(g_app.ft8_tx_msg), "%s %s R%+03d", dx, my, (int)snr);
            break;
        case QsoStep::SEND_RR73:
            snprintf(g_app.ft8_tx_msg, sizeof(g_app.ft8_tx_msg), "%s %s RR73", dx, my);
            break;
        case QsoStep::SEND_73:
            snprintf(g_app.ft8_tx_msg, sizeof(g_app.ft8_tx_msg), "%s %s 73", dx, my);
            break;
    }
    g_app.ui_dirty = true;
    app_state_unlock();
}

void ft8_engine_start_cq() {
    app_state_lock();
    g_app.dx_call[0]     = '\0';
    g_app.dx_grid[0]     = '\0';
    g_app.qso_step       = QsoStep::CALL_CQ;
    g_app.ft8_tx_cycles  = 0;
    g_app.swr_tripped    = false;
    g_app.ft8_tx_enabled = true;
    app_state_unlock();
    ft8_engine_build_tx_message();
    app_set_toast(g_app.cfg.ft8_tx_even ? "CQ Armed (EVEN)" : "CQ Armed (ODD)", 2000);
}

void ft8_engine_reply_selected() {
    Ft8DecodedMsg sel = {};
    bool valid = false;

    app_state_lock();
    if (g_app.ft8_msg_count > 0 && g_app.ft8_selected_idx >= 0 && g_app.ft8_selected_idx < g_app.ft8_msg_count) {
        int idx = ((int)g_app.ft8_msg_head - 1 - g_app.ft8_selected_idx + FT8_MAX_HISTORY * 2) % FT8_MAX_HISTORY;
        sel = g_app.ft8_msgs[idx];
        valid = true;
    }
    app_state_unlock();

    if (!valid) {
        app_set_toast("No decoded station!", 1800);
        return;
    }

    char tok[4][16];
    int n = split_tokens(sel.text, tok);
    if (n < 2) return;

    const char* their = nullptr;
    const char* grid  = "";
    if (strcmp(tok[0], "CQ") == 0) {
        if (n >= 4) { their = tok[2]; grid = tok[3]; }
        else        { their = tok[1]; grid = (n >= 3) ? tok[2] : ""; }
    } else {
        their = tok[1];
        grid  = (n >= 3 && is_grid4(tok[2])) ? tok[2] : "";
    }
    if (!their || !their[0]) return;

    app_state_lock();
    strncpy(g_app.dx_call, their, sizeof(g_app.dx_call) - 1);
    g_app.dx_call[sizeof(g_app.dx_call) - 1] = '\0';
    strncpy(g_app.dx_grid, grid, sizeof(g_app.dx_grid) - 1);
    g_app.dx_grid[sizeof(g_app.dx_grid) - 1] = '\0';
    g_app.dx_snr_rx = sel.snr;
    g_app.cfg.ft8_tx_even = (sel.slot_parity == 1);
    g_app.qso_step        = QsoStep::REPLY_GRID;
    g_app.ft8_tx_cycles   = 0;
    g_app.swr_tripped     = false;
    g_app.ft8_tx_enabled  = true;
    app_state_unlock();

    ft8_engine_build_tx_message();
    char toast[36];
    snprintf(toast, sizeof(toast), "Reply -> %s (%s)", g_app.dx_call,
             g_app.cfg.ft8_tx_even ? "EVEN" : "ODD");
    app_set_toast(toast, 2400);
}

void ft8_engine_toggle_tx() {
    if (g_app.ft8_tx_enabled) {
        ft8_engine_stop_tx();
    } else {
        ft8_engine_start_cq();
    }
}

void ft8_engine_stop_tx() {
    app_state_lock();
    g_app.ft8_tx_enabled = false;
    g_app.qso_step = QsoStep::IDLE;
    g_app.ui_dirty = true;
    app_state_unlock();
    if (g_app.ft8_tx_active || g_app.radio_tx) {
        qmx_cat_tone_off_and_rx();
    }
    app_set_toast("TX Stopped", 1500);
}

void ft8_engine_clear_messages() {
    app_state_lock();
    g_app.ft8_msg_count    = 0;
    g_app.ft8_msg_head     = 0;
    g_app.ft8_selected_idx = 0;
    g_app.ui_dirty         = true;
    app_state_unlock();
}

bool ft8_engine_apply_auto_dt() {
    app_state_lock();
    bool  ok  = g_app.ft8_median_dt_ok;
    float med = g_app.ft8_median_dt;
    app_state_unlock();

    if (!ok) {
        app_set_toast("Auto-DT: Wait for decode", 2000);
        return false;
    }

    // Clamp single correction to +/-2.5s for safety
    if (med > 2.5f) med = 2.5f;
    if (med < -2.5f) med = -2.5f;

    // Positive DT means signals arrived late relative to our clock -> our clock is EARLY -> nudge back (-med)
    // Wait: in ft8_lib, dt = (t_offset * 0.16) - 0.5; if our clock started late, signal appears earlier -> dt < 0 -> shift clock forward (-dt > 0)!
    int32_t delta_ms = (int32_t)(-med * 1000.0f);
    time_sync_nudge_ms(delta_ms);

    app_state_lock();
    g_app.ft8_median_dt_ok = false; // Require fresh decode before applying again
    g_app.time_from_qmx    = false;
    app_state_unlock();

    char toast[36];
    snprintf(toast, sizeof(toast), "Auto-DT Sync: %+.2fs", -med);
    app_set_toast(toast, 2500);
    return true;
}
