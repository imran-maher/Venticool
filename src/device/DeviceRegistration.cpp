#include "DeviceRegistration.h"
#include <WiFi.h>

DeviceRegistration::DeviceRegistration(FirebaseHelper& firebase)
    : firebase(firebase) {}

void DeviceRegistration::begin() {
  loadLocalRegistration();
}

String DeviceRegistration::createDeviceId() {
  String mac = WiFi.macAddress();
  mac.replace(":", "");
  return "venticool" + mac;
}

bool DeviceRegistration::isRegisteredLocally() const {
  return registeredLocally;
}

String DeviceRegistration::getDeviceId() const {
  return storedDeviceId;
}

bool DeviceRegistration::loadLocalRegistration() {
  prefs.begin("venticool", false);
  storedDeviceId = prefs.getString("deviceId", "");
  registeredLocally = storedDeviceId.length() > 0;
  prefs.end();
  return registeredLocally;
}

void DeviceRegistration::saveLocalRegistration(const String& deviceId) {
  prefs.begin("venticool", false);
  prefs.putString("deviceId", deviceId);
  prefs.end();
  storedDeviceId = deviceId;
  registeredLocally = true;
}

void DeviceRegistration::clearLocalRegistration() {
  prefs.begin("venticool", false);
  prefs.clear();
  prefs.end();
  storedDeviceId = "";
  registeredLocally = false;
}

String DeviceRegistration::getDevicePath(const String& deviceId) const {
  return "/Devices/" + deviceId;
}

bool DeviceRegistration::registerIfNeeded(const String& deviceId, const String& deviceName) {
  if (registeredLocally && storedDeviceId == deviceId) {
    return true;
  }

  String devicePath = getDevicePath(deviceId);

  if (firebase.pathExists(devicePath.c_str())) {
    saveLocalRegistration(deviceId);
    firebase.sendStatus((devicePath + "/online").c_str(), "online");
    firebase.sendStatus((devicePath + "/status").c_str(), "online");
    firebase.sendStatus((devicePath + "/lastSeen").c_str(), String(millis()).c_str());
    return true;
  }

  bool result = firebase.registerDevice(
      devicePath.c_str(),
      deviceId.c_str(),
      deviceName.c_str(),
      "unassigned",
      "online",
      "no");

  if (result) {
    saveLocalRegistration(deviceId);
  }
  return result;
}

bool DeviceRegistration::syncRemoteRegistration() {
  if (!registeredLocally) {
    return false;
  }

  if (millis() - lastSyncMs < SYNC_INTERVAL_MS) {
    return true;
  }

  lastSyncMs = millis();
  String devicePath = getDevicePath(storedDeviceId);

  if (firebase.pathExists(devicePath.c_str())) {
    firebase.sendStatus((devicePath + "/online").c_str(), "online");
    firebase.sendStatus((devicePath + "/lastSeen").c_str(), String(millis()).c_str());
    return true;
  }

  clearLocalRegistration();
  return false;
}
