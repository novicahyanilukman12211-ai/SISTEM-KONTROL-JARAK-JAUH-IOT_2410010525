
# LEVEL 2 — Kontrol PWM dan Alarm Suhu

## Deskripsi
Level 2 merupakan pengembangan dari Level 1 dengan penambahan pengaturan intensitas LED menggunakan PWM dan sistem alarm suhu otomatis.

## Fitur
- Monitoring suhu menggunakan sensor DHT22.
- Pengiriman data melalui MQTT dengan broker EMQX.
- Monitoring melalui dashboard Node-RED.
- Kontrol LED ON dan OFF.
- Pengaturan intensitas LED menggunakan PWM dengan rentang 0–255.
- Alarm suhu otomatis aktif ketika suhu melebihi 35°C.
- Pengujian kondisi alarm ON dan OFF.

## Komponen dan Teknologi
- ESP32
- Sensor DHT22
- LED dan resistor
- Wokwi
- EMQX MQTT Broker
- Node-RED

## File Proyek
- `sketch.ino` — Program ESP32.
- `diagram.json` — Rancangan rangkaian Wokwi.
- `flows.json` — Flow Node-RED.
- `Link_Project_Wokwi.txt` — Tautan simulasi Wokwi.

## Dokumentasi
Screenshot pengujian tersedia di folder dokumentasi Level 2.
