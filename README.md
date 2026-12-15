
# ESP32-S3 DHT22 — Cloud & IoT Final Project

## 1. Student & Project Information

- **Student Name:** UTTOM ROY
- **Student ID:** 2026512878
- **Project:** ESP32-S3 Temperature & Humidity Monitoring System
- **Device ID:** `esp32s3-dht22`
- **Azure IoT Hub:** `uttom-iot-hub`
- **Microcontroller:** ESP32-S3
- **Sensor:** DHT22 Temperature and Humidity Sensor
- **Simulation Platform:** Wokwi
- **Cloud Platform:** Microsoft Azure
- **Dashboard:** HTML, CSS, JavaScript

### Project Links

- **Wokwi Simulation:** [View Live Circuit on Wokwi](https://wokwi.com/projects/483284611338493953)
- **Project Demo / Evidence:** [Google Drive Project Folder](https://drive.google.com/file/d/1o9_ZgitAUoeKv3zifJEWnnDZb4mJrIeq/view?usp=sharing)

---

## 2. Project Overview

This project implements an IoT-based temperature and humidity monitoring system using an ESP32-S3 microcontroller and a DHT22 sensor.

The ESP32-S3 collects real-time temperature and humidity readings and transmits the sensor data to Microsoft Azure IoT Hub through a Wi-Fi connection.

The cloud platform receives and processes the telemetry data, allowing users to monitor environmental conditions through a web-based dashboard.

The main objective is to demonstrate IoT device communication, cloud integration, real-time data monitoring, and web dashboard development.

---

## 3. System Architecture & Data Flow

The system follows this data flow:

1. **IoT Device (ESP32-S3):**
   - Reads temperature and humidity using the DHT22 sensor.
   - Connects to Wi-Fi.
   - Collects sensor readings periodically.
   - Sends JSON telemetry to Azure IoT Hub.

2. **Cloud Ingestion (Azure IoT Hub):**
   - Receives telemetry from the ESP32-S3.
   - Identifies the connected device using its Device ID.
   - Provides cloud-based IoT communication.

3. **Telemetry Monitoring:**
   - Receives temperature and humidity values.
   - Monitors incoming IoT messages.
   - Makes sensor data available for further processing and visualization.

4. **Web Dashboard:**
   - Displays temperature readings in °C.
   - Displays humidity readings in %.
   - Provides real-time environmental monitoring.
   - Presents sensor information through a web interface.

---

## 4. Hardware & Software Requirements

### Hardware

| Component | Description |
|---|---|
| ESP32-S3 | Main microcontroller |
| DHT22 | Temperature and humidity sensor |
| Wi-Fi | Wireless communication |

### Software & Platforms

| Technology | Purpose |
|---|---|
| Arduino IDE | ESP32 programming |
| Wokwi | IoT simulation |
| Microsoft Azure | Cloud platform |
| Azure IoT Hub | Telemetry ingestion |
| HTML | Dashboard structure |
| CSS | Dashboard design |
| JavaScript | Dashboard functionality |
| VS Code | Development environment |
| Git & GitHub | Source code management |

---

## 5. Data Transmission

The ESP32-S3 collects environmental data and sends it to Azure IoT Hub.

Example JSON telemetry:

```json
{
  "deviceId": "esp32s3-dht22",
  "temperature": 25.6,
  "humidity": 60.5
}
```

The data contains:
- Device ID
- Temperature in Celsius
- Relative humidity in percentage

---

## 6. Azure IoT Hub Configuration

**Azure IoT Hub Name:**

`uttom-iot-hub`

**Device ID:**

`esp32s3-dht22`

### Monitor Incoming Telemetry

Run the following command in the Azure CLI terminal:

```bash
az iot hub monitor-events \
  --hub-name uttom-iot-hub \
  --device-id esp32s3-dht22
```

This command monitors incoming telemetry messages from the ESP32-S3 device.

---

## 7. Web-Based IoT Dashboard

The dashboard is developed using HTML, CSS, and JavaScript.

### Dashboard Features

- Temperature monitoring.
- Humidity monitoring.
- Live sensor data visualization.
- Dark-themed user interface.
- Cloud-connected IoT data monitoring.
- Responsive dashboard design.

### Run Dashboard Using VS Code

1. Open the project folder in Visual Studio Code.
2. Open the `dashboard` folder.
3. Open `index.html`.
4. Install the Live Server extension if necessary.
5. Right-click `index.html`.
6. Select **Open with Live Server**.

Note: The dashboard requires a configured data source/API to retrieve live Azure telemetry. Opening the HTML file alone does not automatically connect it to Azure IoT Hub.

---

## 8. Project Repository Structure

```text
cloud-final-2026512878/
│
├── firmware/
│   ├── sketch.ino
│   ├── diagram.json
│   └── libraries.txt
│
├── dashboard/
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── docs/
│   └── evidence/
│
├── .gitignore
└── README.md
```

---

## 9. Project Demonstration & Evidence

Project simulation, demonstration videos, and supporting evidence are available here:

**[Open Google Drive Project Folder](https://drive.google.com/drive/u/0/folders/1jZJFvgFZvGG-TSRkJJzTCaFDwiton6Cm)**

**[Open Wokwi ESP32-S3 Simulation](https://wokwi.com/projects/483028431669424129)**

---

## 10. Learning Outcomes

Through this project, the following concepts are demonstrated:

1. ESP32-S3 microcontroller programming.
2. DHT22 sensor integration.
3. Wi-Fi-based IoT communication.
4. Microsoft Azure IoT Hub configuration.
5. Cloud telemetry monitoring.
6. Web dashboard development.
7. Git and GitHub project management.
8. Practical implementation of cloud-based IoT architecture.

---

## 11. Conclusion

This project demonstrates an IoT-based environmental monitoring solution using ESP32-S3, DHT22, and Microsoft Azure IoT Hub.

The system collects temperature and humidity readings, transmits the data to the cloud, and provides a web-based interface for monitoring environmental conditions.

It provides practical experience in embedded systems, IoT communication, cloud computing, and web development.

---

**Developed by UTTOM ROY**

**Student ID:** 2026512878

**Project:** Cloud & IoT Final Project
