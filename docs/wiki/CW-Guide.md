<p align="center">
  <strong>🇬🇧 English</strong> &nbsp;|&nbsp; <a href="CW-Guide.tr.md">🇹🇷 Türkçe</a> &nbsp;·&nbsp; <a href="Home.md">← Wiki Home</a>
</p>

# CW (Morse) & Offline Practice Guide

CW mode turns Cardputer-Adv into a pocket **Morse decoder**, **QWERTY keyboard keyer** for QMX+, and **standalone offline CW practice trainer** when no radio is connected.

---

## 1. CW Screen & Live Controls
- The waterfall zooms in ±700 Hz around your chosen **CW Pitch** (default `700 Hz`), with a green/yellow passband bracket centered on the target tone.
- The header shows estimated RX speed, pitch, S-meter, SNR, and a live green keying LED on the right.
- The yellow bottom input bar permanently shows your active TX speed: **`TX(18W)> ...`**.

### CW Shortcuts
Because normal letters type directly into the CW TX buffer, CW commands use **`Fn + <KEY>`** (using the **exact same letters** as FT8/FT4/WSPR for all shared actions!):

| Shortcut | Action |
|---|---|
| Type + `Enter` | Transmit via QMX+ `KY;` (or play offline speaker practice if CAT is absent) |
| `DEL` | Backspace in TX typing buffer |
| `` ` `` (Esc) | Abort active CW TX / practice immediately (or open Menu if idle) |
| `Fn + 1..4` | Send preset CW Macros (`1: CQ`, `2: RST 599`, `3: TU 73`, `4: DE CALL`) |
| `Fn + ;` / `Fn + .` | Adjust CW TX Speed `+2` / `-2 WPM` (`8–40 WPM`, syncs QMX+ `KS;`) |
| `Fn + ,` / `Fn + /` | Adjust CW Pitch `-25` / `+25 Hz` (`400–1000 Hz`) |
| `Fn + Q` | Open quick **CW QSO Logger** (`DX Call`, `RST Sent`, `RST Rcvd` → `/qmx_log.adi`) |
| `Fn + X` | Clear decoded CW RX text on screen |
| `Fn + V` | Toggle RX Audio Monitor (Speaker / 3.5mm) |
| `Fn + L` | Open ADIF QSO Log Viewer |
| `Fn + B` / `Fn + G` | Band Picker / QMX+ GPS Time Sync |
| `Fn + W` / `Fn + -/=` | Waterfall Palette / Waterfall Gain |

---

## 2. Offline CW Speaker Practice (No Radio Needed!)
Whenever QMX+ is **not connected** over USB:
- Switch to **CW** mode (`TAB`), type any text (or press `Fn + 1..4` for macros), and press **`Enter`**.
- Cardputer-Adv automatically plays crisp, standard PARIS-timed Morse code out of its internal **ES8311 speaker** or **3.5mm headphone jack** at your selected **WPM** and **Pitch**!
- Adjust loudness in `Menu → GEN → Spk Vol` (`0%` mutes speaker).
- Press `` ` `` (Esc) anytime to stop playback immediately.

---

## 3. Startup Morse Callsign Splash
Every time Mini-QMX-ADV boots, it plays your configured callsign (`Menu → STA → Callsign`) in Morse while revealing each letter in large yellow font on screen.
- Press **any key** or **`BtnA`** to skip immediately into the main screen.
- Setting `Spk Vol: 0%` skips startup audio silently.
