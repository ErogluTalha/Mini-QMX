<p align="center">
  <a href="CW-Guide.md">🇬🇧 English</a> &nbsp;|&nbsp; <strong>🇹🇷 Türkçe</strong> &nbsp;·&nbsp; <a href="Home.tr.md">← Wiki Ana Sayfa</a>
</p>

# CW (Mors) & Çevrimdışı Pratik Rehberi

CW modu, Cardputer-Adv'yi cep boyu bir **Mors çözücüye**, QMX+ için **QWERTY klavye keyer'a** ve telsiz bağlı değilken **çevrimdışı Mors pratik aracına** dönüştürür.

---

## 1. CW Ekranı & Canlı Kontroller
- Waterfall seçtiğiniz **CW Pitch** (varsayılan `700 Hz`) etrafında ±700 Hz yakınlaştırılır; yeşil/sarı filtre çerçevesi hedef tonu ortalar.
- Üst satırda tahmin edilen RX hızı (`WPM`), Pitch, S-Metre, SNR ve sağda canlı yeşil ton LED'i görünür.
- Sarı alt giriş satırında aktif TX hızınız her zaman görünür: **`TX(18W)> ...`**.

### CW Kısayolları
CW modunda harfler doğrudan Mors TX tamponuna yazıldığı için, tüm kısayollar **`Fn + <TUŞ>`** şeklindedir *(ve tüm ortak işlemlerde FT8/FT4/WSPR ile birebir aynı harfleri kullanır!)*:

| Kısayol | İşlev |
|---|---|
| Metin yaz + `Enter` | QMX+ bağlıysa `KY;` ile gönder (bağlı değilse hoparlör/3.5mm'den pratik çal) |
| `DEL` | TX yazım tamponunda geri sil |
| `` ` `` (Esc) | Aktif CW TX veya pratiği anında durdur (boştaysa Menüyü aç) |
| `Fn + 1..4` | Hazır CW Makroları (`1: CQ`, `2: RST 599`, `3: TU 73`, `4: DE CALL`) |
| `Fn + ;` / `Fn + .` | CW TX hızını `+2` / `-2 WPM` değiştir (`8–40 WPM`, QMX+ `KS;` senkronlu) |
| `Fn + ,` / `Fn + /` | CW Pitch tonunu `-25` / `+25 Hz` değiştir (`400–1000 Hz`) |
| `Fn + Q` | Hızlı **CW QSO Loglama** (`DX Call`, `RST Sent`, `RST Rcvd` → `/qmx_log.adi`) |
| `Fn + X` | Ekrandaki çözümlenmiş CW RX metnini temizle |
| `Fn + V` | RX Ses Monitörünü Aç/Kapat (Hoparlör / 3.5mm) |
| `Fn + L` | ADIF QSO Log Görüntüleyici |
| `Fn + B` / `Fn + G` | Bant Seçici / QMX+ GPS Saat Senkronu |
| `Fn + W` / `Fn + -/=` | Waterfall Renk Paleti / Waterfall Kazancı |

---

## 2. Çevrimdışı CW Hoparlör Pratiği (Telsiz Gerektirmez!)
QMX+ USB'den **bağlı değilken**:
- **`TAB`** ile **CW** moduna geçin, istediğiniz metni yazın (veya `Fn + 1..4` ile makro seçin) ve **`Enter`** basın.
- Cardputer-Adv dahili **ES8311 hoparlöründen** veya **3.5mm kulaklık çıkışından** seçtiğiniz **WPM** ve **Pitch** ayarında standart PARIS zamanlamalı Mors sesi çalar!
- Ses seviyesini `Menü → GEN → Spk Vol` üzerinden ayarlayın (`0%` sesi kapatır).
- İstediğiniz an `` ` `` (Esc) ile pratiği anında durdurabilirsiniz.

---

## 3. Açılışta Mors Çağrı İşareti Ekranı
Mini-QMX-ADV her açıldığında kayıtlı çağrı işaretinizi (`Menü → STA → Callsign`) Mors kodu olarak çalar ve her harfin Mors'u bittikçe o harf ekranda büyük sarı puntoda belirir.
- Beklemeden geçmek için **herhangi bir tuşa** veya **`BtnA`**'ya basabilirsiniz.
- `Spk Vol: 0%` ise açılış sessiz geçilir.
