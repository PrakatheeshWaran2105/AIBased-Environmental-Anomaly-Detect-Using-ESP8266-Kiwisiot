# AIBased-Environmental-Anomaly-Detect-Using-ESP8266-Kiwisiot
AI-Based Environmental Anomaly Detection is an IoT-based monitoring system designed to identify unusual changes in environmental conditions.
# AI-Based-Environmental-Anomaly-Detection-Using-ESP8266-and-KiwisIoT

IoT-based environmental anomaly detection using NodeMCU ESP8266, DHT11, MQ-135, LDR, and SW-420 sensors with LED and buzzer alerts and real-time cloud monitoring through KiwisIoT.

## About the Project

AI-Based Environmental Anomaly Detection is an IoT project developed to monitor environmental conditions and identify unusual changes in sensor readings. The system uses NodeMCU ESP8266 with DHT11, MQ-135, LDR, and SW-420 sensors to monitor temperature, humidity, air quality, light conditions, and vibration activity.

The sensor readings are processed by the ESP8266 and compared against predefined thresholds. When an abnormal condition is detected, the red LED and buzzer provide an alert, while the green LED indicates normal conditions.

Using Wi-Fi connectivity, environmental sensor data is transmitted to the KiwisIoT platform for real-time remote monitoring through an IoT dashboard.

## Components Required

- NodeMCU ESP8266
- DHT11 Temperature and Humidity Sensor
- MQ-135 Air Quality Sensor
- LDR Light Sensor Module
- SW-420 Vibration Sensor
- Red LED Module
- Green LED Module
- Buzzer Module
- Jumper Wires
- Breadboard
- USB Cable

## Circuit Connections

| Component | ESP8266 Pin |
|---|---|
| DHT11 Signal | D4 |
| MQ-135 Analog Output | A0 |
| LDR Digital Output | D6 |
| SW-420 Digital Output | D5 |
| Red LED Module | D1 |
| Green LED Module | D2 |
| Buzzer Module | D7 |
| Sensor VCC | 3V3 / VIN as specified |
| Common GND | GND |

**Important:** The MQ-135 analog output must be checked for compatibility with the NodeMCU A0 voltage limit. Use appropriate voltage scaling if necessary. Use LED modules with built-in current-limiting resistors for resistor-free connections.

## Working Process

1. DHT11 measures temperature and humidity.
2. MQ-135 detects changes in surrounding air quality.
3. LDR identifies bright and dark conditions.
4. SW-420 detects vibration activity.
5. NodeMCU collects the sensor readings.
6. The system checks the readings against configured thresholds.
7. Red LED and buzzer indicate abnormal conditions.
8. Green LED indicates normal conditions.
9. Sensor data is transmitted to KiwisIoT through Wi-Fi.

## KiwisIoT Dashboard Channels

| Channel | Parameter |
|---|---|
| Channel 0 | Temperature (°C) |
| Channel 1 | Humidity (%) |
| Channel 2 | Air Quality Raw Reading |
| Channel 3 | Light Status |
| Channel 4 | Vibration Status |
| Channel 5 | Anomaly Status |

## Features

- Real-time environmental monitoring.
- Temperature and humidity measurement.
- Air quality monitoring.
- Light condition detection.
- Vibration detection.
- Threshold-based anomaly detection.
- Red LED and buzzer alerts.
- Green LED normal indication.
- Wi-Fi-based IoT connectivity.
- Remote dashboard monitoring using KiwisIoT.

## Applications

- Smart buildings.
- Industrial monitoring.
- Indoor environmental monitoring.
- Smart campus systems.
- Laboratory monitoring.
- Environmental observation systems.

## Conclusion

This project provides an IoT-based solution for monitoring environmental conditions and detecting unusual sensor readings. With NodeMCU ESP8266 and KiwisIoT, users can remotely monitor environmental parameters and receive alerts when abnormal conditions occur. The system can be further enhanced by integrating a trained machine learning model for advanced anomaly detection.

## Project Link:
👉 [https://www.kiwisiot.com/](https://www.hackster.io/prakatheesh2105/aibased-environmental-anomaly-detect-using-esp8266-kiwisiot-1ab933)

## Learn More
xplore the KiwisIoT platform to connect your IoT devices, visualize sensor data, and build real-time monitoring dashboards.

KiwisIoT Platform: https://kiwisiot.in/

GitHub Repository: https://github.com/Kiwistron/KiwisIoT-Projects
