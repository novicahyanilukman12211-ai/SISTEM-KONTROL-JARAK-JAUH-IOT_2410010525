
# LEVEL 1 — Monitoring Suhu dan Kontrol LED

## Deskripsi
Level 1 merupakan tahap awal sistem IoT untuk monitoring suhu dan pengendalian LED secara jarak jauh menggunakan ESP32, sensor DHT22, MQTT EMQX, dan dashboard Node-RED.

## Fitur
- Membaca suhu menggunakan sensor DHT22.
- Mengirim data suhu melalui protokol MQTT.
- Menggunakan EMQX sebagai MQTT Broker.
- Menampilkan suhu pada dashboard Node-RED.
- Mengendalikan LED ON dan OFF melalui dashboard.
- Menguji komunikasi ESP32, EMQX, dan Node-RED.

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
Screenshot pengujian tersedia di folder dokumentasi Level 1.
