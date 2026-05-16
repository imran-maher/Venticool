#include "TemperatureSensor.h"

TemperatureSensor::TemperatureSensor(int pin, FirebaseHelper& firebase)
    : oneWirePin(pin), oneWire(pin), sensors(&oneWire), firebase(firebase) {}

void TemperatureSensor::begin() {
  sensors.begin();
  discoverSensors();
}

void TemperatureSensor::discoverSensors() {
  unsigned long now = millis();
  if (now - lastDiscoveryMs < DISCOVERY_INTERVAL_MS && !sensorList.empty()) {
    return;
  }
  lastDiscoveryMs = now;

  int deviceCount = sensors.getDeviceCount();
  Serial.printf("Discovering DS18B20 sensors... found %d\n", deviceCount);

  sensorList.clear();
  for (int i = 0; i < deviceCount; i++) {
    DeviceAddress addr;
    if (sensors.getAddress(addr, i)) {
      SensorData data;
      data.address[0] = addr[0];
      for (int j = 0; j < 8; j++) {
        data.address[j] = addr[j];
      }
      data.sensorId = addressToString(addr);
      data.name = "Sensor_" + String(i);
      data.temperature = 0.0f;
      data.lastReadMs = 0;
      sensorList.push_back(data);
      Serial.printf("Sensor %d: %s\n", i, data.sensorId.c_str());
    }
  }
}

String TemperatureSensor::addressToString(DeviceAddress addr) const {
  String result = "";
  for (int i = 0; i < 8; i++) {
    if (addr[i] < 0x10) result += "0";
    result += String(addr[i], HEX);
  }
  return result;
}

void TemperatureSensor::updateReadings() {
  unsigned long now = millis();
  
  static unsigned long lastRead = 0;
  if (now - lastRead < READ_INTERVAL_MS) {
    return;
  }
  lastRead = now;

  sensors.requestTemperatures();
  
  for (size_t i = 0; i < sensorList.size(); i++) {
    float temp = sensors.getTempC(sensorList[i].address);
    if (temp != DEVICE_DISCONNECTED_C) {
      sensorList[i].temperature = temp;
      sensorList[i].lastReadMs = now;
      Serial.printf("Sensor %s: %.2f°C\n", sensorList[i].sensorId.c_str(), temp);
    } else {
      Serial.printf("Sensor %s: DISCONNECTED\n", sensorList[i].sensorId.c_str());
    }
  }
}

int TemperatureSensor::getSensorCount() const {
  return sensorList.size();
}

const SensorData* TemperatureSensor::getSensor(int index) const {
  if (index >= 0 && index < (int)sensorList.size()) {
    return &sensorList[index];
  }
  return nullptr;
}

void TemperatureSensor::setSensorName(int index, const String& name) {
  if (index >= 0 && index < (int)sensorList.size()) {
    sensorList[index].name = name;
  }
}

void TemperatureSensor::uploadToFirebase(const String& deviceId) {
  if (!firebase.isConnected()) {
    return;
  }

  for (const auto& sensor : sensorList) {
    uploadSensorData(deviceId, sensor);
  }
}

void TemperatureSensor::uploadSensorData(const String& deviceId, const SensorData& sensor) {
  String basePath = "/Devices/" + deviceId + "/sensors/" + sensor.sensorId;

  firebase.sendStatus((basePath + "/name").c_str(), sensor.name.c_str());
  firebase.sendStatus((basePath + "/temperature").c_str(), String(sensor.temperature, 2).c_str());
  firebase.sendStatus((basePath + "/lastRead").c_str(), String(sensor.lastReadMs).c_str());
  firebase.sendStatus((basePath + "/sensorId").c_str(), sensor.sensorId.c_str());
}
