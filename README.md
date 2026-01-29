# 🌱 XIAO ESP32C3 Soil & Environment Monitor

A compact, web-enabled smart garden monitor powered by the **Seeed Studio XIAO ESP32-C3**. This device monitors soil moisture, air temperature, and humidity, displaying real-time data on a local **OLED screen** and a **Web Dashboard** with live charting.

![Status](https://img.shields.io/badge/Status-Active-success)
![Platform](https://img.shields.io/badge/Platform-ESP32--C3-blue)
![License](https://img.shields.io/badge/License-MIT-green)

## ✨ Key Features
*   **Real-time Monitoring:** Tracks Soil Moisture (%), Temperature (°C), and Humidity (%).
*   **Web Dashboard:**
    *   **Dark Mode** UI.
    *   **Live Charts** (using Chart.js) for historical trends during the session.
    *   **Mobile Responsive** design.
*   **OLED Display:** Shows IP address and current sensor readings locally.
*   **Easy Calibration:** Web interface to calibrate the soil sensor (Air vs. Water) without recompiling code.
*   **WiFi Manager:** Creates a Hotspot (`SoilMonitor_Setup`) for easy first-time WiFi configuration. No hardcoded credentials!
*   **Persistent Settings:** Saves calibration and WiFi credentials to flash memory.

---

## 🛠️ Hardware Required
*   **Microcontroller:** Seeed Studio XIAO ESP32-C3
*   **Display:** 0.96" SSD1306 OLED (I2C)
*   **Sensors:**
    *   Capacitive Soil Moisture Sensor v1.2
    *   DHT11 Temperature & Humidity Sensor
*   **Power:** USB-C or 3.7V LiPo Battery
*   **Enclosure:** 3D Printed Case (STLs included in repo)

## 🔌 Wiring & Pinout
| Component | Pin | XIAO GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **Soil Sensor** | Analog Out | **A0 (GPIO 2)** | Analog Input |
| **DHT11** | Data | **D1 (GPIO 3)** | Digital I/O |
| **OLED** | SDA | **D4 (GPIO 6)** | I2C Data |
| **OLED** | SCL | **D5 (GPIO 7)** | I2C Clock |

*Note: Power the sensors and OLED from the 3.3V or 5V pin of the XIAO depending on your component specs.*

---

## 📦 Installation

### 1. Arduino IDE Setup
1.  Install the **ESP32** Board Definitions (v2.0+).
2.  Select Board: **Seeed XIAO ESP32C3**.
3.  **IMPORTANT:** Change Partition Scheme:
    *   Go to `Tools` > `Partition Scheme`.
    *   Select **"Huge APP (3MB No OTA/1MB SPIFFS)"**.
    *   *Reason: The standard partition is too small for WiFi + WebServer libraries.*

### 2. Install Libraries
Install these via the Arduino Library Manager:
*   `DHT sensor library` (by Adafruit)
*   `Adafruit SSD1306` & `Adafruit GFX`
*   `ArduinoJson` (by Benoit Blanchon)
*   `WiFiManager` (by tzapu)

### 3. Upload
1.  Open `XIAO_ESP32C3_Soil_Monitor.ino`.
2.  Connect your XIAO ESP32C3.
3.  Click **Upload**.

---

## 🚀 Usage Guide

### First-Time Setup
1.  Power on the device. The OLED will show **"Connecting WiFi..."**.
2.  If it can't connect, it launches an Access Point named **`SoilMonitor_Setup`**.
3.  Connect to this WiFi network with your phone/laptop.
4.  A portal should open automatically (or visit `192.168.4.1`).
5.  Select your home WiFi and enter the password.
6.  The device will save credentials, reboot, and connect.

### Web Dashboard
1.  Read the **IP Address** shown on the OLED screen.
2.  Enter that IP into your browser (e.g., `http://192.168.1.105`).
3.  View live data and graphs!

### ⚙️ Sensor Calibration
Every soil sensor is different. To get accurate 0-100% readings:
1.  Go to the dashboard and scroll to **Calibration Settings**.
2.  **Dry Calibration:**
    *   Wipe the sensor dry and hold it in the air.
    *   Look at the "Current Raw Value".
    *   Enter this number into the **"Dry (Air)"** box.
3.  **Wet Calibration:**
    *   Submerge the sensor tip in a cup of water (don't submerge the electronics!).
    *   Enter the "Current Raw Value" into the **"Wet (Water)"** box.
4.  Click **"Save Calibration"**. The device will now map these values to 0-100%.

---

## 📂 Project Structure
```
XIAO_ESP32C3_Soil_Monitor/
├── XIAO_ESP32C3_Soil_Monitor.ino  # Main Firmware
├── index_html.h                   # Webpage HTML/CSS/JS
├── README.md                      # Documentation
├── Soil Mosture Sesnor Box.stl    # 3D Printable Case
└── Soil Mosture Sesnor Box Lid.stl # 3D Printable Lid
```

## 📄 License
This project is licensed under the MIT License - see the LICENSE file for details.
