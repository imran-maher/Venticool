#pragma once

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <vector>

struct SensorData {
  DeviceAddress address;
  String sensorId;
  String name;
  float temperature;
  unsigned long lastReadMs;
};

class TemperatureSensor {
public:
  // Create a TemperatureSensor instance with its own OneWire data pin
  // Each instance manages sensors connected to its dedicated pin
  // Returns temperature readings in Celsius
  TemperatureSensor(int pin);
  void begin();
  void discoverSensors();
  void updateReadings();
  const SensorData* getSensor(int index) const;
  void setSensorName(int index, const String& name);
  int getPin() const { return oneWirePin; }

private:
  String addressToString(DeviceAddress addr) const;

  int oneWirePin;
  OneWire oneWire;
  DallasTemperature sensors;
  std::vector<SensorData> sensorList;
  unsigned long lastDiscoveryMs = 0;
  unsigned long lastReadMs = 0;  // Instance variable - each sensor has independent timing
  static constexpr unsigned long DISCOVERY_INTERVAL_MS = 60000;
  static constexpr unsigned long READ_INTERVAL_MS = 30000;
};
