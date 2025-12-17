#include <WiFi.h>
#include <FirebaseESP32.h>

// Константы для Wi-Fi
const char* ssid = "MEO-2hzF96460";
const char* password = "FpxA9bv8";

// Константы для Firebase
#define FIREBASE_HOST "booking-ee47f-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "m3uCFaiui2EXuQdpZGuuIgwgarKXH5lojbhUgF5b"

FirebaseData fbdo;

// Переменные для работы с датчиком
float baseTemp = 22.0;
float tempCoefficient = 1.0;
float sinAmplitude = 8.0;
float sinPeriodMinutes = 60.0;
float noiseAmount = 1.5;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA); // Устанавливаем режим Wi-Fi клиента
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH, fbdo);
  Firebase.reconnectWiFi(true);
}

void loop() {
  // Генерация фиктивного значения температуры
  float fakeTemp = generateFakeTemperature();
  Serial.println("Fake temperature: " + String(fakeTemp));

  // Отправка данных в Firebase
  if (Firebase.setFloat(fbdo, "/devices/Pod_01_Claw_01/temperature", fakeTemp)) {
    Serial.println("Data sent to Firebase");
  } else {
    Serial.println("Failed to send data to Firebase");
  }

  delay(5000); // Задержка перед следующим измерением
}

float generateFakeTemperature() {
  unsigned long secondsRunning = millis() / 1000;
  float wave = sinAmplitude * sin(2.0 * PI * secondsRunning / (sinPeriodMinutes * 60.0));
  float noise = noiseAmount * ((float)random(-1000, 1000) / 1000.0);
  return baseTemp + wave + noise;
}
