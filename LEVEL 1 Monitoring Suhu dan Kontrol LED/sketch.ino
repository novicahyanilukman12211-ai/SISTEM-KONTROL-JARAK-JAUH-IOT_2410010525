
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ===============================
// KONFIGURASI WIFI WOKWI
// ===============================
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ===============================
// KONFIGURASI MQTT EMQX
// ===============================
const char* MQTT_SERVER = "broker.emqx.io";
const int MQTT_PORT = 1883;

const char* TOPIC_SUHU =
  "iot/2410010525/sensor/suhu";

const char* TOPIC_KONTROL_LED =
  "iot/2410010525/aktuator/led";

const char* TOPIC_STATUS_LED =
  "iot/2410010525/status/led";

// ===============================
// KONFIGURASI PIN
// ===============================
#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2

// ===============================
// OBJEK
// ===============================
WiFiClient espClient;
PubSubClient mqtt(espClient);
DHT dht(DHTPIN, DHTTYPE);

unsigned long previousMillis = 0;
const long interval = 5000;

bool ledState = false;

// ===============================
// KONEKSI WIFI
// ===============================
void connectWiFi() {
  Serial.print("Menghubungkan WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi terhubung!");
  Serial.println(WiFi.localIP());
}

// ===============================
// CALLBACK MQTT
// ===============================
void callback(char* topic, byte* payload,
              unsigned int length) {

  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Perintah diterima: ");
  Serial.println(message);

  if (String(topic) == TOPIC_KONTROL_LED) {

    if (message == "ON") {
      ledState = true;
    }
    else if (message == "OFF") {
      ledState = false;
    }

    digitalWrite(LED_PIN, ledState ? HIGH : LOW);

    // Kirim feedback status LED
    mqtt.publish(
      TOPIC_STATUS_LED,
      ledState ? "ON" : "OFF",
      true
    );

    Serial.print("Status LED: ");
    Serial.println(ledState ? "ON" : "OFF");
  }
}

// ===============================
// KONEKSI MQTT
// ===============================
void reconnectMQTT() {

  while (!mqtt.connected()) {

    Serial.print("Menghubungkan MQTT...");

    if (mqtt.connect("ESP32Client-2410010525")) {

      Serial.println("Berhasil!");

      mqtt.subscribe(TOPIC_KONTROL_LED);

      Serial.println("Subscribe kontrol LED berhasil");

      mqtt.publish(
        TOPIC_STATUS_LED,
        ledState ? "ON" : "OFF",
        true
      );

    } else {

      Serial.print("Gagal, kode: ");
      Serial.println(mqtt.state());

      delay(2000);
    }
  }
}

// ===============================
// SETUP
// ===============================
void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  connectWiFi();

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(callback);

  Serial.println("Sistem IoT siap!");
}

// ===============================
// LOOP
// ===============================
void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!mqtt.connected()) {
    reconnectMQTT();
  }

  mqtt.loop();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    float suhu = dht.readTemperature();

    if (isnan(suhu)) {
      Serial.println("Gagal membaca DHT22!");
      return;
    }

    char buffer[10];
    dtostrf(suhu, 1, 2, buffer);

    mqtt.publish(TOPIC_SUHU, buffer);

    Serial.print("Suhu: ");
    Serial.print(suhu);
    Serial.println(" C");

    Serial.println("Data suhu berhasil dikirim!");
  }
}
