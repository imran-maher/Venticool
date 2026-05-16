#include "FirebaseHelper.h"
#include <addons/TokenHelper.h>

FirebaseHelper::FirebaseHelper(const FirebaseCredentials& creds)
    : credentials(creds) {
  config.api_key = credentials.apiKey;
  config.database_url = credentials.databaseURL;
  auth.user.email = credentials.userEmail;
  auth.user.password = credentials.userPassword;
  config.token_status_callback = tokenStatusCallback;
}

void FirebaseHelper::begin() {
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  connectedFlag = true;
}

bool FirebaseHelper::isConnected() const {
  return connectedFlag;
}

bool FirebaseHelper::sendStatus(const char* path, const char* value) {
  if (!connectedFlag) {
    return false;
  }
  return Firebase.RTDB.setString(&fbdo, path, value);
}

bool FirebaseHelper::pathExists(const char* path) {
  if (!connectedFlag) {
    return false;
  }

  if (!Firebase.RTDB.getJSON(&fbdo, path)) {
    return false;
  }

  return fbdo.jsonData().stringValue.length() > 0;
}

bool FirebaseHelper::registerDevice(const char* nodePath,
                                    const char* deviceId,
                                    const char* deviceName,
                                    const char* ownerStatus,
                                    const char* onlineStatus,
                                    const char* soldStatus) {
  if (!connectedFlag) {
    return false;
  }

  String deviceNode = nodePath;
  bool ok = true;
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/deviceId").c_str(), deviceId);
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/name").c_str(), deviceName);
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/owner").c_str(), ownerStatus);
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/status").c_str(), onlineStatus);
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/online").c_str(), onlineStatus);
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/sold").c_str(), soldStatus);
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/registeredBy").c_str(), "device");
  ok &= Firebase.RTDB.setString(&fbdo, (deviceNode + "/lastSeen").c_str(), String(millis()).c_str());
  return ok;
}
