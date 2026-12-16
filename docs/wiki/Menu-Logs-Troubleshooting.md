<p align="center">
  <strong>🇬🇧 English</strong> &nbsp;|&nbsp; <a href="Menu-Logs-Troubleshooting.tr.md">🇹🇷 Türkçe</a> &nbsp;·&nbsp; <a href="Home.md">← Wiki Home</a>
</p>

# Menu Reference, ADIF Logs & Troubleshooting

---

## 1. 4-Tab Categorized Menu (`GEN | FTx | CW | STA`)
Open the menu anytime with `` ` `` (Esc) or **`M`** (`Fn+M` in CW).
- **Switch Tabs:** `,` (Left) / `/` or `Tab` (Right)
- **Move Selection:** `;` (Up) / `.` (Down)
- **Toggle / Open:** `Enter`
- **Close:** `` ` `` (Esc)

| Tab | Items |
|---|---|
| **`GEN`** | `Band`, `Mode`, `WF Color` (`Classic/Mono/Green/Rainbow`), `WF Contr` (`Normal/Sharp/Ultra`), `Bright` (`25–100%`), `Auto-Dim` (`OFF/30s/60s/120s`), `RX Audio`, `Spk Vol`, `AlertBeep`, `Keybindings Help` |
| **`FTx`** | `CQ Type` (`CQ/DX/POTA/SOTA`), `FTx Slot` (`EVEN/ODD`), `Auto QSO` (`ON/OFF`), `RX Filter` (`ALL/CQ/NEW`), `Auto-DT Clock Sync`, `WSPR Hop` (`OFF/40-30-20/20-17-15-10/80-10`) |
| **`CW`** | `CW Macros (1-4)`, `Log CW QSO (-> SD ADIF)`, `CW Speed (WPM)`, `CW Pitch (Hz)` |
| **`STA`** | `Callsign`, `Grid`, `Sync QMX+ GPS (TM/GP;)`, `Set UTC Time Manually`, `UTC Date`, `SWR Guard`, `View QSO Log`, `QSO Stats`, `USB Host Diagnostics` |

---

## 2. SWR Protection Guard & Battery Saver
- **SWR Guard (`Menu → STA → SWR Guard`):** Polls QMX+ live SWR (`SW;`) every 400 ms during TX. If SWR hits or exceeds your threshold (`2.00 / 2.50 / 3.00:1`), Mini-QMX-ADV immediately unkeys QMX+ to help protect the BS170 PA transistors and shows a red alert.
- **Brightness & Auto-Dim (`Menu → GEN`):** Lower brightness (`25–100%`) or enable `Auto-Dim` (`30s / 60s / 120s`) for long portable POTA/SOTA sessions. Auto-Dim never triggers while transmitting, and the first keypress on a dimmed screen safely wakes the backlight without triggering an unintended TX.

---

## 3. ADIF 3.1.4 QSO Log, Safe Deletion & QSO Stats
- All completed FT8, FT4, and manual CW QSOs are saved to **`/qmx_log.adi`** on the MicroSD card with `<QSO_DATE:8>`, `<TIME_ON>`, `<CALL>`, `<BAND>`, `<FREQ>`, `<MODE>`, `<RST_SENT>`, `<RST_RCVD>`, and `<GRIDSQUARE>` (ready for LoTW, QRZ, ClubLog, and eQSL).
- **View QSO Log (`L`, or `Fn+L` in CW):** Scroll recent QSOs with `;` / `.`.
- **Safe QSO Deletion:** Press **`DEL`** once to arm red confirmation (`DEL <CALL>? [DEL]Yes [;/.]No`), press **`DEL`** a second time to atomically remove the record and rebuild the Worked-B4 cache (`;`/`.` or `Enter` cancels).
- **QSO Stats (`Menu → STA → QSO Stats`):** Shows total QSO count, mode breakdown (`FT8 / FT4 / CW`), and per-band totals directly from `/qmx_log.adi` (`L` jumps straight to the log viewer).

---

## 4. Troubleshooting FAQ

### QMX+ is plugged in via USB-C, but status stays disconnected
1. Verify your QMX+ is powered on from its own 9–12 V supply.
2. Make sure your USB-C cable is a **data cable** (charge-only cables lack D+/D- data lines).
3. Press **`U`** (or `Menu → STA → USB Host Diagnostics`) to view live `VID:PID`, `CDC`, `UAC`, and packet counters:
   - `Host:0 Cli:0` confirms ESP32-S3 USB Host initialized cleanly.
   - `CDC:OK` confirms CAT serial link; `UAC:OK` + incrementing `Aud:48000Hz` confirms audio streaming.

### Waterfall is flowing, but no FT8/FT4 stations decode
1. **Check UTC Clock:** FT8 needs accuracy within ~±1 s. Press **`G`** (`BtnA`) for QMX+ GPS sync, or listen one cycle and press **`A`** (`Auto-DT`).
2. **Check QMX+ Mode:** Ensure QMX+ is in `DIGI` mode and **I/Q mode is OFF** in QMX+ audio settings.
3. **Check RX Filter:** If a `[CQ]` or `[NEW]` badge is shown at top-right, press **`N`** to switch back to **`ALL`**.

### RX Audio Monitor has no sound
1. Press **`V`** (`Fn+V` in CW) to confirm `RX Audio: ON`.
2. Check `Menu → GEN → Spk Vol` is above `0%`.
3. Verify `UAC:OK` and `Pk:-xxdB` in USB Diagnostics (`U`).

### M5Launcher says `External OTA` when installing from GitHub Favorite
This is normal M5Launcher behavior for custom external URLs (`fid: ""`). To see the filename `Mini-QMX-ADV.bin` in M5Launcher's SD list, choose **Download** instead of direct **Install** from Favorite List, then launch from `SD → downloads`.
