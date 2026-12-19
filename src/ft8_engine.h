#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "app_state.h"

// Real-time FT8 & FT4 Decoder, Encoder, QMX+ Direct-FSK (TA;) TX Sequencer,
// Auto-QSO State Machine, Auto-DT Clock Sync, Special CQ & Worked-B4 Detection.

bool ft8_engine_init();

// Switch active protocol cleanly between FT8 (15s) and FT4 (7.5s)
void ft8_engine_reconfigure_protocol(OpMode mode);

// Feed decimated 6 kHz mono samples from audio_dsp (lock-free ring buffer push)
void ft8_engine_push_6k(const float* samples, size_t count);

// QSO & TX Control Actions
void ft8_engine_start_cq();
void ft8_engine_reply_selected();
void ft8_engine_toggle_tx();
void ft8_engine_stop_tx();
void ft8_engine_build_tx_message();
void ft8_engine_clear_messages();

// Fill out_msgs with priority-sorted decoded messages:
//   1. Calling/Replying to ME (is_for_me)
//   2. New CQ calls (is_cq && !is_worked_b4)
//   3. Worked-B4 CQ calls (is_cq && is_worked_b4)
//   4. Other QSO traffic
// Within each tier, newest messages appear first. Returns count written (<= max_out).
int  ft8_engine_get_sorted_msgs(Ft8DecodedMsg* out_msgs, int max_out);

// Apply median DT offset from latest decoded slot to synchronize clock offline (GPS-free!)
bool ft8_engine_apply_auto_dt();

// Cycle CQ modifier: CQ -> CQ DX -> CQ POTA -> CQ SOTA
void ft8_engine_cycle_cq_modifier();
const char* ft8_engine_cq_mod_str(uint8_t mod);

// Snap FT8/FT4 TX audio offset to the currently selected decoded station's frequency
bool ft8_engine_match_selected_tx_hz(uint16_t* out_hz);
