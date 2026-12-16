<p align="center">
  <a href="WSPR-Guide.md">🇬🇧 English</a> &nbsp;|&nbsp; <strong>🇹🇷 Türkçe</strong> &nbsp;·&nbsp; <a href="Home.tr.md">← Wiki Ana Sayfa</a>
</p>

# WSPR-2 Beacon & Çoklu Bant Gezme Rehberi

Mini-QMX-ADV, QMX+ kesirli `TA;` komutunu kullanan tam bir **K1JT WSPR-2** kodlayıcısı içerir (`162` 4-FSK sembolü, `1.46484375 Hz` ton aralığı, `110.6 sn` gönderim) — gerçek küresel WSPR beacon alımlarıyla doğrulanmıştır.

---

## 1. Hızlı WSPR-2 Kurulumu
1. **`TAB`** ile **WSPR** moduna geçin.
2. Saatinizi senkronlayın (`G` / `BtnA` ile QMX+ GPS veya manuel UTC — WSPR-2 için **±2 sn** doğruluk gerekir).
3. **`B`** ile bandınızı seçin (ör. `20m` = `14.0956 MHz` USB dial → `1500 Hz` ses tonuyla RF çıkışınız tam `14.097100 MHz` olur).
4. **`P`** ile raporlanan gücü seçin: `23 dBm` (0.2 W), `27 dBm` (0.5 W), `30 dBm` (1 W), `33 dBm` (2 W) veya `37 dBm` (5 W — QMX+ nominal).
5. 200 Hz'lik WSPR alt bandında (`1400–1600 Hz`) temiz bir frekans seçin:
   - **`F`** tuşu `1410–1590 Hz` arasında otomatik en sakin frekansı bulur; **`,` / `/`** ile `±10 Hz` kaydırabilirsiniz.
6. **`T`** ile gönderimi **Kurun (Arm)**. Mini-QMX-ADV sıradaki çift UTC dakikasının `:00 + 1.0 sn` anını bekler, canlı SWR takibiyle 162 sembolün tamamını gönderip otomatik RX'e döner.

> **Not:** `Menü → STA` altında geçerli çağrı işaretinizin (3–6 standart karakter, ör. `TA1OWO`) ve 4 karakterli Grid'inizin (ör. `KN41`) kayıtlı olduğundan emin olun.

---

## 2. Çoklu Bant Gezme / Band Hopping (`O` Tuşu)
Tek seferde birden fazla bantta propagasyon haritası çıkarmak için:
- WSPR modunda **`O`** tuşuyla (veya `Menü → FTx → WSPR Hop`) preset seçin:
  - **`OFF`** — Sabit bantta kalır
  - **`40/30/20m`** — 40m → 30m → 20m döngüsü
  - **`20/17/15/10m`** — Gündüz yüksek bant DX taraması
  - **`80-10m(6B)`** — 6 bantlık tam döngü (`80m → 40m → 30m → 20m → 15m → 10m`)
- Her tamamlanan beacon sonrası otomatik sonraki banda geçip QMX+ VFO'sunu ayarlar ve bir sonraki çift dakikada gönderim yapar!
- **Anten uyarısı:** Band Hopping'i yalnızca çoklu bant uyumlu bir antenle (EFHW, ATU'lu tel anten vb.) kullanın ve `SWR Guard` korumasını açık tutun!

---

## 3. Beacon Alımlarınızı Kontrol Etme
Gönderim bittikten ~2 dakika sonra çağrı işaretinizi şu sitelerde arayabilirsiniz:
- https://wspr.rocks
- https://www.wsprnet.org/drupal/wsprnet/map
