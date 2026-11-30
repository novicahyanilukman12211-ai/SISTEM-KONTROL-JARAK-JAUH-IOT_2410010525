
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ESP32Servo.h>

// WIFI
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// MQTT
const char* MQTT_SERVER = "broker.emqx.io";
const int MQTT_PORT = 1883;

// TOPIK MQTT
const char* TOPIC_SUHU = "iot/2410010525/sensor/suhu";
const char* TOPIC_LED = "iot/2410010525/aktuator/led";
const char* TOPIC_PWM = "iot/2410010525/aktuator/pwm";
const char* TOPIC_MODE = "iot/2410010525/kontrol/mode";
const char* TOPIC_BUZZER = "iot/2410010525/aktuator/buzzer";
const char* TOPIC_SERVO = "iot/2410010525/aktuator/servo";

const char* TOPIC_STATUS_LED = "iot/2410010525/status/led";
const char* TOPIC_STATUS_MODE = "iot/2410010525/status/mode";
const char* TOPIC_STATUS_BUZZER = "iot/2410010525/status/buzzer";
const char* TOPIC_STATUS_SERVO = "iot/2410010525/status/servo";
const char* TOPIC_ALARM = "iot/2410010525/alarm/suhu";

// PIN ESP32
#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2
#define BUZZER_PIN 4
#define SERVO_PIN 13

WiFiClient espClient;
PubSubClient mqtt(espClient);
DHT dht(DHTPIN, DHTTYPE);
Servo myServo;

// VARIABEL
unsigned long previousMillis = 0;
const long interval = 5000;

int pwmValue = 0;
int servoAngle = 0;

bool buzzerState = false;
bool alarmState = false;
bool autoMode = true;
bool suhuValid = false;

float suhuTerakhir = 0;

// WIFI
bool connectWiFi() {
  Serial.println("Menghubungkan WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(1000);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi terhubung!");
    Serial.println(WiFi.localIP());
    return true;
  }

  Serial.print("WiFi gagal. Status: ");
  Serial.println(WiFi.status());
  return false;
}

// STATUS LED
void updateLED() {
  // Sementara menggunakan ON/OFF untuk tes servo
  digitalWrite(LED_PIN, pwmValue > 0 ? HIGH : LOW);

  mqtt.publish(TOPIC_STATUS_LED,
               pwmValue > 0 ? "ON" : "OFF", true);

  Serial.print("PWM LED: ");
  Serial.println(pwmValue);
}

// STATUS BUZZER
void updateBuzzer(bool state) {
  buzzerState = state;
  digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);

  mqtt.publish(TOPIC_STATUS_BUZZER,
               buzzerState ? "ON" : "OFF", true);

  Serial.print("Status Buzzer: ");
  Serial.println(buzzerState ? "ON" : "OFF");
}

// STATUS SERVO
void updateServo(int angle) {
  servoAngle = constrain(angle, 0, 180);
  myServo.write(servoAngle);

  char buffer[5];
  snprintf(buffer, sizeof(buffer), "%d", servoAngle);

  mqtt.publish(TOPIC_STATUS_SERVO, buffer, true);

  Serial.print("Sudut Servo: ");
  Serial.println(servoAngle);
}

// MODE OTOMATIS
void updateAutoMode() {
  if (!suhuValid) {
    updateBuzzer(false);
    updateServo(0);
    return;
  }

  if (suhuTerakhir > 35.0) {
    updateBuzzer(true);
    updateServo(90);
  } else {
    updateBuzzer(false);
    updateServo(0);
  }
}

// CALLBACK MQTT
void callback(char* topic, byte* payload,
              unsigned int length) {
  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Perintah diterima: ");
  Serial.println(message);

  String receivedTopic = String(topic);

  if (receivedTopic == TOPIC_LED) {
    if (message == "ON") {
      pwmValue = 255;
    } else if (message == "OFF") {
      pwmValue = 0;
    }
    updateLED();
  }

  if (receivedTopic == TOPIC_PWM) {
    pwmValue = constrain(message.toInt(), 0, 255);
    updateLED();
  }

  if (receivedTopic == TOPIC_MODE) {
    if (message == "AUTO") {
      autoMode = true;
    } else if (message == "MANUAL") {
      autoMode = false;
    }

    mqtt.publish(TOPIC_STATUS_MODE,
                 autoMode ? "AUTO" : "MANUAL", true);

    Serial.print("Mode: ");
    Serial.println(autoMode ? "AUTO" : "MANUAL");

    if (autoMode) {
      updateAutoMode();
    }
  }

  if (receivedTopic == TOPIC_BUZZER && !autoMode) {
    if (message == "ON") {
      updateBuzzer(true);
    } else if (message == "OFF") {
      updateBuzzer(false);
    }
  }

  if (receivedTopic == TOPIC_SERVO && !autoMode) {
    updateServo(message.toInt());
  }
}

// KONEKSI MQTT
void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Menghubungkan MQTT...");

    if (mqtt.connect("ESP32Client-2410010525")) {
      Serial.println("Berhasil!");

      mqtt.subscribe(TOPIC_LED);
      mqtt.subscribe(TOPIC_PWM);
      mqtt.subscribe(TOPIC_MODE);
      mqtt.subscribe(TOPIC_BUZZER);
      mqtt.subscribe(TOPIC_SERVO);

      Serial.println("Subscribe semua kontrol berhasil!");

      updateLED();

      mqtt.publish(TOPIC_STATUS_MODE,
                   autoMode ? "AUTO" : "MANUAL", true);

      mqtt.publish(TOPIC_STATUS_BUZZER,
                   buzzerState ? "ON" : "OFF", true);

      char buffer[5];
      snprintf(buffer, sizeof(buffer), "%d", servoAngle);
      mqtt.publish(TOPIC_STATUS_SERVO, buffer, true);

    } else {
      Serial.print("Gagal, kode: ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

// SETUP
void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  myServo.setPeriodHertz(50);
  myServo.attach(SERVO_PIN, 500, 2400);
  myServo.write(0);

  connectWiFi();

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(callback);

  Serial.println("Sistem IoT Level 3 siap!");
}

// LOOP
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

    suhuTerakhir = suhu;
    suhuValid = true;

    char buffer[10];
    dtostrf(suhu, 1, 2, buffer);

    mqtt.publish(TOPIC_SUHU, buffer);

    Serial.print("Suhu: ");
    Serial.print(suhu);
    Serial.println(" C");

    bool newAlarmState = (suhu > 35.0);

    if (newAlarmState != alarmState) {
      alarmState = newAlarmState;

      mqtt.publish(TOPIC_ALARM,
                   alarmState ? "ON" : "OFF", true);

      Serial.print("Alarm suhu: ");
      Serial.println(alarmState ? "AKTIF" : "NONAKTIF");
    }

    if (autoMode) {
      updateAutoMode();
    }
  }
}
