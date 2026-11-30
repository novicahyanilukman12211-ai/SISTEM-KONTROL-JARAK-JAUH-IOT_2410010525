
# SISTEM KONTROL JARAK JAUH BERBASIS IoT

## Deskripsi Proyek
Proyek ini merupakan sistem Internet of Things (IoT) berbasis ESP32 untuk monitoring suhu dan pengendalian perangkat elektronik secara jarak jauh. Sistem menggunakan sensor DHT22, protokol MQTT dengan broker EMQX, serta Node-RED sebagai dashboard monitoring dan kontrol. Simulasi perangkat dilakukan menggunakan Wokwi.

## Pengembangan Proyek

### Level 1 — Monitoring Suhu dan Kontrol LED
- Monitoring suhu menggunakan sensor DHT22.
- Pengiriman data suhu melalui MQTT.
- Menampilkan suhu pada dashboard Node-RED.
- Kontrol LED ON/OFF secara jarak jauh.

### Level 2 — Kontrol PWM dan Alarm Suhu
- Pengaturan intensitas LED menggunakan PWM (0–255).
- Monitoring suhu secara real-time.
- Alarm otomatis aktif ketika suhu melebihi 35°C.
- Pengujian kondisi alarm aktif dan tidak aktif.

### Level 3 — Mode AUTO/MANUAL dan Kontrol Aktuator
- Pemilihan mode AUTO dan MANUAL.
- Kontrol buzzer melalui dashboard.
- Pengaturan sudut servo melalui dashboard.
- Mode AUTO mengaktifkan alarm dan buzzer serta menggerakkan servo ke 90° ketika suhu di atas 35°C.
- Pada suhu 35°C atau lebih rendah, buzzer dan alarm OFF serta servo berada pada 0°.

## Teknologi dan Perangkat
- ESP32
- Sensor DHT22
- LED dan resistor
- Buzzer
- Servo motor
- Wokwi
- EMQX MQTT Broker
- Node-RED

## Struktur Repository
- `Level_1_Monitoring_Suhu_dan_Kontrol_LED/`
- `Level_2_Kontrol_PWM_dan_Alarm_Suhu/`
- `Level_3_Kontrol_Mode_Auto_Manual_dan_Aktuator/`

Setiap folder level berisi program ESP32, diagram rangkaian, flow Node-RED, tautan simulasi Wokwi, dan dokumentasi pengujian.

## Dokumentasi
Dokumentasi screenshot dan video demonstrasi proyek tersedia di dalam repository.

