#pragma once

#include <Arduino.h>
#include <Firebase_ESP_Client.h>

struct FirebaseCredentials {
  const char* apiKey;
  const char* userEmail;
  const char* userPassword;
  const char* databaseURL;
};

class FirebaseHelper {
public:
  explicit FirebaseHelper(const FirebaseCredentials& creds);
  void begin();
  bool isConnected() const;
  bool sendStatus(const char* path, const char* value);
  bool pathExists(const char* path);
  bool registerDevice(const char* nodePath,
                      const char* deviceId,
                      const char* deviceName,
                      const char* ownerStatus,
                      const char* onlineStatus,
                      const char* soldStatus);

private:
  FirebaseCredentials credentials;
  FirebaseAuth auth;
  FirebaseConfig config;
  FirebaseData fbdo;
  bool connectedFlag = false;
};
