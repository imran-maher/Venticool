#include "TemperatureSensor.h"

TemperatureSensor::TemperatureSensor(int pin)
    : oneWirePin(pin), oneWire(pin), sensors(&oneWire) {}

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
  
  // Check if enough time has passed since last reading (independent per instance)
  if (now - lastReadMs < READ_INTERVAL_MS) {
    return;
  }
  lastReadMs = now;

  sensors.requestTemperatures();
  
  for (size_t i = 0; i < sensorList.size(); i++) {
    float temp = sensors.getTempC(sensorList[i].address);
    if (temp != DEVICE_DISCONNECTED_C) {
      sensorList[i].temperature = temp;
      sensorList[i].lastReadMs = now;
      Serial.printf("[Pin %d] Sensor %s: %.2f°C\n", oneWirePin, sensorList[i].sensorId.c_str(), temp);
    } else {
      Serial.printf("[Pin %d] Sensor %s: DISCONNECTED\n", oneWirePin, sensorList[i].sensorId.c_str());
    }
  }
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
