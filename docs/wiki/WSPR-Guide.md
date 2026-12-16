<p align="center">
  <strong>🇬🇧 English</strong> &nbsp;|&nbsp; <a href="WSPR-Guide.tr.md">🇹🇷 Türkçe</a> &nbsp;·&nbsp; <a href="Home.md">← Wiki Home</a>
</p>

# WSPR-2 Beacon & Multi-Band Hopping Guide

Mini-QMX-ADV includes a complete **K1JT WSPR-2** encoder (162 4-FSK symbols, `1.46484375 Hz` tone spacing, `110.6 s` transmission) driven directly via QMX+ fractional `TA;` commands — verified on air with real worldwide WSPR spots.

---

## 1. Quick WSPR-2 Setup
1. Switch to **WSPR** mode using **`TAB`**.
2. Sync your clock accurately (`G` / `BtnA` for QMX+ GPS, or set UTC manually — WSPR-2 requires **±2 s** accuracy).
3. Select your band with **`B`** (e.g., `20m` = `14.0956 MHz` USB dial, so `1500 Hz` audio puts your RF signal cleanly at `14.097100 MHz`).
4. Set reported power with **`P`**: `23 dBm` (0.2 W), `27 dBm` (0.5 W), `30 dBm` (1 W), `33 dBm` (2 W), or `37 dBm` (5 W — nominal QMX+).
5. Pick a quiet spot inside the 200 Hz WSPR sub-band (`1400–1600 Hz`):
   - Press **`F`** for automatic **Find Clear TX** inside `1410–1590 Hz`, or nudge with **`,` / `/`** (`±10 Hz`).
6. Press **`T`** to **Arm** transmission. Mini-QMX-ADV waits until `:00 + 1.0 s` of the next even UTC minute, transmits all 162 symbols while monitoring live SWR, and automatically returns to RX.

> **Note:** Make sure your Callsign (3–6 standard characters, e.g. `TA1OWO`) and 4-character Grid (e.g. `KN41`) are set under `Menu → STA`.

---

## 2. Multi-Band Hopping (`O` Key)
Want to map propagation across multiple bands automatically?
- Press **`O`** in WSPR mode (or `Menu → FTx → WSPR Hop`) to cycle presets:
  - **`OFF`** — Stay on current band
  - **`40/30/20m`** — Cycles 40m → 30m → 20m
  - **`20/17/15/10m`** — Daytime DX high-band sweep
  - **`80-10m(6B)`** — Full 6-band cycle (`80m → 40m → 30m → 20m → 15m → 10m`)
- After each completed beacon, Mini-QMX-ADV automatically steps to the next band, retunes QMX+ via CAT, and clears the waterfall for the next even minute!
- **Antenna tip:** Only enable Band Hopping when using a multiband antenna (EFHW, random wire + ATU, or resonant multi-band dipole) and keep `SWR Guard` enabled!

---

## 3. Checking Your Beacon Spots
Wait ~2 minutes after your transmission completes and search your callsign on:
- https://wspr.rocks
- https://www.wsprnet.org/drupal/wsprnet/map
