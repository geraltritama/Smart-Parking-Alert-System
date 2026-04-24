# LAPORAN PRAKTIKUM: Sistem Parkir Cerdas (Smart Parking Alert System)

**Mata Kuliah:** Praktikum EIS  
**Anggota Kelompok:**  
1. Geral Tritama Wahyuady (2410631170070)
2. Nugraha Adani(2410631170098)
3. Dwiyandra Raysha Putra Syawal(2410631170069)
4. Andhika Subagja ( 2410631170008) 
5. Ananda Fahrizal Assidiq (2410631170007) 

---

## I. Deskripsi Proyek

Sistem simulasi parkir cerdas (mirip sensor parkir mundur mobil modern) yang menggunakan **Sensor Ultrasonik (HC-SR04)** untuk mendeteksi jarak kendaraan secara real-time. 

Sistem ini sangat interaktif, menggunakan **3 buah LED (Merah, Kuning, Hijau)**, **LCD I2C**, dan **Buzzer** yang interval bunyinya semakin cepat jika kendaraan semakin dekat. Jika alarm dirasa mengganggu, terdapat **Push Button** untuk fungsi *Acknowledge/Mute* alarm.

## II. Tujuan Praktikum

1. Mengintegrasikan **Sensor Ultrasonik HC-SR04** dengan aktuator multi-cabang (3 LED & Buzzer).
2. Memahami penggunaan fungsi `map()` untuk mengubah nilai jarak menjadi kecepatan bunyi (*interval beep*) secara dinamis.
3. Mengimplementasikan manajemen *State Machine* menggunakan *flag* boolean untuk fitur reset/mute alarm.
4. Mengontrol **LCD I2C** termasuk membuat animasi *Startup Sequence*.
5. Mengelola pembacaan input *Push Button* dengan teknik *debounce*.

## III. Alat dan Bahan

| No | Komponen | Jumlah | Keterangan |
|----|----------|--------|------------|
| 1 | Arduino Uno | 1 | Mikrokontroler utama |
| 2 | Sensor Ultrasonik (HC-SR04) | 1 | Pengukur jarak |
| 3 | LCD 16×2 + Modul I2C | 1 | Display informasi teks |
| 4 | Buzzer Aktif | 1 | Output alarm suara peringatan |
| 5 | Push Button | 1 | Tombol *Mute / Acknowledge* alarm |
| 6 | Modul Traffic Light (LED) | 1 | Indikator jarak visual (Merah, Kuning, Hijau) |
| 7 | Breadboard | 1 | Papan rangkaian utama |
| 8 | Kabel Jumper | ~20 | Penghubung antarkomponen |

## IV. Skema Rangkaian (Pin Mapping)

| Komponen | Pin Modul | Pin Arduino |
|----------|-------------|-------------|
| **Ultrasonik HC-SR04** | TRIG | D9 |
| | ECHO | D8 |
| **LCD I2C** | SDA | A4 |
| | SCL | A5 |
| **Buzzer** | Positif (+) | D7 |
| **Push Button** | Kaki 1 | D6 (menggunakan `INPUT_PULLUP`) |
| **Modul Traffic Light** | Pin R (Red) | D5 |
| | Pin Y (Yellow) | D4 |
| | Pin G (Green) | D3 |
| | Pin GND | GND |

*(Catatan: Semua VCC komponen dihubungkan ke 5V Arduino, dan semua GND/Katoda dihubungkan ke GND Arduino).*

## V. Panduan Merakit (Step-by-Step)

Berdasarkan penggunaan komponen fisik, berikut adalah langkah-langkah perakitan yang disarankan (menggunakan kabel *Female-to-Male* untuk komponen di luar breadboard):

**Langkah 1: Siapkan Jalur Power di Breadboard**
1. Hubungkan pin **5V** dari Arduino Uno ke salah satu rel positif (garis merah) di breadboard menggunakan kabel jumper.
2. Hubungkan pin **GND** dari Arduino Uno ke rel negatif (garis biru/hitam) di breadboard yang sejajar.
*Catatan: Rel positif ini sekarang berfungsi sebagai sumber listrik (VCC) bersama, dan rel negatif sebagai jalur Ground (GND) bersama untuk semua komponen.*

**Langkah 2: Pasang Push Button (Satu-satunya komponen di breadboard)**
1. Tancapkan **Push Button** melintasi parit (celah tengah) breadboard.
2. Hubungkan salah satu kaki tombol ke pin **D6** Arduino menggunakan jumper.
3. Hubungkan kaki tombol yang berseberangan secara diagonal ke rel negatif (**GND**) breadboard.
*(Karena kode program menggunakan `INPUT_PULLUP`, Anda tidak memerlukan resistor tambahan untuk tombol ini).*

**Langkah 3: Rangkai Sensor Ultrasonik HC-SR04**
1. Gunakan 4 kabel *Female-to-Male*. Colokkan ujung *Female* ke 4 pin sensor.
2. Ujung *Male* untuk **VCC** colokkan ke rel positif breadboard.
3. Ujung *Male* untuk **GND** colokkan ke rel negatif breadboard.
4. Ujung *Male* untuk **TRIG** colokkan langsung ke pin **D9** Arduino.
5. Ujung *Male* untuk **ECHO** colokkan langsung ke pin **D8** Arduino.

**Langkah 4: Rangkai LCD I2C**
1. Gunakan 4 kabel *Female-to-Male* untuk colokan ke modul I2C di belakang LCD.
2. Hubungkan ujung *Male* **VCC** ke rel positif breadboard dan **GND** ke rel negatif breadboard.
3. Hubungkan ujung *Male* **SDA** langsung ke pin **A4** Arduino.
4. Hubungkan ujung *Male* **SCL** langsung ke pin **A5** Arduino.

**Langkah 5: Rangkai Modul Traffic Light (LED)**
*(Karena Anda menggunakan Modul Traffic Light, tidak diperlukan resistor tambahan. Modul ini sudah terintegrasi dan bisa langsung dihubungkan).*
1. Gunakan 4 kabel *Female-to-Male*. Colokkan ujung *Female* ke 4 pin pada modul Traffic Light (R, Y, G, GND).
2. Ujung *Male* untuk pin **R (Red)** colokkan langsung ke pin **D5** Arduino.
3. Ujung *Male* untuk pin **Y (Yellow)** colokkan langsung ke pin **D4** Arduino.
4. Ujung *Male* untuk pin **G (Green)** colokkan langsung ke pin **D3** Arduino.
5. Ujung *Male* untuk pin **GND** colokkan ke rel negatif breadboard.

**Langkah 6: Rangkai Buzzer Aktif**
1. Gunakan 2 kabel *Female-to-Male* untuk menyambung pin buzzer.
2. Hubungkan pin **Positif (+)** dari Buzzer ke pin **D7** Arduino.
3. Hubungkan pin **Negatif (-)** dari Buzzer ke rel **GND** breadboard.

## VI. Logika Sistem dan Cara Kerja

Sistem mendeteksi objek di depan sensor ultrasonik dan merespons berdasarkan jarak (*Threshold Zones*).

### Tabel Logika Zona Jarak:

| Rentang Jarak | Zona | Status LCD | LED Aktif | Respons Buzzer |
|---------------|------|------------|-----------|----------------|
| **> 60 cm** | `ZONE_SAFE` | "AMAN :)" | 🟢 Hijau | Diam (Mati) |
| **31 - 60 cm** | `ZONE_WARNING` | "Pelan-pelan.." | 🟡 Kuning | Beep lambat (Interval s.d. 800ms) |
| **11 - 30 cm** | `ZONE_WARNING` | "Hati-hati..." | 🟡 Kuning | Beep semakin cepat proporsional |
| **≤ 10 cm** | `ZONE_DANGER` | "!! BAHAYA STOP !!"| 🔴 Merah | Bunyi terus-menerus (Konstan) |
| **Error/Jauh** | `≥ 999 cm` | "Tidak ada objek" | Mati semua | Diam (Mati) |

### Fitur Acknowledge (Mute Alarm)
Jika tombol ditekan saat sistem berada di zona bahaya atau peringatan, *flag* `alarmAcknowledged` akan bernilai `true`.
- Buzzer akan **dimatikan paksa**.
- LCD pada baris kedua akan menampilkan **"** ALARM RESET **"**.
- Fitur ini akan otomatis ter-reset kembali (`false`) ketika kendaraan menjauh dan keluar dari `ZONE_WARNING` (jarak > 30cm).

## VII. Analisis Kode Program

Berikut adalah penjelasan cara kerja kode program `03_Smart_Parking.ino` secara rinci yang dibagi berdasarkan bagian-bagian utamanya:

### Bagian 1: Inklusi Library, Konfigurasi Pin, dan Batas Jarak
```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===== PIN CONFIGURATION =====
#define TRIG_PIN     9
#define ECHO_PIN     8
#define BUZZER_PIN   7
#define BUTTON_PIN   6
#define LED_RED      5
#define LED_YELLOW   4
#define LED_GREEN    3

// ===== JARAK THRESHOLD (cm) =====
#define ZONE_SAFE     60    // > 60cm  → hijau, aman
#define ZONE_WARNING  30    // 30–60cm → kuning, hati-hati
#define ZONE_DANGER   10    // < 10cm  → merah, bahaya!

// ===== LCD =====
LiquidCrystal_I2C lcd(0x27, 16, 2);
```
**Penjelasan:**
*   **Library**: Menggunakan `<Wire.h>` dan `<LiquidCrystal_I2C.h>` untuk mengontrol layar LCD melalui protokol komunikasi I2C (agar menghemat pin Arduino).
*   **Konfigurasi Pin (`#define`)**: Mendefinisikan pin mana saja di Arduino yang terhubung ke komponen fisik. Misalnya `TRIG_PIN` dan `ECHO_PIN` untuk sensor ultrasonik.
*   **Jarak Threshold (`ZONE_...`)**: Menentukan batas-batas area (dalam satuan sentimeter). Area Aman (lebih dari 60cm), Area Peringatan/Hati-hati (antara 30-60cm), dan Area Bahaya (kurang dari 10cm).
*   **Inisialisasi LCD**: Membuat objek `lcd` dengan alamat I2C `0x27` dan ukuran layar 16 kolom x 2 baris.

### Bagian 2: Variabel Status dan Fungsi Setup
```cpp
// ===== STATE =====
bool alarmAcknowledged = false;
bool lastButtonState = HIGH;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  lcd.init();
  lcd.backlight();
  startupSequence();
}
```
**Penjelasan:**
*   **Variabel State**:
    *   `alarmAcknowledged`: Menyimpan status apakah pengguna sudah menekan tombol untuk mematikan alarm (mute).
    *   `lastButtonState`: Menyimpan status terakhir tombol untuk keperluan fungsi *debounce*.
*   **Fungsi `setup()`**: Dijalankan sekali saat Arduino menyala. Membuka komunikasi Serial pada kecepatan 9600 bps, mengatur pin input/output, menginisialisasi layar LCD, dan memanggil fungsi `startupSequence()` untuk menampilkan animasi awal. Tombol menggunakan `INPUT_PULLUP` yang berarti secara default berlogika `HIGH`.

### Bagian 3: Fungsi Loop Utama
```cpp
void loop() {
  long dist = getDistance();
  bool buttonPressed = checkButton();

  // Reset alarm kalau button ditekan
  if (buttonPressed && alarmAcknowledged == false) {
    alarmAcknowledged = true;
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Kalau kendaraan mundur menjauh, reset acknowledged
  if (dist > ZONE_WARNING) {
    alarmAcknowledged = false;
  }

  updateLCD(dist);
  updateLED(dist);

  if (!alarmAcknowledged) {
    updateBuzzer(dist);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}
```
**Penjelasan:**
Fungsi `loop()` berjalan berulang kali tanpa henti.
1.  Membaca jarak dari sensor secara *real-time* dan mengecek status tombol.
2.  **Logika Tombol (Mute)**: Jika tombol ditekan saat alarm menyala, alarm akan dimatikan secara manual (`alarmAcknowledged = true`).
3.  **Logika Reset**: Jika mobil sudah mundur melebihi batas "Hati-hati" (`dist > ZONE_WARNING`), status mute direset otomatis ke `false` untuk persiapan kendaraan berikutnya.
4.  Memperbarui tampilan LCD, LED, dan bunyi Buzzer berdasarkan jarak terkini.

### Bagian 4: Pengukuran Jarak Sensor Ultrasonik
```cpp
// ===== JARAK =====
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}
```
**Penjelasan:**
*   Sensor dikirim sinyal "tembak" (Trigger) HIGH selama 10 mikrodetik untuk memancarkan gelombang suara.
*   Fungsi `pulseIn` akan menghitung lama waktu pin `ECHO_PIN` bernilai HIGH (waktu suara memantul kembali).
*   Jika tidak ada pantulan (duration == 0), dikembalikan angka sakti `999` (tidak ada objek).
*   Rumus `duration * 0.034 / 2` mengonversi waktu bolak-balik suara menjadi jarak sentimeter.

### Bagian 5: Kontrol Buzzer (Alarm Dinamis)
```cpp
// ===== BUZZER: makin dekat makin cepat =====
void updateBuzzer(long dist) {
  if (dist > ZONE_SAFE) {
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }

  int interval;
  if (dist <= ZONE_DANGER) {
    digitalWrite(BUZZER_PIN, HIGH);
    return;
  } else {
    interval = map(dist, ZONE_DANGER, ZONE_SAFE, 80, 800);
  }

  digitalWrite(BUZZER_PIN, HIGH);
  delay(60);
  digitalWrite(BUZZER_PIN, LOW);
  delay(interval);
}
```
**Penjelasan:**
*   Jika aman (> 60cm), buzzer mati.
*   Jika masuk area DANGER (< 10cm), buzzer menyala terus-menerus tanpa putus.
*   Di antara 10cm - 60cm, fungsi `map()` otomatis memproyeksikan skala jarak menjadi skala jeda interval. Semakin dekat jaraknya, semakin kecil jedanya (800ms menjadi 80ms), membuat suara peringatan semakin cepat.

### Bagian 6: Kontrol Lampu Indikator LED
```cpp
// ===== LED =====
void updateLED(long dist) {
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_GREEN, LOW);

  if (dist <= ZONE_DANGER) {
    digitalWrite(LED_RED, HIGH);
  } else if (dist <= ZONE_SAFE) {
    digitalWrite(LED_YELLOW, HIGH);
  } else {
    digitalWrite(LED_GREEN, HIGH);
  }
}
```
**Penjelasan:**
Mematikan semua lampu LED terlebih dahulu, lalu menyalakan sesuai rentang jarak:
*   `<= 10cm` (Bahaya): Nyalakan LED Merah.
*   `<= 60cm` (Peringatan): Nyalakan LED Kuning.
*   `> 60cm` (Aman): Nyalakan LED Hijau.

### Bagian 7: Tampilan Layar LCD
```cpp
// ===== LCD =====
void updateLCD(long dist) {
  lcd.setCursor(0, 0);

  if (dist >= 999) {
    lcd.print("Tidak ada objek ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    return;
  }

  // Baris 1: Jarak
  lcd.print("Jarak: ");
  lcd.print(dist);
  lcd.print(" cm      ");

  // Baris 2: Status
  lcd.setCursor(0, 1);
  if (alarmAcknowledged) {
    lcd.print("** ALARM RESET **");
  } else if (dist <= ZONE_DANGER) {
    lcd.print("!! BAHAYA STOP !!");
  } else if (dist <= ZONE_WARNING) {
    lcd.print("  Hati-hati...  ");
  } else if (dist <= ZONE_SAFE) {
    lcd.print("  Pelan-pelan.. ");
  } else {
    lcd.print("     AMAN :)    ");
  }
}
```
**Penjelasan:**
*   **Baris 1 (`setCursor(0,0)`)**: Selalu menampilkan angka jarak saat ini secara *real-time*. Tambahan spasi `"      "` berguna untuk menghapus sisa karakter lama di layar.
*   **Baris 2 (`setCursor(0,1)`)**: Menampilkan status. Prioritas tertinggi adalah status Mute (`** ALARM RESET **`). Jika tidak di-mute, tampilkan peringatan: `!! BAHAYA STOP !!`, `Hati-hati...`, `Pelan-pelan..`, atau `AMAN :)`.

### Bagian 8: Pembacaan Tombol Mute (Debounce)
```cpp
// ===== BUTTON (debounce) =====
bool checkButton() {
  bool current = digitalRead(BUTTON_PIN);
  if (current == LOW && lastButtonState == HIGH) {
    delay(50);
    lastButtonState = current;
    return true;
  }
  lastButtonState = current;
  return false;
}
```
**Penjelasan:**
Mengimplementasikan *software debouncing*. Tombol mekanik sering kali memantulkan sinyal kedip (noise) saat ditekan. Sistem mendeteksi perubahan status (dari tidak ditekan ke ditekan) dan memberikan jeda 50 milidetik sebelum merespons agar tidak terjadi *double-click* fiktif.

### Bagian 9: Animasi Awal Sistem (Startup Sequence)
```cpp
// ===== STARTUP =====
void startupSequence() {
  lcd.setCursor(0, 0);
  lcd.print("  SMART PARKING ");
  lcd.setCursor(0, 1);
  lcd.print("  ALERT SYSTEM  ");
  // LED sweep
  digitalWrite(LED_GREEN, HIGH); delay(300); digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, HIGH); delay(300); digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, HIGH); delay(300); digitalWrite(LED_RED, LOW);
  // Beep 2x
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(100);
    digitalWrite(BUZZER_PIN, LOW); delay(100);
  }
  delay(1000);
  lcd.clear();
}
```
**Penjelasan:**
Berjalan sekali saat sistem nyala. Menampilkan judul di LCD, menyalakan LED secara bergantian (*sweep*) Hijau -> Kuning -> Merah, dan menyalakan buzzer 2x. Ini berfungsi sebagai indikator kosmetik sekaligus *self-test* semua lampu dan bunyi.

---

## VIII. Cara Menjalankan (Instalasi & Upload)

1. **Persiapan Hardware**: Rangkai semua komponen sesuai dengan Skema Rangkaian di Bagian IV dan V. Colokkan kabel USB dari Arduino Uno ke Komputer/Laptop.
2. **Install Library**: 
   - Buka aplikasi **Arduino IDE**.
   - Buka menu **Sketch** -> **Include Library** -> **Manage Libraries...**
   - Cari dan install library `LiquidCrystal I2C` (oleh Frank de Brabander).
3. **Upload Kode**:
   - Buka file `03_Smart_Parking.ino` di Arduino IDE.
   - Buka menu **Tools**, pastikan **Board** diset ke `Arduino Uno`.
   - Pastikan **Port** sudah terpilih (sesuai port USB yang terhubung).
   - Klik tombol **Upload** (tombol panah ke kanan) dan tunggu hingga muncul pesan *"Done uploading"*.

## IX. Troubleshooting (Pemecahan Masalah)

Beberapa masalah yang mungkin terjadi saat praktikum dan cara mengatasinya:
- **Teks LCD tidak muncul / hanya tampil blok hitam**: Putar perlahan sekrup potensiometer (warna biru) di bagian belakang modul I2C menggunakan obeng plus kecil untuk mengatur kontras layar hingga tulisan terlihat jelas.
- **Jarak selalu menunjukkan angka 999 cm**: Pastikan kabel pin TRIG dan ECHO tidak terbalik pemasangannya. Pastikan juga objek tidak berada terlalu dekat (menempel pada sensor) atau di luar jangkauan (lebih dari 4 meter).
- **LCD tidak menyala sama sekali (Error I2C)**: Alamat modul I2C Anda mungkin berbeda. Ubah baris `LiquidCrystal_I2C lcd(0x27, 16, 2);` menjadi `LiquidCrystal_I2C lcd(0x3F, 16, 2);` lalu upload ulang.

## X. Kesimpulan Praktikum

Melalui proyek praktikum Sistem Parkir Cerdas ini, kelompok berhasil mengintegrasikan beberapa komponen elektronika dasar (Sensor Ultrasonik, LCD I2C, Buzzer, Modul Traffic Light, dan Push Button) untuk bekerja secara harmonis. Penggunaan fungsi `map()` terbukti sangat efektif untuk menghasilkan respons sistem alarm (buzzer) yang dinamis layaknya sensor parkir mundur pada kendaraan modern. Fitur *State Machine* juga berhasil diaplikasikan untuk fungsi *mute* peringatan, memberikan pengalaman pengguna yang lebih interaktif dan realistis.