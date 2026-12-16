<p align="center">
  <a href="FT8-FT4-Guide.md">🇬🇧 English</a> &nbsp;|&nbsp; <strong>🇹🇷 Türkçe</strong> &nbsp;·&nbsp; <a href="Home.tr.md">← Wiki Ana Sayfa</a>
</p>

# FT8 & FT4 Kullanım Rehberi

Mini-QMX-ADV, `ft8_lib` motorunu tamamen ESP32-S3 dahili SRAM'i içinde (PSRAM ve Wi-Fi olmadan) çalıştırır ve QMX+ üzerinden saf tek tonlu FSK (`TA;`) ile temiz gönderim yapar.

---

## 1. Mod & Bant Değiştirme
- **`TAB`** tuşu ile **`FT8 → FT4 → CW → WSPR`** arasında geçiş yapın.
- **`B`** tuşu (veya `Menü → GEN → Band`) ile **160m – 6m** arası tüm QMX+ bantlarını seçebilirsiniz; telsiz otomatik olarak standart FT8/FT4 frekansına ve `MD6;` (DIGI) moduna geçer.

---

## 2. Saat Senkronizasyonu (FT8/FT4 İçin Kritik)
FT8 için saat sapması yaklaşık **±1.0 sn** içinde (tercihen ±0.3 sn), FT4 için **±0.4 sn** içinde olmalıdır. Wi-Fi gerektirmeyen 3 yöntem vardır:

1. **QMX+ GPS / RTC Senkronu (En İyisi — Otomatik & Tek Tuş):**
   - QMX+ USB'den bağlandığında otomatik çalışır.
   - İstediğiniz zaman **`G`** veya üstteki fiziksel **`BtnA`** tuşuna basarak `TM;` (saniye kenarına ~±35 ms kilitli) ve GPS takvim tarihini (`GP;`, fw 1.04_004+) çekebilirsiniz.
   - Senkron tamamlandığında UTC saatin yanında yeşil **`G`** harfi görünür.
2. **Auto-DT Senkronu (`A` — GPS Olmadan!):**
   - Hareketli bir bantta 1 tam döngü (15 sn veya 7.5 sn) dinleyin.
   - Sağ altta `DT+0.6` gibi bir sapma rozeti görünürse **`A`** tuşuna basın; tüm çözümlenen istasyonların medyan DT değerine göre saati otomatik ±0.1 sn içine hizalar!
3. **Manuel Ayar:**
   - `Menü → STA → Set UTC Time Manually` üzerinden `HHMMSS` girin.
   - **`S`** ile en yakın 15 sn / 7.5 sn slot sınırına oturtun, **`[` / `]`** ile `-0.10 sn` / `+0.10 sn` ince ayar yapın.

---

## 3. Waterfall, Boş TX Bulucu & RX Ses Monitörü
- **Renk Paleti (`W`):** **`Classic`** (WSJT-X koyu/altın, varsayılan) → **`Mono`** → **`Green`** → **`Rainbow`**.
- **Kontrast (`Menü → GEN → WF Contr`):** `Normal` / **`Sharp`** (varsayılan) / `Ultra`.
- **Kazanç (`-` / `=`):** Waterfall parlaklığını ince ayarlar (`0–60`).
- **Boş TX Frekansı Bul (`F`):** Son 15 sn peak-hold spektrumunda (`350–2650 Hz`) en sakin boş aralığı bulup turuncu TX imlecini otomatik taşır.
- **Manuel TX Frekansı (`,` / `/`):** TX tonunu `-25 Hz` / `+25 Hz` kaydırır.
- **RX Ses Monitörü (`V`):** QMX+ alıcı sesini Cardputer-Adv hoparlörü veya 3.5mm çıkışından açar/kapatır (TX sırasında otomatik susar).

---

## 4. Liste Önceliği, Filtre & Mesafe/Yön
Her döngüde eski kayıtlar otomatik temizlenir ve istasyonlar şu öncelikle dizilir:
1. **Sarı (`TA1OWO ...`):** Doğrudan **SİZİ** çağıran veya size cevap veren istasyonlar (her zaman en üstte!).
2. **Yeşil (`CQ ...`):** Henüz çalışılmamış yeni CQ çağrıları.
3. **Lavanta + `*` (`*CQ ...`):** Aynı bantta daha önce çalışılıp `/qmx_log.adi` içine kaydedilmiş (Worked-B4) istasyonlar.
4. **Beyaz:** Diğer istasyonlar arasındaki QSO'lar.

- **Seçim (`;` / `.`):** İstasyonlar arasında gezin. Seçili mesajda 4 karakterli Grid varsa (ör. `JO52`), alt barda anında **mesafe ve pusula yönü** (`1840km NW`) görünür.
- **RX Filtresi (`N`):** **`ALL` → `CQ` → `NEW`** (sadece çalışılmamış yeni CQ'lar) arasında döner. Sizi çağıran istasyonlar hiçbir filtrede gizlenmez!
- **Uyarı Bipi (`Menü → GEN → AlertBeep`):** Sizi çağıran istasyonda kısa tek bip, tamamlanan QSO'da çift tonlu onay sesi verir.

---

## 5. QSO Yapma (Auto-QSO Akışı)
1. **Bir İstasyona Cevap Verme:** `;` / `.` ile CQ satırını seçip **`Enter`** basın.
   - Karşı slot (`EVEN`/`ODD`) otomatik seçilir, `<KARŞI> <ÇAĞRIM> <GRID>` hazırlanır ve TX kurulur.
   - `Auto QSO: ON` (varsayılan) açıkken tüm **Grid → Rapor → R+Rapor → RR73 / 73** aşamaları otomatik ilerler, tamamlanan QSO `/qmx_log.adi` dosyasına kaydedilir ve `RR73` / `73` sonrası TX otomatik durur!
2. **Kendiniz CQ Çağırma:**
   - **`Q`** ile CQ tipini seçin: **`CQ`**, **`CQ DX`**, **`CQ POTA`** veya **`CQ SOTA`**.
   - İsterseniz **`E`** ile `EVEN` / `ODD` slotunu değiştirin.
   - **`T`** (veya **`C`**) ile CQ'yu başlatın/durdurun; cevap gelince Auto-QSO otomatik kilitlenip QSO'yu tamamlar.
3. **Acil TX Durdurma:** Herhangi bir anda `` ` `` (Esc) tuşuna basmak QMX+ gönderimini anında keser.
4. **ADIF Tarih Penceresi:** QMX+ GPS tarihi henüz alınamadıysa, oturumun ilk QSO'sunda **`QSO DATE (YYYYMMDD)`** penceresi otomatik açılır (son tarih ön-dolu gelir; tek `Enter` ile onaylanır, sonraki QSO'larda tekrar sormaz).
