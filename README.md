# HYDRIVA — Smart Irrigation

HYDRIVA adalah prototipe sistem irigasi otomatis berbasis ESP32. Sistem membaca
kelembapan tanah dan ketinggian air tandon, lalu mengendalikan simulasi pompa
penyiraman dan pompa pengisian. Rancangan ini dibuat untuk membantu penggunaan
air yang lebih terukur dan diuji menggunakan simulasi Wokwi.

> **Status prototipe:** kode saat ini belum menggunakan Wi-Fi atau layanan
> pemantauan jarak jauh. Kelembapan tanah disimulasikan dengan potensiometer,
> sedangkan dua LED mewakili pompa. Jadi, fitur IoT jarak jauh dan kendali pompa
> fisik belum diimplementasikan.

## Cara kerja

- Potensiometer pada GPIO 34 menghasilkan nilai kelembapan simulasi.
- HC-SR04 mengukur jarak permukaan air dari sensor. Jarak dikonversi menjadi
  persentase isi tandon dengan asumsi tinggi tandon 30 cm.
- Pompa penyiraman aktif saat kelembapan di bawah 30% dan isi tandon di atas
  20%.
- Pompa pengisian aktif saat isi tandon 20% atau kurang dan berhenti saat
  mencapai 80%. Di antara 20% dan 80%, status pompa pengisian dipertahankan.
- Buzzer aktif saat isi tandon 20% atau kurang.
- LCD I2C 16×2 menampilkan kelembapan dan isi tandon; Serial Monitor menampilkan
  pembacaan sensor serta status pompa.

## Komponen dan pin

| Komponen/fungsi | Pin ESP32 |
| --- | --- |
| Potensiometer (simulasi kelembapan), SIG | GPIO 34 |
| HC-SR04, TRIG | GPIO 5 |
| HC-SR04, ECHO | GPIO 18 |
| Pompa penyiraman (LED simulasi) | GPIO 26 |
| Pompa pengisian (LED simulasi) | GPIO 27 |
| Buzzer | GPIO 25 |
| LCD I2C, SDA | GPIO 21 |
| LCD I2C, SCL | GPIO 22 |

Alamat LCD yang digunakan kode adalah `0x27`.

## Menjalankan simulasi di Wokwi

Berkas `diagram.json` berisi rangkaian ESP32, potensiometer, HC-SR04, LCD,
dua LED, dan buzzer. Source code ada di `main.c`, tetapi isinya menggunakan
Arduino C++ (`setup()`, `loop()`, dan library Arduino), bukan program C biasa.

1. Buka [Wokwi](https://wokwi.com/) dan buat proyek ESP32 dengan framework
   **Arduino**.
2. Salin isi `main.c` ke sketch Arduino proyek, misalnya `sketch.ino`.
3. Impor atau sesuaikan rangkaian dari `diagram.json` pada proyek Wokwi.
4. Pastikan library **LiquidCrystal_I2C** tersedia di proyek. Berkas
   `libraries.txt` yang ada saat ini belum mencantumkan library tersebut.
5. Jalankan simulasi. Putar potensiometer untuk mengubah kelembapan dan ubah
   jarak HC-SR04 untuk menguji kondisi tandon.
6. Buka Serial Monitor pada baud rate **115200** untuk melihat nilai sensor dan
   status pompa.

## Menjalankan pada ESP32 fisik (Arduino IDE)

1. Pasang Arduino IDE dan tambahkan dukungan board **ESP32 by Espressif
   Systems** melalui Boards Manager.
2. Pasang library **LiquidCrystal_I2C** melalui Library Manager.
3. Buat sketch Arduino baru dan salin isi `main.c` ke file `.ino` (contoh:
   `HYDRIVA.ino`). File `.c` saat ini perlu dipindahkan ke sketch Arduino karena
   kode menggunakan C++ dan API Arduino.
4. Hubungkan komponen mengikuti tabel pin di atas, pilih board ESP32 yang sesuai
   dan port perangkat, lalu klik **Upload**.
5. Buka Serial Monitor dengan baud rate **115200**.

**Perhatian untuk perangkat fisik:** GPIO ESP32 bekerja pada 3,3 V. Jangan
menghubungkan pin ECHO HC-SR04 5 V langsung ke ESP32; gunakan pembagi tegangan
atau level shifter. Pompa juga tidak boleh ditenagai langsung dari GPIO: gunakan
driver relay/MOSFET yang sesuai dan catu daya pompa terpisah. LED pada diagram
Wokwi hanya indikator simulasi, bukan pompa sungguhan.
