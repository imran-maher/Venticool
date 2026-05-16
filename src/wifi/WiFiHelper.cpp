#include "WiFiHelper.h"

WiFiHelper::WiFiHelper(const WiFiCredentials& creds)
    : credentials(creds) {}

void WiFiHelper::begin() {
  WiFi.begin(credentials.ssid, credentials.password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(500);
  }
  Serial.println("\nWiFi connected");
  connectedFlag = true;
}

bool WiFiHelper::isConnected() const {
  return connectedFlag;
}
