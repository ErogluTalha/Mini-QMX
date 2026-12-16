<p align="center">
  <strong>🇬🇧 English</strong> &nbsp;|&nbsp; <a href="FT8-FT4-Guide.tr.md">🇹🇷 Türkçe</a> &nbsp;·&nbsp; <a href="Home.md">← Wiki Home</a>
</p>

# FT8 & FT4 Operating Guide

Mini-QMX-ADV runs `ft8_lib` completely locally inside the ESP32-S3's internal SRAM (no PSRAM, no Wi-Fi) and transmits clean single-tone FSK directly via QMX+ CAT (`TA;`) with Blackman-Harris shaping.

---

## 1. Switching Modes & Bands
- Press **`TAB`** to cycle **`FT8 → FT4 → CW → WSPR`**.
- Press **`B`** (or `Menu → GEN → Band`) to pick any QMX+ band from **160m to 6m**. Mini-QMX-ADV automatically tunes QMX+ to the standard FT8/FT4 dial frequency and sets `MD6;` (DIGI mode).

---

## 2. Clock Synchronization (Critical for FT8/FT4)
FT8 requires clock accuracy within roughly **±1.0 s** (ideally ±0.3 s); FT4 works best within **±0.4 s**. You have three Wi-Fi-free methods:

1. **QMX+ GPS / RTC Sync (Best — Automatic & On-Demand):**
   - Runs automatically when QMX+ connects over USB.
   - Press **`G`** or the physical **`BtnA`** button anytime to re-sync via `TM;` (edge-locked to ~±35 ms) and fetch the GPS calendar date (`GP;`, QMX+ fw 1.04_004+).
   - A green **`G`** appears next to the UTC clock once synced.
2. **Auto-DT Sync (`A` — No GPS Needed!):**
   - Listen to one full 15 s (or 7.5 s) cycle on a busy band.
   - If a `DT+0.6` badge appears at the bottom-right of the decoder pane, press **`A`**. Mini-QMX-ADV shifts the clock by the median DT of all decoded stations, aligning you to within ±0.1 s!
3. **Manual Adjustment:**
   - Set UTC time via `Menu → STA → Set UTC Time Manually` (`HHMMSS`).
   - Press **`S`** to snap the clock to the nearest 15 s / 7.5 s slot boundary, or **`[` / `]`** to nudge **-0.10 s / +0.10 s**.

---

## 3. Waterfall, Clear TX & RX Audio Monitor
- **Color Palette (`W`):** Cycles **`Classic`** (WSJT-X dark/gold, default) → **`Mono`** → **`Green`** → **`Rainbow`**.
- **Contrast (`Menu → GEN → WF Contr`):** `Normal` / **`Sharp`** (default) / `Ultra`.
- **Waterfall Gain (`-` / `=`):** Fine-tunes waterfall brightness (`0–60`).
- **Find Clear TX (`F`):** Scans the 15-second peak-hold spectrum (`350–2650 Hz`) and moves the orange TX marker to the quietest free frequency.
- **Manual TX Offset (`,` / `/`):** Moves TX tone by `-25 Hz` / `+25 Hz`.
- **RX Audio Monitor (`V`):** Toggles live QMX+ RX audio through the Cardputer-Adv speaker or 3.5mm jack (auto-mutes during TX).

---

## 4. Reading the Decoded List, Filters & Distance
Each cycle automatically clears stale entries and sorts stations by priority:
1. **Yellow (`TA1OWO ...`):** Stations calling or replying directly to **YOU** (always pinned at the top!).
2. **Green (`CQ ...`):** New unworked CQ calls.
3. **Lavender with `*` (`*CQ ...`):** Worked-B4 stations already logged on the current band in `/qmx_log.adi`.
4. **White:** Other ongoing QSOs.

- **Navigate (`;` / `.`):** Select any decoded station. When the selected message contains a 4-character Grid (e.g., `JO52`), the bottom bar immediately shows great-circle **distance & compass bearing** (e.g., `1840km NW`).
- **RX Filter (`N`):** Cycles **`ALL` → `CQ` → `NEW`** (unworked CQs only). Stations calling you are **never** hidden by any filter!
- **Alert Beep (`Menu → GEN → AlertBeep`):** Plays a soft single chime when someone calls you and a two-tone chime when a QSO completes.

---

## 5. Making a QSO (Auto-QSO Flow)
1. **Calling a Station:** Select a CQ line with `;` / `.` and press **`Enter`**.
   - Mini-QMX-ADV automatically picks the opposite TX slot (`EVEN` / `ODD`), builds `<THEIR> <MYCALL> <MYGRID>`, and arms TX.
   - With `Auto QSO: ON` (default), it automatically progresses through **Grid → Report → R+Report → RR73 / 73**, logs the completed QSO to `/qmx_log.adi`, and stops TX cleanly after `RR73` / `73`!
2. **Calling CQ Yourself:**
   - Press **`Q`** to choose CQ modifier: **`CQ`**, **`CQ DX`**, **`CQ POTA`**, or **`CQ SOTA`**.
   - Press **`E`** if you want to switch between `EVEN` and `ODD` slots.
   - Press **`T`** (or **`C`**) to arm/stop CQ. When someone answers, Auto-QSO locks onto them and completes the exchange automatically.
3. **Emergency TX Stop:** Press `` ` `` (Esc) anytime to immediately unkey QMX+ and return to RX.
4. **ADIF Date Prompt:** If QMX+ GPS did not supply a calendar date yet, a quick **`QSO DATE (YYYYMMDD)`** prompt pops up on your first QSO of the session (pre-filled with your last saved date — just press `Enter` to confirm once for the whole session).
