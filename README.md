# Venticool: ESP32 Firmware

Firmware for **Venticool**, an automated thermal-control unit built on the **ESP32**. The device connects to Wi-Fi, registers itself in **Firebase Realtime Database** under a unique hardware ID, keeps its online status updated, and monitors a bus of **DS18B20** temperature sensors.

It's the device side of the Venticool system. The companion browser dashboard lives in [venticool-web-dashboard](https://github.com/imran-maher/venticool-web-dashboard).

> **Status:** in active development. Device registration and multi-sensor temperature reading work. Fan control and cloud telemetry are next.

## Features

- **Self-registration.** Each unit builds a stable ID from its MAC address (`venticool<MAC>`) and registers under `/Devices/<id>` in Firebase on first boot.
- **Persistent identity.** The registration is cached in ESP32 NVS (`Preferences`), so the device recognizes itself after reboots and re-registers if its cloud record is removed.
- **Presence tracking.** It writes online/status and last-seen values to Firebase.
- **Multi-sensor temperature bus.** It auto-discovers every DS18B20 on a single 1-Wire pin, re-scans every 60 s, reads every 30 s, and reports disconnected sensors.
- **Modular code.** Wi-Fi, Firebase, device registration and sensors are separate classes.
- **Secrets kept out of git.** Credentials live in a git-ignored `Secrets.h`.

## Hardware

| Part | Pin |
|---|---|
| ESP32 DevKit | |
| DS18B20 sensors (1-Wire bus, 4.7 kΩ pull-up) | GPIO4 |
| Status LED | GPIO2 |

## Project structure

```
src/
├── main.cpp                     # Boot sequence and main loop
├── PIN_config.h                 # GPIO assignments
├── Secrets.h.example            # Template for Wi-Fi and Firebase credentials
├── wifi/WiFiHelper.*            # Wi-Fi connection
├── firebase/FirebaseHelper.*    # Firebase auth, reads and writes
├── device/DeviceRegistration.*  # Device ID, NVS cache, cloud registration
└── sensors/TemperatureSensor.*  # DS18B20 discovery and readings
```

## Getting started

1. Install [PlatformIO](https://platformio.org/).
2. Create a Firebase project with Realtime Database and an email/password user for the device.
3. Copy the credentials template and fill it in:
   ```bash
   cp src/Secrets.h.example src/Secrets.h
   ```
4. Build, flash and watch the logs:
   ```bash
   pio run -t upload
   pio device monitor   # 115200 baud
   ```

## Tech

C++ · Arduino framework · ESP32 · PlatformIO · Firebase Realtime Database (Firebase-ESP-Client) · OneWire / DallasTemperature · NVS Preferences

## Author

**Muhammad Imran**: [imranmaher.com](https://imranmaher.com) · [GitHub](https://github.com/imran-maher)
