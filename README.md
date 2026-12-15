# Mini-QMX-ADV — QMX+ FT8 / FT4 / CW / WSPR App for M5Stack Cardputer-Adv

> **Not:** Bu proje yapay zekâ (AI) desteğiyle geliştirilmiştir. Tüm sürümlerin değişiklik notlarına [CHANGELOG.md](CHANGELOG.md) ve [Releases](https://github.com/ErogluTalha/Mini-QMX-ADV/releases) sayfasından ulaşabilirsiniz.

**M5Stack Cardputer-Adv** (ESP32-S3FN8 / Stamp-S3A, TCA8418 klavye, 240×135 IPS ekran) için tek USB-C kablosuyla **QRP Labs QMX / QMX+** telsizini kontrol eden, canlı renkli **waterfall**, **FT8/FT4 decode/TX (Oto-QSO)**, **WSPR-2 beacon** ve **CW decode/TX/pratik** özellikli, **M5Launcher uyumlu** standalone uygulama.

---

## Ekran Önizlemeleri *(240×135 IPS Simülasyonu)*

| FT8 Modu (Waterfall + Auto-QSO + Worked-B4) | CW Modu (Decoder + Klavye Keyer / Pratik) |
| :---: | :---: |
| ![FT8 Mode](docs/screenshots/01_ft8_qso.png) | ![CW Mode](docs/screenshots/02_cw_decoder.png) |
| **WSPR-2 Beacon Modu (Canlı TX & SWR)** | **Ayarlar Menüsü (SWR Guard & Hoparlör)** |
| ![WSPR Mode](docs/screenshots/03_wspr_beacon.png) | ![Settings Menu](docs/screenshots/04_settings_menu.png) |

---

## Özellikler

- **Tek USB-C Kablo (ESP32-S3 USB-OTG Host):**
  - **USB CDC-ACM (CAT):** Frekans (`FA`), Mod (`MD6`/`MD3`), CW Hız (`KS`), CW Gönderim (`KY`), Saat/GPS (`TM`), doğrudan saf FSK FT8 ton üretimi (`TX` + `TA` + Blackman-Harris `TA0`/`RX`).
  - **USB UAC 1.0 (48 kHz 24-bit Ses Girişi):** QMX+ ses akışını canlı olarak alır, 12 kHz (Waterfall + CW + **opsiyonel ES8311 Hoparlör/3.5mm RX Ses Monitörü**) ve 6 kHz (`ft8_lib`) hatlarına anti-aliasing filtre ile böler.
- **Canlı Renkli Waterfall & Spektrum (240×48):**
  - **FT8 Modu:** 200–3000 Hz arası 1024-noktalı FFT waterfall, kırmızı TX ton imleci ve yeşil seçili istasyon işareti.
  - **CW Modu:** Seçili CW pitch etrafında ±700 Hz yakınlaştırılmış waterfall ve sarı/yeşil filtre bandı göstergesi.
- **FT8 & FT4 Decoder / Auto-QSO (`ft8_lib`):**
  - Wi-Fi gerektirmeden ESP32-S3 dahili SRAM'inde gerçek zamanlı 15 sn (FT8) ve 7.5 sn (FT4) çözümleme.
  - Seçili CQ istasyonuna `Enter` ile otomatik yanıt ve tam QSO akışı (`Grid → RPT → R+RPT → RR73 → 73`).
  - **Auto-DT (`A`)**: GPS kilidi yoksa çözümlenen istasyonların ortanca DT sapmasıyla saati otomatik ±0.1 sn içine hizalar.
  - **Find Clear TX (`F`)**: Son 15 sn spektrumundan en boş 50/80 Hz aralığı bulup TX imlecini taşır.
  - **Özel CQ (`Q`) & Worked-B4**: `CQ DX` / `CQ POTA` / `CQ SOTA` seçimi ve `/qmx_log.adi` üzerinden daha önce çalışılmış istasyonları (`*`) işaretleme.
- **WSPR-2 Beacon Modu:**
  - Tam K1JT WSPR-2 (162 sembol, 1.4648 Hz aralıklı 4-FSK) kodlayıcı; QMX+ kesirli `TA;` komutuyla çift dakikalarda 2 dakikalık yayılım (propagation) testi.
- **Saha Güvenliği, Telemetri & ADIF Log Görüntüleyici:**
  - Üst barda **Cardputer-Adv batarya %**, QMX+ canlı **S-Metre (`SM;`)** ve TX'te canlı **SWR (`SW;`)**.
  - **Yüksek SWR Koruması** (ayarlanabilir `2.00 / 2.50 / 3.00 / OFF`): Eşik aşılırsa BS170 son katı korumak için TX'i anında keser.
  - FT8/FT4 otomatik loglama, CW için manuel `Fn+L` QSO loglama ve SD karttaki `/qmx_log.adi` kayıtlarını ekrandan inceleme (`L`).
- **CW Decoder, Klavye Keyer & Çevrimdışı Pratik Modu:**
  - Goertzel dar-bant ton detektörü, gürültü tabanı takibi, adaptif WPM (8–40 WPM) çözümleme.
  - Cardputer-Adv QWERTY klavyeden yazıp `Enter` ile QMX+ dahili keyer (`KY`) üzerinden gönderim + 4 hazır makro (`Fn+1..4`).
  - **CAT yokken otomatik CW Pratik (Hoparlör / 3.5mm Kulaklık):** QMX+ bağlı değilken CW modunda yazılan metinleri ve makroları Cardputer-Adv ES8311 hoparlöründen veya 3.5mm kulaklık çıkışından seçili Pitch (`400–1000 Hz`) ve WPM hızında gerçek zamanlı Mors sesi olarak çalar (`Menü → Spk Vol` ile ses seviyesi ayarlanabilir, `` ` `` ile anında durdurulabilir).
- **Zaman Senkronizasyonu (Wi-Fi'siz Saha Kullanımı):**
  - **QMX+ GPS/RTC:** `G` (veya Cardputer-Adv üstündeki `BtnA/G0`) tuşuyla `TM;` komutu üzerinden saniye geçiş kenarına (~±35 ms hassasiyetle) otomatik kilitlenir.
  - **Manuel:** Menüden UTC `HHMMSS` girişi, `S` ile 15 sn slot sınırına hizalama, `[` / `]` ile ±0.1 sn ince ayar.

---

## Donanım Bağlantısı (QMX+ ↔ Cardputer-Adv)

1. QMX+ cihazınızı kendi 9–12V beslemesiyle açın (USB üzerinden güç çekmez).
2. Cardputer-Adv USB-C portuna bir **USB-C OTG dönüştürücü (Host)** + **USB-A ↔ USB-C veri kablosu** (veya OTG destekli C-to-C kablo) ile QMX+ USB-C portuna bağlayın.
3. QMX+ menüsünde:
   - `System Config → GPS/Clock` (dahili GPS varsa saat otomatik güncellenir)
   - `Audio` çıkışı standart ses modunda (I/Q kapalı) olmalıdır.
4. Bağlantı kurulduğunda üst çubukta yeşil **`QMX`** simgesi görünür ve QMX+ saati otomatik çekilir.

---

## M5Launcher ile Uygulama Olarak Çalıştırma

Derleme sonrasında oluşan binary dosya:
```
release/Mini-QMX-ADV.bin
```

1. MicroSD kartta `/apps/` klasörüne `Mini-QMX-ADV.bin` (veya sürümlü `Mini-QMX-ADV_v1.2.4.4.bin`) dosyasını kopyalayın.
2. Cardputer-Adv üzerinde **M5Launcher** menüsünden `SD → apps → Mini-QMX-ADV.bin` seçip çalıştırın.
3. İsteğe bağlı olarak doğrudan USB ile flashlamak için:
   ```bash
   pio run -t upload
   ```

---

## Klavye Kısayolları

### Genel
| Tuş | İşlev |
|---|---|
| `TAB` | **FT8 → FT4 → CW → WSPR** mod geçişi (QMX+ `MD6;` / `MD3;` + band frekansı) |
| `` ` `` (Esc) | TX/Pratik aktifse **ACİL DURDUR**, değilse **Ayarlar Menüsü** |
| `BtnA` (G0) | QMX+ GPS/RTC saatini anında senkronize et (`TM;`) |

### FT8 / FT4 Modu
| Tuş | İşlev |
|---|---|
| `;` / `.` | Çözümlenen mesajlarda Yukarı / Aşağı seç |
| `Enter` | Seçili istasyona yanıt ver ve **Auto-QSO** başlat |
| `T` veya `C` | **CQ** gönderimini Başlat / Durdur |
| `E` | TX slotu değiştir: **EVEN / ODD** |
| `Q` | CQ tipi değiştir: **CQ / CQ DX / CQ POTA / CQ SOTA** |
| `F` | **Boş Frekans Bulucu** — en sakin TX frekansına atla |
| `A` | **Auto-DT** — çözümlenen medyan DT ile saati otomatik hizala |
| `L` | SD kart **ADIF QSO Log Görüntüleyici** |
| `V` | **RX Ses Monitörü** (`Menü → RX Audio`) Hoparlör / 3.5mm Aç/Kapat |
| `U` | Canlı **USB Host Diagnostics** tanı ekranı |
| `,` / `/` | TX ses tonunu `-25 Hz` / `+25 Hz` kaydır |
| `B` | Band seçici (160m – 6m) |
| `G` / `S` / `[` `]` | QMX+ GPS Saat / Slot Hizala / ±0.1 sn İnce Ayar |
| `-` / `=` / `X` | Waterfall kazancı `-5`/`+5` / Listeyi temizle |

### WSPR Beacon Modu
| Tuş | İşlev |
|---|---|
| `T` | Çift dakika (`:00 + 1s`) WSPR beacon gönderimini Başlat / Durdur |
| `P` | WSPR güç değeri (`23 / 27 / 30 / 33 / 37 dBm`) |
| `F` veya `,` / `/` | 1400–1600 Hz içinde boş frekans bul / ±10 Hz kaydır |

### CW Modu
| Tuş | İşlev |
|---|---|
| Harf / Rakam + `Enter` | QMX+ bağlıysa `KY;` ile gönder, **bağlı değilse hoparlör/3.5mm'den Mors pratik sesi çal** |
| `Fn + 1..4` | Hazır CW Makroları (`CQ`, `RST 599`, `TU 73`, `DE CALL`) — CAT yokken pratik ses olarak çalar |
| `Fn + L` / `Fn + V` | **CW QSO Logla** (`→ /qmx_log.adi`) / **Log Görüntüle** |
| `Fn + A` | **RX Ses Monitörü** (Hoparlör / 3.5mm) Aç/Kapat |
| `Fn + ;` / `Fn + .` | CW hızını (WPM) `+2` / `-2` değiştir (`KS;`) |
| `Fn + ,` / `Fn + /` | CW decode pitch frekansını `-25 Hz` / `+25 Hz` kaydır |
| `Fn + B` / `Fn + G` | Band seçici / QMX+ saat senkronizasyonu |
| `Fn + X` | CW decode ekranını temizle |

---

## Derleme ve Sürüm Hiyerarşisi (PlatformIO)

```bash
pio run
```
Derleme tamamlandığında `src/config.h` içindeki `APP_VERSION` değerine göre sürümler otomatik olarak arşivlenir (eski sürümler silinmez):

```text
release/
├── latest/
│   └── Mini-QMX-ADV.bin                    # Her zaman en güncel derleme
├── v1.2.4.4/
│   ├── Mini-QMX-ADV_v1.2.4.4.bin           # Sürüme özel arşiv .bin
│   ├── src_v1.2.4.4.zip                    # O sürümün tam kaynak kodu yedeği
│   └── build_info.txt                      # Tarih, boyut ve SHA256
└── Mini-QMX-ADV.bin
```

Tüm sürüm notları [CHANGELOG.md](CHANGELOG.md) dosyasında tutulur. Yeni bir değişiklik öncesi `src/config.h` içindeki `APP_VERSION` numarasını artırıp derlemek yeterlidir.
