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
