<p align="center">
  <a href="Menu-Logs-Troubleshooting.md">🇬🇧 English</a> &nbsp;|&nbsp; <strong>🇹🇷 Türkçe</strong> &nbsp;·&nbsp; <a href="Home.tr.md">← Wiki Ana Sayfa</a>
</p>

# Menü Rehberi, ADIF Loglar & Sorun Giderme

---

## 1. 4 Sekmeli Kategorili Menü (`GEN | FTx | CW | STA`)
İstediğiniz zaman `` ` `` (Esc) veya **`M`** (`CW`'de `Fn+M`) ile açılır.
- **Sekme Değiştirme:** `,` (Sol) / `/` veya `Tab` (Sağ)
- **Satır Gezme:** `;` (Yukarı) / `.` (Aşağı)
- **Seç / Değiştir:** `Enter`
- **Kapat:** `` ` `` (Esc)

| Sekme | Seçenekler |
|---|---|
| **`GEN`** | `Band`, `Mode`, `WF Color` (`Classic/Mono/Green/Rainbow`), `WF Contr` (`Normal/Sharp/Ultra`), `Bright` (`%25–%100`), `Auto-Dim` (`OFF/30s/60s/120s`), `RX Audio`, `Spk Vol`, `AlertBeep`, `Keybindings Help` |
| **`FTx`** | `CQ Type` (`CQ/DX/POTA/SOTA`), `FTx Slot` (`EVEN/ODD`), `Auto QSO` (`ON/OFF`), `RX Filter` (`ALL/CQ/NEW`), `Auto-DT Clock Sync`, `WSPR Hop` (`OFF/40-30-20/20-17-15-10/80-10`) |
| **`CW`** | `CW Macros (1-4)`, `Log CW QSO (-> SD ADIF)`, `CW Speed (WPM)`, `CW Pitch (Hz)` |
| **`STA`** | `Callsign`, `Grid`, `Sync QMX+ GPS (TM/GP;)`, `Set UTC Time Manually`, `UTC Date`, `SWR Guard`, `View QSO Log`, `QSO Stats`, `USB Host Diagnostics` |

---

## 2. SWR Koruması & Pil Tasarrufu
- **SWR Guard (`Menü → STA → SWR Guard`):** TX sırasında her 400 ms'de QMX+'tan canlı SWR (`SW;`) okur. Seçtiğiniz eşik (`2.00 / 2.50 / 3.00:1`) aşılırsa BS170 son kat transistörlerini korumak için gönderimi anında keser ve kırmızı uyarı verir.
- **Parlaklık & Auto-Dim (`Menü → GEN`):** Arazi/POTA çalışmalarında pil ömrünü uzatmak için parlaklığı (`%25–%100`) düşürebilir veya `Auto-Dim` (`30s / 60s / 120s`) açabilirsiniz. TX sırasında ekran asla kararmaz; karardığında ilk tuş basışı yanlışlıkla TX tetiklemeden yalnızca ekranı uyandırır.

---

## 3. ADIF 3.1.4 QSO Logları, Güvenli Silme & İstatistikler
- Tüm tamamlanan FT8, FT4 ve manuel CW QSO'ları MicroSD karttaki **`/qmx_log.adi`** dosyasına `<QSO_DATE:8>`, `<TIME_ON>`, `<CALL>`, `<BAND>`, `<FREQ>`, `<MODE>`, `<RST_SENT>`, `<RST_RCVD>` ve `<GRIDSQUARE>` alanlarıyla (LoTW, QRZ, ClubLog ve eQSL uyumlu) kaydedilir.
- **QSO Log Görüntüleyici (`L`, CW'de `Fn+L`):** `;` / `.` ile son QSO'larda gezin.
- **Güvenli QSO Silme:** İlk **`DEL`** basışında kırmızı onay barı açılır (`DEL <CALL>? [DEL]Yes [;/.]No`), ikinci **`DEL`** basışında kayıt `/qmx_log.adi` dosyasından atomik olarak silinir ve Worked-B4 önbelleği yenilenir (`;`/`.` veya `Enter` iptal eder).
- **QSO İstatistikleri (`Menü → STA → QSO Stats`):** `/qmx_log.adi` dosyasından toplam QSO, mod dağılımı (`FT8 / FT4 / CW`) ve bant bazlı özet gösterir (`L` ile doğrudan log listesine geçer).

---

## 4. Sorun Giderme (SSS)

### QMX+ USB-C ile bağlı ama bağlantı kurulmuyor
1. QMX+ telsizinizin kendi 9–12 V beslemesiyle açık olduğundan emin olun.
2. Kullandığınız USB-C kablosunun **veri kablosu** olduğundan emin olun (sadece şarj kablolarında veri hattı yoktur).
3. **`U`** tuşuna (veya `Menü → STA → USB Host Diagnostics`) basıp canlı sayaçlara bakın:
   - `Host:0 Cli:0` USB Host'un temiz başladığını gösterir.
   - `CDC:OK` CAT seri hattının, `UAC:OK` + artan `Aud:48000Hz` ses akışının aktif olduğunu gösterir.

### Waterfall akıyor ama FT8/FT4 istasyonları çözülmüyor
1. **UTC Saatini Kontrol Edin:** FT8 için ~±1 sn hassasiyet gerekir. **`G`** (`BtnA`) ile GPS senkronu yapın veya 1 döngü dinleyip **`A`** (`Auto-DT`) basın.
2. **QMX+ Modu:** QMX+'ın `DIGI` modunda ve QMX+ ses menüsünde **I/Q modunun KAPALI (OFF)** olduğunu doğrulayın.
3. **RX Filtresi:** Sağ üstte `[CQ]` veya `[NEW]` rozeti varsa **`N`** ile **`ALL`** moduna dönün.

### RX Ses Monitöründen ses gelmiyor
1. **`V`** (`CW`'de `Fn+V`) ile `RX Audio: ON` olduğunu doğrulayın.
2. `Menü → GEN → Spk Vol` değerinin `%0` üzerinde olduğundan emin olun.
3. `U` tanı ekranında `UAC:OK` ve `Pk:-xxdB` seviyesinin aktığını kontrol edin.

### M5Launcher OTA kurulumunda `External OTA` yazıyor
Bu, M5Launcher'ın harici linklerle (`fid: ""`) yaptığı kurulumlarda gösterdiği standart başlıktır. SD listesinde **`Mini-QMX-ADV.bin`** adıyla görmek için Favorite List'te *Install* yerine **Download** seçip ardından `SD → downloads` üzerinden başlatabilirsiniz.
