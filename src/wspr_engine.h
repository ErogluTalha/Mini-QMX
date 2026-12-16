#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "config.h"

// WSPR-2 Beacon Encoder & QMX+ Direct-FSK (TA;) 2-Minute Scheduler
// Uses QMX+ 0.01 Hz fractional tone synthesis (1.46484375 Hz spacing, 162 symbols, 110.6 s)

bool wspr_engine_init();

// Encode standard callsign (3..6 chars), 4-char Maidenhead grid, and power (dBm) into 162 4-FSK symbols (0..3)
bool wspr_encode(const char* callsign, const char* grid4, uint8_t power_dbm, uint8_t out_symbols[WSPR_NUM_SYMBOLS]);

// Arm/disarm WSPR beacon transmission on next even UTC minute (:00 + 1.0s)
void wspr_engine_toggle_tx();
void wspr_engine_stop_tx();

// Cycle valid QRP WSPR power levels (23=0.2W, 27=0.5W, 30=1W, 33=2W, 37=5W)
void wspr_engine_cycle_power();

// Cycle multi-band WSPR hopping preset (0=OFF, 1=40/30/20m, 2=20/17/15/10m, 3=80-10m)
void wspr_engine_cycle_hop();
const char* wspr_engine_hop_label(uint8_t hop_mode);
