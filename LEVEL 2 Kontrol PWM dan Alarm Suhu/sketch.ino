
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* MQTT_SERVER = "broker.emqx.io";
const int MQTT_PORT = 1883;

const char* TOPIC_SUHU = "iot/2410010525/sensor/suhu";
const char* TOPIC_KONTROL_LED = "iot/2410010525/aktuator/led";
const char* TOPIC_PWM = "iot/2410010525/aktuator/pwm";
const char* TOPIC_STATUS_LED = "iot/2410010525/status/led";
const char* TOPIC_ALARM = "iot/2410010525/alarm/suhu";

#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2

WiFiClient espClient;
PubSubClient mqtt(espClient);
DHT dht(DHTPIN, DHTTYPE);

unsigned long previousMillis = 0;
const long interval = 5000;

int pwmValue = 0;
bool alarmState = false;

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

void updateLED() {
  analogWrite(LED_PIN, pwmValue);

  mqtt.publish(TOPIC_STATUS_LED,
               pwmValue > 0 ? "ON" : "OFF", true);

  Serial.print("PWM LED: ");
  Serial.println(pwmValue);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Perintah diterima: ");
  Serial.println(message);

  if (String(topic) == TOPIC_KONTROL_LED) {
    if (message == "ON") {
      pwmValue = 255;
    } else if (message == "OFF") {
      pwmValue = 0;
    }

    updateLED();
  }

  if (String(topic) == TOPIC_PWM) {
    pwmValue = constrain(message.toInt(), 0, 255);
    updateLED();
  }
}

void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Menghubungkan MQTT...");

    if (mqtt.connect("ESP32Client-2410010525")) {
      Serial.println("Berhasil!");

      mqtt.subscribe(TOPIC_KONTROL_LED);
      mqtt.subscribe(TOPIC_PWM);

      Serial.println("Subscribe kontrol LED dan PWM berhasil!");

      updateLED();
    } else {
      Serial.print("Gagal, kode: ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0);

  dht.begin();

  connectWiFi();

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(callback);

  Serial.println("Sistem IoT Level 2 siap!");
}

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

    bool newAlarmState = (suhu > 35.0);

    if (newAlarmState != alarmState) {
      alarmState = newAlarmState;

      mqtt.publish(TOPIC_ALARM,
                   alarmState ? "ON" : "OFF", true);

      Serial.print("Alarm suhu: ");
      Serial.println(alarmState ? "AKTIF" : "NONAKTIF");
    }
  }
}
