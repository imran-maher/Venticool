#pragma once

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <vector>
#include "firebase/FirebaseHelper.h"

struct SensorData {
  DeviceAddress address;
  String sensorId;
  String name;
  float temperature;
  unsigned long lastReadMs;
};

class TemperatureSensor {
public:
  TemperatureSensor(int pin, FirebaseHelper& firebase);
  void begin();
  void discoverSensors();
  void updateReadings();
  int getSensorCount() const;
  const SensorData* getSensor(int index) const;
  void setSensorName(int index, const String& name);
  void uploadToFirebase(const String& deviceId);

private:
  String addressToString(DeviceAddress addr) const;
  void uploadSensorData(const String& deviceId, const SensorData& sensor);

  int oneWirePin;
  OneWire oneWire;
  DallasTemperature sensors;
  FirebaseHelper& firebase;
  std::vector<SensorData> sensorList;
  unsigned long lastDiscoveryMs = 0;
  static constexpr unsigned long DISCOVERY_INTERVAL_MS = 60000;
  static constexpr unsigned long READ_INTERVAL_MS = 30000;
};
