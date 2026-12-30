# Water Monitoring System (Arduino Uno)

An automated **Water Monitoring System** built with an **Arduino Uno** microcontroller and water quality/level sensors to monitor water parameters in real time, display live readings locally, and trigger alerts when safe thresholds are exceeded.

---

## 1. Problem Statement
Manual water testing is slow, inconsistent, and often misses sudden changes in water quality or tank levels. This project automates continuous monitoring of key water parameters so users can detect contamination, abnormal pH/turbidity, or low/high water levels early.

## 2. Objectives
- Measure real-time water level and quality parameters using low-cost sensors.
- Display live readings locally on a 16x2 I2C LCD and the Serial Monitor.
- Trigger immediate visual and audible alerts when readings cross safe thresholds.
- Provide a simple, 5V-compatible hardware-software architecture ideal for academic demos and lab setups.

---

## 3. System Architecture & Block Diagram
[ Water Sensors (5V) ] ──► [ Arduino Uno (ATmega328P) ] ──► [ 16x2 I2C LCD Display ]
• HC-SR04 (Level)          • Sensor data acquisition         • Buzzer / LED Alert
• Turbidity                • Threshold checking              • USB Serial Monitor
• pH / TDS (Optional)      • Data averaging & control

# 4. Hardware Components

| Component | Purpose | Typical Interface |
| --- | --- | --- |
| Arduino Uno (Rev3) | Main 5V microcontroller & logic | — |
| HC-SR04 Ultrasonic Sensor | Water level / tank distance measurement | Digital (`Trig` / `Echo`) |
| Turbidity Sensor | Measures water clarity / suspended particles | Analog (`ADC`) |
| pH Sensor Module *(optional)* | Measures acidity/alkalinity (0–14 pH) | Analog (`ADC`) |
| TDS Sensor *(optional)* | Measures Total Dissolved Solids (ppm) | Analog (`ADC`) |
| 16x2 I2C LCD Display | Displays live sensor values | I2C (`SDA` / `SCL`) |
| Buzzer & LED | Local alert when thresholds are exceeded | Digital Output |
| Breadboard, Jumper Wires & 5V/9V Supply | Prototyping and power | — |

---

## 5. Working Process (Step-by-Step)

1. **Initialization:** Power on the Arduino Uno, configure digital pin modes for the ultrasonic sensor, LED, and buzzer, and initialize the I2C LCD.
2. **Data Acquisition:**
   - The **HC-SR04 ultrasonic sensor** sends a 10 µs trigger pulse and measures the echo return duration to calculate water level.
   - The **turbidity sensor** outputs a 0–5V analog voltage inversely proportional to water cloudiness.
   - Optional **pH / TDS sensors** provide analog readings for chemical water quality checks.
3. **Signal Conversion & Calibration:** Raw 10-bit ADC readings (`0–1023`) are averaged across multiple samples to reduce noise and converted into engineering units (cm / %, relative clarity or NTU, pH, ppm).
4. **Threshold Evaluation:** The sketch compares current readings against configured safe limits (e.g., low/high tank level, high turbidity).
5. **Display & Alerting:**
   - Live readings are printed to the Serial Monitor and updated on the 16x2 I2C LCD.
   - If any parameter exceeds its safe threshold, the buzzer and warning LED activate.
6. **Continuous Loop:** The system repeats the measurement cycle at a fixed interval (e.g., every 2 seconds).

---

## 6. Software & Setup

### Tools Required
- **Arduino IDE** (using the built-in **Arduino AVR Boards** package)
- Libraries (install via **Sketch → Include Library → Manage Libraries**):
  - `LiquidCrystal_I2C` (if using a 16x2 I2C LCD)
  - `Wire.h` (built-in for I2C communication)

### How to Run
1. Wire the sensors, I2C LCD, LED, and buzzer according to the pin table below.
2. Open the sketch (`firmware/water_monitoring.ino`) in Arduino IDE.
3. Update pin numbers and calibration thresholds to match your tank height and sensors.
4. Select **Tools → Board → Arduino Uno** and choose the correct **COM Port**.
5. Click **Upload**, then open **Serial Monitor** at `9600` baud to verify live readings.

---

## 7. Pin Configuration (Arduino Uno)

| Module | Arduino Uno Pin | Notes |
| --- | --- | --- |
| HC-SR04 `TRIG` | `D9` | Digital Output |
| HC-SR04 `ECHO` | `D10` | Digital Input (direct 5V compatible) |
| Turbidity `OUT` | `A0` | Analog Input (`0–1023`, 0–5V) |
| pH Sensor `Po` *(optional)* | `A1` | Analog Input |
| TDS Sensor `OUT` *(optional)* | `A2` | Analog Input |
| Buzzer `+` | `D6` | Digital Output |
| Alert LED `+` | `D7` | Digital Output (use 220 Ω resistor) |
| 16x2 I2C LCD `SDA` | `A4` | Dedicated hardware I2C data pin |
| 16x2 I2C LCD `SCL` | `A5` | Dedicated hardware I2C clock pin |
| Common Power / Ground | `5V` / `GND` | Shared across sensors & LCD |

> **Why no voltage dividers?** Unlike the 3.3V ESP32, the Arduino Uno operates natively at **5V logic**, so 5V sensors like the HC-SR04 and standard turbidity modules can connect directly to the Uno pins.

---

## 8. Thresholds & Calibration

| Parameter | Safe Range (Example) | Alert Condition |
| --- | --- | --- |
| Water Level | 20% – 90% | `< 20%` (Low) or `> 90%` (Overflow) |
| Turbidity | Clear water baseline | Above calibrated cloudy threshold |
| pH *(if used)* | 6.5 – 8.5 | `< 6.5` or `> 8.5` |

---

## 9. Applications
- Overhead tank and sump water-level automation
- Drinking water quality checks in homes, hostels, and campuses
- Aquarium and hydroponics monitoring
- Small-scale agricultural irrigation tanks

## 10. Future Enhancements
- Add **automatic pump control** via a 5V relay module based on tank level.
- Pair with an **ESP8266 (ESP-01)** or upgrade to an **ESP32** for Wi-Fi cloud logging (ThingSpeak / Blynk).
- Integrate a **DS18B20** waterproof temperature sensor for temperature-compensated pH/TDS readings.

---

## 11. Suggested Repository Structure
water-monitoring-system/
├── README.md
├── firmware/
│   └── water_monitoring.ino
├── docs/
│   └── circuit_diagram.png
└── results/
└── serial_output_or_demo.png


## License
Distributed under the license specified in the license specified in the repository (`AGPL-3.0`).
