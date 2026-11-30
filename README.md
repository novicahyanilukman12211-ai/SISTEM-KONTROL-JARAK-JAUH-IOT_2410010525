
# SISTEM KONTROL JARAK JAUH IoT_2410010525

**Proyek Internet of Things (IoT) — Monitoring dan Pengendalian Perangkat Jarak Jauh**

## 1. Deskripsi Proyek

Proyek ini merupakan implementasi sistem Internet of Things (IoT) yang dirancang untuk melakukan monitoring suhu dan pengendalian perangkat elektronik secara jarak jauh menggunakan mikrokontroler ESP32.

Sistem menggunakan sensor DHT22 untuk membaca suhu lingkungan. Data hasil pembacaan sensor dikirimkan melalui protokol komunikasi MQTT dengan memanfaatkan EMQX sebagai MQTT Broker. Selanjutnya, Node-RED digunakan sebagai platform untuk membangun dashboard yang berfungsi menampilkan informasi sensor serta memberikan perintah pengendalian perangkat.

Seluruh rangkaian sistem dikembangkan dan diuji melalui simulasi Wokwi. Proyek ini dikembangkan secara bertahap menjadi tiga level, mulai dari monitoring suhu dan kontrol LED, pengaturan intensitas LED serta alarm suhu, hingga penerapan mode AUTO/MANUAL dengan pengendalian buzzer dan servo.

## 2. Tujuan Proyek

1. Memahami penerapan konsep Internet of Things (IoT).
2. Mengimplementasikan komunikasi MQTT antara ESP32 dan Node-RED.
3. Menggunakan EMQX sebagai perantara komunikasi data.
4. Membangun dashboard monitoring dan kontrol menggunakan Node-RED.
5. Mengimplementasikan sistem monitoring suhu menggunakan sensor DHT22.
6. Mengendalikan aktuator secara jarak jauh melalui dashboard.
7. Mengembangkan sistem kontrol otomatis berdasarkan nilai suhu.

## 3. Teknologi dan Komponen yang Digunakan

### Perangkat Keras
- ESP32 sebagai mikrokontroler utama.
- Sensor DHT22 untuk membaca suhu.
- LED sebagai indikator dan objek pengendalian.
- Resistor sebagai komponen pendukung rangkaian LED.
- Buzzer sebagai indikator alarm suara.
- Servo motor sebagai aktuator penggerak.

### Perangkat Lunak dan Platform
- **Wokwi** — Platform simulasi rangkaian dan mikrokontroler.
- **EMQX MQTT Broker** — Broker untuk komunikasi data menggunakan protokol MQTT.
- **Node-RED** — Platform untuk membangun flow, monitoring, dan dashboard kontrol.
- **Arduino IDE / Wokwi Editor** — Lingkungan penulisan dan pengembangan program ESP32.

## 4. Pengembangan Sistem

Proyek ini dibagi menjadi tiga level pengembangan sebagai berikut.

### LEVEL 1 — Monitoring Suhu dan Kontrol LED

Level 1 merupakan tahap awal pengembangan sistem IoT yang berfokus pada monitoring suhu dan pengendalian LED secara jarak jauh.

**Fitur utama:**
- Membaca suhu lingkungan menggunakan sensor DHT22.
- Mengirimkan data suhu dari ESP32 melalui MQTT.
- Menggunakan EMQX sebagai MQTT Broker.
- Menampilkan data suhu melalui dashboard Node-RED.
- Mengendalikan LED dengan perintah ON dan OFF dari dashboard.
- Menguji komunikasi antara ESP32, EMQX, dan Node-RED.

**Hasil yang diharapkan:** Sistem dapat menampilkan data suhu dan mengendalikan kondisi LED secara jarak jauh melalui dashboard Node-RED.

### LEVEL 2 — Kontrol PWM dan Alarm Suhu

Level 2 merupakan pengembangan dari Level 1 dengan penambahan fitur pengaturan intensitas LED menggunakan PWM dan sistem alarm suhu otomatis.

**Fitur utama:**
- Mempertahankan fitur monitoring suhu pada Level 1.
- Mengendalikan LED dengan perintah ON dan OFF.
- Mengatur intensitas cahaya LED menggunakan PWM dengan rentang nilai 0–255.
- Mengimplementasikan alarm otomatis berdasarkan suhu.
- Mengaktifkan alarm ketika suhu melebihi 35°C.
- Menguji kondisi alarm aktif dan tidak aktif.

**Hasil yang diharapkan:** Sistem dapat mengatur intensitas LED serta memberikan peringatan otomatis ketika suhu melewati batas yang ditentukan.

### LEVEL 3 — Kontrol Mode AUTO/MANUAL dan Aktuator

Level 3 merupakan pengembangan lanjutan dengan penambahan dua mode operasi, yaitu AUTO dan MANUAL, serta pengendalian aktuator berupa buzzer dan servo.

**Fitur utama:**
- Monitoring suhu menggunakan sensor DHT22.
- Pengendalian LED.
- Pemilihan mode operasi AUTO dan MANUAL.
- Pengendalian buzzer melalui dashboard.
- Pengaturan sudut servo melalui dashboard.
- Pemantauan status aktuator melalui dashboard.
- Sistem alarm otomatis berdasarkan batas suhu 35°C.

**Cara kerja mode AUTO:**
- Suhu di atas 35°C: alarm aktif, buzzer ON, dan servo bergerak ke sudut 90°.
- Suhu 35°C atau lebih rendah: alarm tidak aktif, buzzer OFF, dan servo berada pada sudut 0°.

**Cara kerja mode MANUAL:**

Pengguna dapat mengendalikan buzzer dan mengatur sudut pergerakan servo melalui dashboard Node-RED sesuai kebutuhan.

**Hasil yang diharapkan:** Sistem dapat menjalankan pengendalian otomatis berdasarkan suhu serta menyediakan kendali manual terhadap aktuator melalui dashboard.

## 5. Arsitektur Sistem

Alur komunikasi dan pengendalian sistem secara umum adalah sebagai berikut:

1. Sensor DHT22 membaca suhu lingkungan.
2. ESP32 memproses hasil pembacaan sensor.
3. ESP32 mengirimkan data melalui protokol MQTT.
4. EMQX menerima dan meneruskan pesan MQTT.
5. Node-RED menerima data untuk ditampilkan pada dashboard.
6. Pengguna memberikan perintah melalui dashboard Node-RED.
7. Perintah dikirim kembali melalui MQTT menuju ESP32.
8. ESP32 menjalankan perintah untuk mengendalikan aktuator sesuai level sistem.

## 6. Struktur Repository

Repository ini disusun berdasarkan tiga level pengembangan:

- `Level_1_Monitoring_Suhu_dan_Kontrol_LED/`
- `Level_2_Kontrol_PWM_dan_Alarm_Suhu/`
- `Level_3_Kontrol_Mode_Auto_Manual_dan_Aktuator/`

Setiap folder level memuat:
- `README.md` — Penjelasan dan dokumentasi masing-masing level.
- `sketch.ino` — Source code ESP32.
- `diagram.json` — File rangkaian simulasi Wokwi.
- `flows.json` — File flow Node-RED.
- `Link_Project_Wokwi.txt` — Tautan simulasi Wokwi.
- Folder screenshot — Dokumentasi hasil pengujian.
- Video demo — Rekaman demonstrasi masing-masing level.

## 7. Dokumentasi dan Pengujian

Dokumentasi proyek mencakup:
- Tampilan flow Node-RED.
- Dashboard monitoring dan kontrol.
- Hasil pengujian komunikasi MQTT.
- Hasil pengujian sensor dan aktuator.
- Rangkaian simulasi Wokwi.
- Video demonstrasi untuk setiap level.

Seluruh dokumentasi disusun berdasarkan tahapan pengembangan Level 1, Level 2, dan Level 3.

## 8. Kesimpulan

Proyek ini mengimplementasikan sistem Internet of Things berbasis ESP32 yang mengintegrasikan monitoring suhu, komunikasi MQTT, dashboard Node-RED, dan pengendalian aktuator secara jarak jauh.

Pengembangan dilakukan secara bertahap melalui tiga level, mulai dari monitoring suhu dan kontrol LED, penambahan pengaturan PWM dan alarm suhu, hingga penerapan mode AUTO/MANUAL dengan pengendalian buzzer dan servo.

Melalui proyek ini, penerapan komunikasi IoT, monitoring data sensor, dan sistem kontrol otomatis dapat dipelajari serta diuji melalui simulasi Wokwi.

---

**Identitas Proyek**

- Nama Proyek: Sistem Kontrol Jarak Jauh Berbasis IoT
- Nomor Identitas: 2410010525
- Platform Simulasi: Wokwi
- MQTT Broker: EMQX
- Platform Monitoring dan Kontrol: Node-RED
