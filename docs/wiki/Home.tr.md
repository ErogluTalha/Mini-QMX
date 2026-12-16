<p align="center">
  <a href="Home.md">🇬🇧 English</a> &nbsp;|&nbsp; <strong>🇹🇷 Türkçe</strong> &nbsp;·&nbsp; <a href="../../README.tr.md">← Ana Sayfa</a>
</p>

# Mini-QMX-ADV — Genel Kullanım Wiki Rehberi

**QRP Labs QMX / QMX+** telsizinizi **M5Stack Cardputer-Adv** ile tek bir USB-C kablosu üzerinden (bilgisayar, telefon ve Wi-Fi RF gürültüsü olmadan) kullanmanız için hazırlanmış kapsamlı kullanım kılavuzuna hoş geldiniz.

---

## Wiki İçindekiler

| Sayfa | Kapsanan Konular |
|---|---|
| **[1. Ana Sayfa & Hızlı Başlangıç](Home.tr.md)** | Donanım bağlantısı, QMX+ ayarları, M5Launcher kurulum & OTA, ilk ayarlar |
| **[2. FT8 & FT4 Rehberi](FT8-FT4-Guide.tr.md)** | Saat senkronu (GPS / Auto-DT), waterfall paletleri, Clear TX, liste filtresi, mesafe/yön, Auto-QSO |
| **[3. CW & Pratik Rehberi](CW-Guide.tr.md)** | CW çözücü, klavye keyer, WPM/Pitch ayarı, makrolar, CW loglama, çevrimdışı hoparlör pratiği |
| **[4. WSPR-2 Rehberi](WSPR-Guide.tr.md)** | 2 dakikalık beacon zamanlaması, güç seviyeleri, çoklu bant gezme (Band Hopping), spot kontrolü |
| **[5. Menü, Loglar & Sorun Giderme](Menu-Logs-Troubleshooting.tr.md)** | 4 sekmeli menü (`GEN / FTx / CW / STA`), SWR koruma, ADIF log & istatistik, USB tanı, SSS |

---

## 5 Dakikada Hızlı Başlangıç

### 1. Gerekli Donanım
- **M5Stack Cardputer-Adv** (ESP32-S3FN8, TCA8418 klavye, ES8311 ses, FAT32 formatlı MicroSD kart)
- Kendi 9–12 V beslemesiyle çalışan **QRP Labs QMX veya QMX+** *(USB üzerinden güç çekmez)*
- **Tek bir USB-C ↔ USB-C veri kablosu** *(veya USB-C OTG dönüştürücü + USB-A ↔ USB-C veri kablosu)*

### 2. Önerilen QMX+ Ayarları
Bağlantıdan önce QMX+ menüsünde şu ayarları doğrulayın:
- `System Config → Audio`: Standart ses modu (**I/Q mode: OFF**)
- `System Config → GPS/Clock`: Dahili GPS varsa açık olsun (otomatik `TM;` saat ve `GP;` tarih sağlar)
- `System Config → SWR protection`: Mini-QMX-ADV içindeki yazılımsal `SWR Guard`'a ek olarak QMX+ donanım SWR korumasını da açık tutun

### 3. M5Launcher ile Kurulum
1. **Yöntem A — M5Launcher Tek Tıkla OTA (`v2.6.0+`):**
   Cardputer MicroSD kartındaki `/config.conf` dosyasının `"favorite"` dizisine şu bloğu ekleyin:
   ```json
   {
     "name": "Mini-QMX-ADV Stable",
     "fid": "",
     "link": "https://raw.githubusercontent.com/ErogluTalha/Mini-QMX-ADV/main/release/v1.2.4.6/Mini-QMX-ADV_v1.2.4.6.bin"
   }
   ```
   Ardından **M5Launcher → OTA → Favorite List → Mini-QMX-ADV Stable → Install** (veya SD'ye kaydetmek için **Download**) seçin.
2. **Yöntem B — Manuel MicroSD:**
   [Releases](https://github.com/ErogluTalha/Mini-QMX-ADV/releases) sayfasından önerilen `[Tested/Stable]` `.bin` dosyasını indirip MicroSD karttaki `/apps/` klasörüne atın ve M5Launcher **SD** menüsünden çalıştırın.

### 4. İlk İstasyon Kurulumu
1. Cardputer-Adv'yi açın ve **Mini-QMX-ADV** uygulamasını başlatın.
2. `` ` `` (Esc) tuşuna basıp **4 Sekmeli Menüyü** (`GEN | FTx | CW | STA`) açın.
3. `/` (veya `Tab`) ile **`STA`** sekmesine geçin:
   - **`Callsign`** alanına çağrı işaretinizi girin (ör. `TA1OWO`)
   - **`Grid`** alanına 4 karakterlik Maidenhead konumunuzu girin (ör. `KN41`)
   - **`SWR Guard`** eşiğini kontrol edin (önerilen: `2.50:1`)
4. USB-C kablosunu Cardputer-Adv ile açık durumdaki QMX+ arasına takın.
   - ~2 saniye içinde üst çubukta yeşil **`QMX`** / **`Q:S7`** görünür, waterfall akmaya başlar ve QMX+ saati otomatik senkronlanır!

---

## Ekran Düzeni (240 × 135 IPS)

| Bölge | Konum | Gösterilen Bilgiler |
|---|---|---|
| **Üst Durum Çubuğu** | `y = 0..15` | Aktif mod rozeti (`FT8`/`FT4`/`CW`/`WSP`/`TX!`), QMX+ VFO frekansı, S-Metre / canlı TX SWR, pil %, UTC saat + slot ilerleme çubuğu |
| **Waterfall & Spektrum** | `y = 16..63` | Üstte 10 px canlı spektrum + 38 px akan waterfall (TX sırasında otomatik `TX ACTIVE - WATERFALL PAUSED` + ton & SWR paneli) |
| **Ana Decoder Alanı** | `y = 64..118` | Öncelik sıralı FT8/FT4 mesaj listesi, CW RX metni + `TX(18W)>` yazım satırı veya WSPR-2 durum paneli |
| **Alt Tuş Rehberi / Bildirim** | `y = 119..134` | Anlık uyarılar, TX ilerlemesi, seçili istasyonun mesafe/yönü ve animasyonsuz 3 sn'de bir dönen kısayol sayfaları |
