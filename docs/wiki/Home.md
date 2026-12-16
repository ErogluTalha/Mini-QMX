<p align="center">
  <strong>🇬🇧 English</strong> &nbsp;|&nbsp; <a href="Home.tr.md">🇹🇷 Türkçe</a> &nbsp;·&nbsp; <a href="../../README.md">← Main README</a>
</p>

# Mini-QMX-ADV — User Guide Wiki

Welcome to the **Mini-QMX-ADV** user guide for operating a **QRP Labs QMX / QMX+** transceiver with an **M5Stack Cardputer-Adv** over a single USB-C cable — no PC, no phone, and no Wi-Fi RF noise required.

---

## Wiki Contents

| Page | Topics Covered |
|---|---|
| **[1. Home & Quick Start](Home.md)** | Hardware wiring, QMX+ settings, M5Launcher install & OTA updates, first-time setup |
| **[2. FT8 & FT4 Guide](FT8-FT4-Guide.md)** | Clock sync (GPS / Auto-DT), waterfall palettes, Clear TX, RX filter, distance/azimuth, Auto-QSO |
| **[3. CW & Practice Guide](CW-Guide.md)** | CW decoder, keyboard keyer, WPM/Pitch control, macros, CW logging, offline speaker practice |
| **[4. WSPR-2 Guide](WSPR-Guide.md)** | 2-minute beacon timing, power levels, multi-band hopping, checking live reception reports |
| **[5. Menu, Logs & Troubleshooting](Menu-Logs-Troubleshooting.md)** | 4-tab menu reference (`GEN / FTx / CW / STA`), SWR guard, ADIF log & stats, USB diagnostics, FAQ |

---

## 5-Minute Quick Start

### 1. Required Hardware
- **M5Stack Cardputer-Adv** (ESP32-S3FN8, TCA8418 keyboard, ES8311 audio, MicroSD card formatted FAT32)
- **QRP Labs QMX or QMX+** powered from its own 9–12 V supply (QMX+ does not draw power over USB)
- **Single USB-C ↔ USB-C data cable** (or USB-C OTG adapter + USB-A-to-C data cable)

### 2. Recommended QMX+ Settings
Before connecting, check these settings on your QMX+:
- `System Config → Audio`: Standard audio mode (**I/Q mode: OFF**)
- `System Config → GPS/Clock`: Enabled if internal GPS module is installed (provides automatic `TM;` time & `GP;` date)
- `System Config → SWR protection`: Keep QMX+ hardware SWR protection enabled in addition to Mini-QMX-ADV's software `SWR Guard`

### 3. Installing via M5Launcher
1. **Option A — One-Click M5Launcher OTA (v2.6.0+):**
   Add one (or both) entries into the `"favorite"` array of `/config.conf` on your Cardputer MicroSD card:
   ```json
   {
     "name": "Mini-QMX-ADV Stable",
     "fid": "",
     "link": "https://raw.githubusercontent.com/ErogluTalha/Mini-QMX-ADV/main/release/v1.2.4.6/Mini-QMX-ADV_v1.2.4.6.bin"
   }
   ```
   Then open **M5Launcher → OTA → Favorite List → Mini-QMX-ADV Stable → Install** (or **Download** to save under `/downloads/`).
2. **Option B — Manual MicroSD:**
   Download the recommended `[Tested/Stable]` `.bin` from [Releases](https://github.com/ErogluTalha/Mini-QMX-ADV/releases), copy it to `/apps/` on your MicroSD card, and launch it from M5Launcher's **SD** menu.

### 4. First-Time Station Setup
1. Power on Cardputer-Adv and launch **Mini-QMX-ADV**.
2. Press `` ` `` (Esc) to open the **4-Tab Menu** (`GEN | FTx | CW | STA`).
3. Press `/` (or `Tab`) three times to switch to the **`STA`** tab:
   - Set **`Callsign`** (e.g. `TA1OWO`)
   - Set **`Grid`** (4-character Maidenhead locator, e.g. `KN41`)
   - Verify **`SWR Guard`** (recommended: `2.50:1`)
4. Connect the USB-C cable between Cardputer-Adv and your powered-on QMX+.
   - Within ~2 seconds the top status bar changes to green **`QMX`** / **`Q:S7`**, the waterfall starts flowing, and QMX+ GPS/RTC time syncs automatically!

---

## Screen Layout Overview (240 × 135 IPS)

| Region | Position | What It Shows |
|---|---|---|
| **Top Status Bar** | `y = 0..15` | Active mode badge (`FT8`/`FT4`/`CW`/`WSP`/`TX!`), QMX+ VFO frequency, S-Meter / live TX SWR, Cardputer battery %, UTC clock + slot progress bar |
| **Waterfall & Spectrum** | `y = 16..63` | 10 px real-time spectrum trace + 38 px scrolling waterfall (automatically replaced by `TX ACTIVE - WATERFALL PAUSED` with tone & SWR during TX) |
| **Main Decoder Pane** | `y = 64..118` | Priority-sorted FT8/FT4 message list, CW RX text + `TX(18W)>` typing bar, or WSPR-2 status dashboard |
| **Bottom Keybar / Toast** | `y = 119..134` | Live alerts/toasts, active TX progress, selected station distance/azimuth, and animation-free rotating shortcut pages |
