#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Real-time CW (Morse) DSP Decoder & CAT Keyer Engine
// - Narrowband Goertzel tone detector centered at cfg.cw_pitch_hz with sideband noise reference
// - Adaptive Schmitt trigger + adaptive WPM estimator (8..40 WPM)
// - Full ITU Morse lookup + CAT KY; transmitter + 4 quick ham macros

void cw_engine_init();
void cw_engine_reset();

// Update target CW audio pitch frequency (Hz, e.g. 400..1000 Hz)
void cw_engine_set_pitch(uint16_t pitch_hz);

// Process incoming 12 kHz audio samples (called from audio_dsp)
void cw_engine_process_12k(const float* samples, size_t count);

// Clear decoded CW text buffer
void cw_engine_clear_rx();

// Send typed CW text via QMX+ CAT KY; command, or play audible Morse via Cardputer-Adv speaker when CAT is absent
bool cw_engine_send_text(const char* text);

// Recall the most recently sent CW message into out buffer (returns false if none sent yet)
bool cw_engine_get_last_tx(char* out, size_t len);

// Stop any ongoing speaker Morse practice playback immediately
void cw_engine_stop_practice();
bool cw_engine_is_practicing();

// Play a short test beep on the speaker at current CW pitch
void cw_engine_beep(uint16_t duration_ms = 60);

// Non-blocking alert chime on speaker ch 1 when someone calls us or QSO finishes (respects cfg.alert_beep)
void cw_engine_alert_beep(bool qso_done);

// Blocking startup intro: plays the user's callsign in Morse on the splash screen
// with live visual keying indicator (any key or BtnA skips immediately)
void cw_engine_play_splash_callsign(const char* callsign);

// Get & send one of the 4 preset CW macros (0..3) formatted with MYCALL
void cw_engine_format_macro(uint8_t idx, char* out_buf, size_t len);
bool cw_engine_send_macro(uint8_t idx);
