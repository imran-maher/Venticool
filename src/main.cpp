#include <Arduino.h>
#include "Secrets.h"
#include "wifi/WiFiHelper.h"
#include "firebase/FirebaseHelper.h"
#include "device/DeviceRegistration.h"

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
DeviceRegistration deviceRegistration(firebase);

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Starting ESP32 Firebase registration...");

  wifi.begin();
  if (!wifi.isConnected()) {
    Serial.println("WiFi connection failed");
    return;
  }

  Serial.println("WiFi connected");

  firebase.begin();
  if (!firebase.isConnected()) {
    Serial.println("Firebase initialization failed");
    return;
  }

  deviceRegistration.begin();
  String deviceId = DeviceRegistration::createDeviceId();
  bool registered = deviceRegistration.registerIfNeeded(deviceId, "venticool");

  if (registered) {
    Serial.printf("Device registered or already exists: %s\n", deviceId.c_str());
  } else {
    Serial.println("Device registration failed");
  }

  digitalWrite(LED_PIN, HIGH);
}

void loop() {
  if (firebase.isConnected()) {
    if (!deviceRegistration.syncRemoteRegistration()) {
      String deviceId = DeviceRegistration::createDeviceId();
      deviceRegistration.registerIfNeeded(deviceId, "venticool");
    }
  }

  digitalWrite(LED_PIN, HIGH);
  delay(2000);
  digitalWrite(LED_PIN, LOW);
  delay(2000);
}