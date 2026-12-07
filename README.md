# 🌡️ ESP32 Smart Room Monitor with Live Mobile Dashboard

A real-time temperature and humidity monitoring system using ESP32, DHT11/DHT22 sensor, and an I2C OLED display with a live mobile-friendly web dashboard.

Build your own IoT-based Smart Room Monitor that displays environmental readings on an OLED screen and lets you monitor live temperature and humidity data from your smartphone over Wi-Fi.

**Created by TechCurious**

---

## 📺 Project Video & Guide

- **Project Tutorial:** Coming Soon
- **Project video:**[https://www.instagram.com/reel/Deae-YdOvWy/?utm_source=ig_web_copy_link&evlk=MzRlODBiNWFlZA==&avpt=MzRlODBiNWFlZA==]
- **Website:** [TechCurious](https://www.techcurious.in/)
- **Project Page:** [ESP32 Smart Room Monitor](https://www.techcurious.in/)

---

## 📌 Project Overview
## 📸 Project Setup

Here is the complete hardware setup of the ESP32 Smart Room Monitor.

![Smart Room Monitor Setup](Smart%20Room%20Monitor%20Setup.png)

The ESP32 Smart Room Monitor is an IoT-based electronics project designed to measure room temperature and relative humidity in real time.

The DHT11 or DHT22 sensor collects environmental data and sends it to the ESP32. The ESP32 processes the readings and displays them on a 128×64 OLED display.

It also hosts a web dashboard that can be accessed from a smartphone or computer using a web browser. The dashboard displays live readings, temperature and humidity graphs, minimum and maximum temperature, average temperature, and total sensor readings.

The system supports normal Wi-Fi connectivity and creates its own Wi-Fi access point as a fallback when the configured router is unavailable.

---

## ✨ Features

- Real-time temperature monitoring
- Relative humidity measurement
- Live readings on a 128×64 OLED display
- Mobile-friendly web dashboard
- Live temperature and humidity graphs
- Minimum temperature tracking
- Maximum temperature tracking
- Average temperature calculation
- Total sensor readings counter
- Automatic dashboard updates every 2 seconds
- Wi-Fi connectivity
- Fallback Wi-Fi Access Point mode
- Compact and low-cost IoT project

---

## 🧰 Hardware Components

| Component                         |    Quantity | Purpose                              |
| --------------------------------- | ----------: | ------------------------------------ |
| ESP32 Development Board           |           1 | Main controller                      |
| DHT11 or DHT22 Sensor             |           1 | Temperature and humidity measurement |
| SSD1306 I2C OLED Display (128×64) |           1 | Display sensor readings              |
| Breadboard                        |           1 | Circuit assembly                     |
| Jumper Wires                      | As required | Connections                          |
| USB Cable                         |           1 | Programming and power                |
| Smartphone or Computer            |           1 | Access the web dashboard             |

---
## 🔌 Wiring Diagram

The following diagram shows the connections between the ESP32, DHT11/DHT22 sensor, and SSD1306 OLED display.
![ESP32 Smart Room Monitor Wiring Diagram](Wiring%20Diagram.png)

## 🏭 PCB Design & Manufacturing

For projects that require custom PCBs, [JLCPCB's PCB Layout Service](https://jlcpcb.com/?from=tclo) can save you the hassle of handling component placement and routing yourself. Their team can help turn your schematic into manufacturing-ready PCB files, reducing the risk of design mistakes and rework.

Once completed, you can order PCB fabrication or assembly directly through JLCPCB. New users can get up to $123 in coupons after registration, plus an [additional discount coupon](https://jlcpcb.com/coupon-center?from=tclo_coupon) for the PCB Layout Service.


## 🔌 Circuit Connections
### 1. DHT11 / DHT22 Sensor

| Sensor Pin | ESP32 Pin                                   |
| ---------- | ------------------------------------------- |
| VCC        | Suitable power supply for the sensor module |
| GND        | GND                                         |
| DATA       | GPIO 4                                      |

**Note:** The supplied firmware is configured for DHT11 by default. Change the sensor type in the code if you are using DHT22.

### 2. OLED Display (I2C)

| OLED Pin | ESP32 Pin |
| -------- | --------- |
| VCC      | 3.3V      |
| GND      | GND       |
| SDA      | GPIO 21   |
| SCL      | GPIO 22   |

**OLED Configuration:**

- Controller: SSD1306
- Interface: I2C
- Resolution: 128×64 pixels
- I2C Address: 0x3C

---

## ⚙️ Software Requirements

- Arduino IDE
- ESP32 Board Support Package
- Wi-Fi and WebServer libraries (included with the ESP32 Arduino core)
- Required sensor and OLED libraries

### Install Required Libraries

Open Arduino IDE and navigate to:

**Sketch → Include Library → Manage Libraries**

Install the following libraries:

1. Adafruit GFX Library
2. Adafruit SSD1306
3. DHT sensor library by Adafruit
4. Adafruit Unified Sensor

The `WiFi`, `WebServer`, and `Wire` libraries are included with the ESP32 Arduino core.

---

## 💻 Uploading the Code

1. Connect the ESP32 to your computer using a USB cable.
2. Open `Code/main.ino` in Arduino IDE (or open your uploaded sketch).
3. Install all the required libraries.
4. Enter your Wi-Fi credentials in the code:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
```

5. Select the correct ESP32 board under **Tools → Board**.
6. Select the correct COM port under **Tools → Port**.
7. Verify the sensor and OLED wiring.
8. Upload the sketch to the ESP32.

**Important:** Do not publish your personal Wi-Fi password in a public GitHub repository. Keep your actual credentials private.

### Sensor Configuration

The supplied sketch uses:

```cpp
#define DHT_PIN 4
#define DHTTYPE DHT11
```

If you are using a DHT22 sensor, change it to:

```cpp
#define DHTTYPE DHT22
```

---
## 📱 Mobile Dashboard Preview

The dashboard displays live temperature, humidity, graphs, and temperature statistics.

![Mobile Dashboard](Mobile%20Dashboard.png)
## 📱 Accessing the Live Mobile Dashboard

After uploading the firmware:

1. Open the Arduino IDE Serial Monitor.
2. Set the baud rate to **115200**.
3. Wait for the ESP32 to connect to Wi-Fi.
4. Copy the IP address displayed in the Serial Monitor.
5. Connect your smartphone to the same Wi-Fi network.
6. Open a web browser on your phone.
7. Enter the ESP32 IP address in the browser.

The Smart Room Monitor dashboard will open and display live temperature and humidity readings.

### Fallback Access Point Mode

If the configured Wi-Fi router is unavailable, the ESP32 creates its own Wi-Fi network.

- **Wi-Fi Name:** `TechCurious-Monitor`
- **Password:** `TCmonitor123`
- **Dashboard Address:** `http://192.168.4.1`

Connect your phone to this network and open the dashboard address in your browser.

---

## 📊 Dashboard Overview

The mobile-friendly web dashboard includes:

- **Temperature:** Current room temperature in °C.
- **Humidity:** Current relative humidity in %.
- **Temperature Graph:** Visual history of recent temperature readings.
- **Humidity Graph:** Visual history of recent humidity readings.
- **Minimum Temperature:** Lowest temperature recorded since startup.
- **Maximum Temperature:** Highest temperature recorded since startup.
- **Average Temperature:** Average of valid temperature readings since startup.
- **Total Readings:** Number of valid sensor readings.

The dashboard requests updated sensor data every 2 seconds and displays recent graph history in the browser.

---

## 🧠 Working Principle

### 1. Sensor Data Collection

The DHT11 or DHT22 sensor measures room temperature and relative humidity. The ESP32 reads the sensor data at regular intervals.

### 2. Data Processing

The ESP32 processes valid readings and calculates minimum, maximum, and average temperature values.

### 3. OLED Display

The SSD1306 OLED display shows the current temperature and humidity readings along with TechCurious branding.

### 4. Wi-Fi Communication

The ESP32 connects to the configured Wi-Fi network and starts an HTTP web server.

### 5. Live Web Dashboard

A smartphone or computer can access the dashboard through the ESP32's IP address. The dashboard fetches updated readings from the ESP32's `/data` endpoint.

### 6. Graph Visualization

JavaScript updates the temperature and humidity graphs using recent readings stored in the browser.

---

## 🧪 Testing Checklist

After uploading the firmware, verify:

- [ ] ESP32 powers on successfully.
- [ ] OLED displays the TechCurious startup screen.
- [ ] DHT sensor provides valid readings.
- [ ] Temperature appears on the OLED.
- [ ] Humidity appears on the OLED.
- [ ] ESP32 connects to the configured Wi-Fi network.
- [ ] Serial Monitor displays the IP address.
- [ ] Mobile dashboard opens successfully.
- [ ] Temperature and humidity update on the dashboard.
- [ ] Graphs display recent readings.
- [ ] Minimum, maximum, and average temperature statistics update.
- [ ] Fallback Access Point works when router connection fails.

---

## 🛠️ Troubleshooting

| Problem                               | Things to Check                                             |
| ------------------------------------- | ----------------------------------------------------------- |
| OLED is blank                         | Check SDA, SCL, VCC, GND, and I2C address 0x3C              |
| DHT sensor reading failed             | Check DATA connection, power, GND, and selected sensor type |
| Temperature or humidity shows no data | Verify the sensor wiring and DHT11/DHT22 configuration      |
| ESP32 does not connect to Wi-Fi       | Check SSID and password                                     |
| Dashboard does not open               | Check the ESP32 IP address and phone's network connection   |
| Dashboard shows reconnecting          | Check the sensor readings and Wi-Fi connection              |
| OLED displays incorrect information   | Verify the OLED model and wiring                            |

---

## ⚠️ Important Notes

- The firmware is configured for DHT11 by default.
- Change the sensor type to DHT22 when using a DHT22 sensor.
- The OLED uses the SSD1306 controller, not SH1106.
- The default OLED I2C address is 0x3C.
- The ESP32 and smartphone should use the same Wi-Fi network for normal router-based access.
- Temperature statistics are maintained in RAM and reset when the ESP32 restarts.
- Dashboard graph history is stored in the browser and is not permanent data logging.
- The fallback Access Point credentials are defined in the firmware. Change them before deploying the project.
- This is an educational monitoring prototype, not a certified medical or industrial measuring instrument.

---

## 📂 Repository Structure

```text
ESP32-Smart-Room-Monitor/
├── README.md
├── Code/
│   └── main.ino
└── Images/
    ├── Smart Room Monitor Setup.png
    ├── Wiring Diagram.png
    └── Mobile Dashboard.png
```

---

## 🚀 Final Result

Build your own ESP32 Smart Room Monitor and monitor temperature and humidity directly from your smartphone.

This project combines ESP32 programming, sensor interfacing, OLED graphics, Wi-Fi communication, and web dashboard development into one practical IoT project.

**Build • Code • Experiment • Innovate**

---

## 👨‍💻 About TechCurious

TechCurious shares electronics, robotics, IoT, Arduino, ESP32, DIY experiments, and technology projects.

- **Website:** [https://www.techcurious.in/](https://www.techcurious.in/)
- **GitHub:** [https://github.com/techcurioussofficial-ux](https://github.com/techcurioussofficial-ux)
- **instagram:** [https://www.instagram.com/techcurious.in?cnvx=b3l6a3QyaWp1OXBp]
Created with ❤️ by **TechCurious**.
