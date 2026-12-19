#pragma once
#include <stdint.h>

// M5Stack Cardputer-Adv 240x135 IPS TFT Display Engine
// - Zero-flicker sprite-backed Top Status Bar (S-Meter, SWR, Battery, UTC),
//   Color Waterfall + Spectrum, FT8/FT4/CW/WSPR Views, Bottom Bar,
//   and Double-Buffered Overlays (Menu, Band, CW Log, ADIF Log Viewer, etc.).

void ui_init();
void ui_clear_waterfall();
void ui_refresh_log_cache();   // Reload recent ADIF entries when opening VIEW_LOG
void ui_refresh_stats_cache(); // Recompute QSO mode/band stats when opening QSO_STATS
void ui_apply_brightness();    // Apply cfg.disp_brightness & auto-dim state to LCD backlight
int  ui_menu_tab_item_count(uint8_t tab);
int  ui_log_view_count();
void ui_render_frame();        // Called at ~20 Hz from main loop
