#pragma once

#include <Arduino.h>
#include <WiFi.h>

struct WiFiCredentials {
  const char* ssid;
  const char* password;
};

class WiFiHelper {
public:
  explicit WiFiHelper(const WiFiCredentials& creds);
  void begin();
  bool isConnected() const;

private:
  WiFiCredentials credentials;
  bool connectedFlag = false;
};
