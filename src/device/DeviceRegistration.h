#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include "firebase/FirebaseHelper.h"

class DeviceRegistration {
public:
  explicit DeviceRegistration(FirebaseHelper& firebase);
  void begin();
  static String createDeviceId();
  bool isRegisteredLocally() const;
  String getDeviceId() const;
  bool registerIfNeeded(const String& deviceId, const String& deviceName);
  bool syncRemoteRegistration();
  void clearLocalRegistration();

private:
  bool loadLocalRegistration();
  void saveLocalRegistration(const String& deviceId);
  String getDevicePath(const String& deviceId) const;

  FirebaseHelper& firebase;
  Preferences prefs;
  String storedDeviceId;
  bool registeredLocally = false;
  unsigned long lastSyncMs = 0;
  static constexpr unsigned long SYNC_INTERVAL_MS = 300000;
};
