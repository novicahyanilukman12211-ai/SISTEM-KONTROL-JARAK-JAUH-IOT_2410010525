
# LEVEL 3 — Mode AUTO/MANUAL dan Kontrol Aktuator

## Deskripsi
Level 3 merupakan pengembangan sistem IoT dengan penambahan mode operasi AUTO dan MANUAL serta pengendalian aktuator berupa buzzer dan servo melalui dashboard Node-RED.

## Fitur
- Monitoring suhu menggunakan sensor DHT22.
- Komunikasi MQTT menggunakan broker EMQX.
- Pengendalian LED.
- Pemilihan mode AUTO dan MANUAL.
- Kontrol buzzer melalui dashboard.
- Pengaturan sudut servo secara manual.
- Alarm suhu otomatis ketika suhu melebihi 35°C.

## Cara Kerja Mode AUTO
- Suhu di atas 35°C: alarm aktif, buzzer ON, dan servo bergerak ke 90°.
- Suhu 35°C atau lebih rendah: alarm tidak aktif, buzzer OFF, dan servo berada di 0°.

## Cara Kerja Mode MANUAL
Pengguna dapat mengendalikan buzzer dan menentukan sudut servo melalui dashboard Node-RED.

## Komponen dan Teknologi
- ESP32
- Sensor DHT22
- LED dan resistor
- Buzzer
- Servo motor
- Wokwi
- EMQX MQTT Broker
- Node-RED

## File Proyek
- `sketch.ino` — Program ESP32.
- `diagram.json` — Rancangan rangkaian Wokwi.
- `flows.json` — Flow Node-RED.
- `Link_Project_Wokwi.txt` — Tautan simulasi Wokwi.

## Dokumentasi
Screenshot pengujian tersedia di folder dokumentasi Level 3.
