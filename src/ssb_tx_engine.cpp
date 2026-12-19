#include "ssb_tx_engine.h"
#include "app_state.h"
#include "audio_dsp.h"
#include "config.h"
#include "qmx_cat.h"
#include "qmx_usb_host.h"

#include <M5Cardputer.h>
#include <driver/gpio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace {

struct Biquad {
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float z1 = 0.0f, z2 = 0.0f;

    void set_hpf(float fs, float fc, float q = 0.70710678f) {
        float w0 = 2.0f * (float)M_PI * fc / fs;
        float cosw = cosf(w0);
        float sinw = sinf(w0);
        float alpha = sinw / (2.0f * q);
        float a0 = 1.0f + alpha;
        b0 = ((1.0f + cosw) * 0.5f) / a0;
        b1 = -(1.0f + cosw) / a0;
        b2 = ((1.0f + cosw) * 0.5f) / a0;
        a1 = (-2.0f * cosw) / a0;
        a2 = (1.0f - alpha) / a0;
        z1 = z2 = 0.0f;
    }

    void set_lpf(float fs, float fc, float q = 0.70710678f) {
        float w0 = 2.0f * (float)M_PI * fc / fs;
        float cosw = cosf(w0);
        float sinw = sinf(w0);
        float alpha = sinw / (2.0f * q);
        float a0 = 1.0f + alpha;
        b0 = ((1.0f - cosw) * 0.5f) / a0;
        b1 = (1.0f - cosw) / a0;
        b2 = ((1.0f - cosw) * 0.5f) / a0;
        a1 = (-2.0f * cosw) / a0;
        a2 = (1.0f - alpha) / a0;
        z1 = z2 = 0.0f;
    }

    inline float process(float x) {
        float y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }
};

constexpr size_t kMicChunk = 240; // 20 ms @ 12 kHz mono

static volatile bool s_start_req = false;
static volatile bool s_stop_req  = false;
static bool          s_task_started = false;

static int16_t s_mic_raw[kMicChunk];
static float   s_mic_proc[kMicChunk];
static float   s_zeros[kMicChunk] = {};

static bool is_30m_blocked(uint32_t freq_hz) {
    return (freq_hz >= 10100000UL && freq_hz <= 10150000UL);
}

static void ssb_tx_task(void* arg) {
    Biquad hpf;
    Biquad lpf;

    while (true) {
        if (!s_start_req) {
            vTaskDelay(pdMS_TO_TICKS(20));
            continue;
        }
        s_start_req = false;
        s_stop_req  = false;

        if (g_app.cfg.mode != OpMode::SSB ||
            is_30m_blocked(g_app.radio_freq_hz) ||
            !qmx_usb_is_cat_ready() ||
            !qmx_usb_is_uac_out_ready()) {
            continue;
        }

        // 1. Mark active so rx_audio_mon_task & waterfall immediately yield
        g_app.ssb_tx_active   = true;
        g_app.ssb_tx_start_ms = millis();
        g_app.ssb_mic_vu      = 0.0f;
        g_app.ui_dirty        = true;
        vTaskDelay(pdMS_TO_TICKS(30));

        // 2. Switch Cardputer-Adv ES8311 half-duplex: Speaker OFF -> GPIO43/46 reset -> Mic ON
        audio_dsp_stop_rx_monitor();
        M5Cardputer.Speaker.stop();
        M5Cardputer.Speaker.end();
        vTaskDelay(pdMS_TO_TICKS(30));
        gpio_reset_pin(GPIO_NUM_43);
        gpio_reset_pin(GPIO_NUM_46);
        vTaskDelay(pdMS_TO_TICKS(10));

        auto mcfg = M5Cardputer.Mic.config();
        mcfg.sample_rate = 12000;
        mcfg.stereo      = false;
        M5Cardputer.Mic.config(mcfg);
        bool mic_ok = M5Cardputer.Mic.begin();
        if (!mic_ok) {
            app_set_toast("ES8311 Mic Init Failed!", 2500);
            M5Cardputer.Speaker.begin();
            M5Cardputer.Speaker.setVolume(g_app.cfg.spk_volume);
            g_app.ssb_tx_active = false;
            g_app.ssb_mic_vu    = 0.0f;
            g_app.ui_dirty      = true;
            continue;
        }

        // 3. Start QMX+ UAC 1.0 ISO OUT, pre-fill silence, then assert SS0; + TX;
        bool uac_ok = qmx_usb_uac_out_start();
        if (!uac_ok) {
            char emsg[32];
            snprintf(emsg, sizeof(emsg), "UAC OUT Err: %ld", (long)qmx_usb_get_uac_out_err());
            app_set_toast(emsg, 2800);
            M5Cardputer.Mic.end();
            vTaskDelay(pdMS_TO_TICKS(20));
            M5Cardputer.Speaker.begin();
            M5Cardputer.Speaker.setVolume(g_app.cfg.spk_volume);
            g_app.ssb_tx_active = false;
            g_app.ssb_mic_vu    = 0.0f;
            g_app.ui_dirty      = true;
            continue;
        }

        qmx_usb_uac_out_write_12k(s_zeros, kMicChunk);
        qmx_cat_ssb_ptt(true);
        app_set_toast("SSB MIC TX ON (SPACE/ESC Stop)", 1800);

        // 4. Configure speech bandpass (300..2700 Hz @ 12 kHz) and compressor/gate state
        hpf.set_hpf(12000.0f, 300.0f);
        lpf.set_lpf(12000.0f, 2700.0f);
        float raw_env   = 0.0f;
        float comp_env  = 0.0f;
        float vu_smooth = 0.0f;

        // 5. Live Mic -> DSP -> UAC OUT streaming loop
        while (!s_stop_req) {
            if (g_app.cfg.mode != OpMode::SSB ||
                !qmx_usb_is_cat_ready() ||
                g_app.swr_tripped) {
                break;
            }
            if ((millis() - g_app.ssb_tx_start_ms) >= SSB_TX_TIMEOUT_MS) {
                app_set_toast("SSB TX 180s Timeout!", 3000);
                break;
            }

            if (M5Cardputer.Mic.record(s_mic_raw, kMicChunk, 12000, false)) {
                // Clean linear pre-gain (25%=4.5x, 100%=18x, 200%=36x) — zero runaway upward boost!
                float user_gain = ((float)g_app.cfg.ssb_mic_gain / 100.0f) * 18.0f;
                float chunk_pk  = 0.0f;

                for (size_t i = 0; i < kMicChunk; ++i) {
                    float x = (float)s_mic_raw[i] * (1.0f / 32768.0f);
                    // Speech bandpass filter (300..2700 Hz)
                    float y = lpf.process(hpf.process(x));

                    // Raw (pre-gain) envelope tracker for smooth room-noise gate
                    float ax = fabsf(y);
                    if (ax > raw_env) raw_env += 0.12f * (ax - raw_env);
                    else              raw_env += 0.0015f * (ax - raw_env);

                    float gate_gain = 1.0f;
                    if (raw_env < 0.0025f) {
                        gate_gain = 0.05f;
                    } else if (raw_env < 0.0075f) {
                        float t = (raw_env - 0.0025f) / (0.0075f - 0.0025f);
                        gate_gain = 0.05f + t * 0.95f;
                    }

                    // Linear user gain + gate
                    y *= (user_gain * gate_gain);

                    // Downward-only ~3:1 speech compressor (comp_g is ALWAYS <= 1.0, never boosts quiet sounds!)
                    float ay = fabsf(y);
                    if (ay > comp_env) comp_env += 0.15f * (ay - comp_env);
                    else               comp_env += 0.0015f * (ay - comp_env);

                    float comp_g = 1.0f;
                    if (comp_env > 0.45f) {
                        float target = 0.45f + (comp_env - 0.45f) * 0.35f;
                        comp_g = target / comp_env;
                    }
                    y *= comp_g;

                    // Clean soft peak limiter -> linear for low/mid levels, smooth cap at 0.94
                    y = 0.94f * tanhf(y);
                    s_mic_proc[i] = y;

                    float ap = fabsf(y);
                    if (ap > chunk_pk) chunk_pk = ap;
                }

                vu_smooth = 0.55f * vu_smooth + 0.45f * (chunk_pk / 0.94f);
                if (vu_smooth > 1.0f) vu_smooth = 1.0f;
                g_app.ssb_mic_vu = vu_smooth;

                qmx_usb_uac_out_write_12k(s_mic_proc, kMicChunk);
            } else {
                vTaskDelay(pdMS_TO_TICKS(2));
            }
        }

        // 6. Guaranteed safe cleanup -> RX; -> SS2; -> UAC OUT stop -> Mic OFF -> Speaker ON
        qmx_usb_uac_out_write_12k(s_zeros, kMicChunk);
        qmx_cat_ssb_ptt(false);
        qmx_usb_uac_out_stop();

        M5Cardputer.Mic.end();
        vTaskDelay(pdMS_TO_TICKS(20));
        M5Cardputer.Speaker.begin();
        M5Cardputer.Speaker.setVolume(g_app.cfg.spk_volume);

        g_app.ssb_tx_active = false;
        g_app.ssb_mic_vu    = 0.0f;
        g_app.ui_dirty      = true;
    }
}

} // namespace

void ssb_tx_engine_init() {
    if (!s_task_started) {
        s_task_started = true;
        xTaskCreatePinnedToCore(ssb_tx_task, "ssb_tx", 3072, nullptr, 3, nullptr, 1);
    }
}

bool ssb_tx_engine_start() {
    if (g_app.ssb_tx_active || s_start_req) return true;

    if (g_app.cfg.mode != OpMode::SSB) {
        return false;
    }
    if (is_30m_blocked(g_app.radio_freq_hz)) {
        app_set_toast("30m SSB TX Blocked!", 2500);
        return false;
    }
    if (!qmx_usb_is_cat_ready()) {
        app_set_toast("QMX+ Not Connected!", 2200);
        return false;
    }
    if (!qmx_usb_is_uac_out_ready()) {
        app_set_toast("QMX+ UAC OUT Missing!", 2500);
        return false;
    }

    s_stop_req  = false;
    s_start_req = true;
    return true;
}

void ssb_tx_engine_stop() {
    s_start_req = false;
    if (g_app.ssb_tx_active) {
        s_stop_req = true;
    }
}

void ssb_tx_engine_toggle() {
    if (g_app.ssb_tx_active || s_start_req) {
        ssb_tx_engine_stop();
    } else {
        ssb_tx_engine_start();
    }
}

bool ssb_tx_engine_is_active() {
    return g_app.ssb_tx_active;
}
