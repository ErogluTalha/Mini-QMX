#pragma once
#include <stdbool.h>

// Cardputer-Adv ES8311 Onboard Microphone -> QMX+ SSB Voice TX Engine
// Half-duplex: cleanly stops ES8311 Speaker before starting Mic, restores Speaker on stop.
// DSP chain @ 12 kHz: 300 Hz HPF -> 2700 Hz LPF -> Mic Gain -> Soft Compressor/Limiter -> 48k UAC OUT.

void ssb_tx_engine_init();
void ssb_tx_engine_toggle();
bool ssb_tx_engine_start();
void ssb_tx_engine_stop();
bool ssb_tx_engine_is_active();
