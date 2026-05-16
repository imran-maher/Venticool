#include <Arduino.h>
#include "Secrets.h"
#include "wifi/WiFiHelper.h"
#include "firebase/FirebaseHelper.h"

const int LED_PIN = 2;

WiFiCredentials wifiCredentials = {
  WIFI_SSID,
  WIFI_PASSWORD
};

FirebaseCredentials fbCredentials = {
  FIREBASE_API_KEY,
  FIREBASE_EMAIL,
  FIREBASE_PASSWORD,
  FIREBASE_DATABASE_URL
};

WiFiHelper wifi(wifiCredentials);
FirebaseHelper firebase(fbCredentials);

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Starting ESP32 Firebase example...");

  wifi.begin();
  if (wifi.isConnected()) {
    Serial.println("WiFi connected");
    firebase.begin();
    Serial.println("Firebase initialized");
    digitalWrite(LED_PIN, HIGH);
    firebase.sendStatus("/esp32/status", "connected");
  } else {
    Serial.println("WiFi connection failed");
  }
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(firebase.isConnected() ? 200 : 1000);
  digitalWrite(LED_PIN, LOW);
  delay(firebase.isConnected() ? 200 : 1000);
}