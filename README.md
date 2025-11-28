# Overspeed Detection System using ESP32 and NEO-6M GPS

This project is an IoT-based overspeed monitoring system that measures vehicle speed using a NEO-6M GPS module connected to an ESP32. The current vehicle speed is continuously calculated from GPS coordinates, and if it exceeds the predefined speed limit, an alert is triggered using a buzzer and LED. The system can also be extended to send alerts to a mobile application or cloud dashboard.

---

## Objective
To detect vehicle overspeeding in real time and warn the driver immediately, helping reduce road accidents and improve road safety.

---

## Hardware Components
| Component | Purpose |
|----------|---------|
| ESP32 | Main controller |
| NEO-6M GPS Module | Measures real-time speed using satellite data |
| Buzzer | Audio alert during overspeed |
| LED | Visual alert indication |
| Jumper Wires | Connections |

---

## Working Principle
1. The NEO-6M GPS module receives satellite signals and determines the vehicle’s speed based on location change over time.
2. ESP32 reads speed from the GPS via UART communication.
3. If speed is below the threshold:
   - Buzzer and LED remain OFF
4. If speed exceeds the threshold limit:
   - Buzzer and LED turn ON
   - Optional: Alert message can be sent to a mobile app (Blynk) or server

---

## Features
- Real-time speed measurement using GPS (not wheel rotation)
- No mechanical sensors required
- Overspeed alert through buzzer and LED
- Accuracy independent of tyre size or road surface
- Possible IoT integration for remote monitoring

---

## Pin Connections
| Component | Pin on Component | ESP32 Pin |
|----------|------------------|----------|
| NEO-6M GPS | VCC | 3.3V |
| | GND | GND |
| | TX | GPIO 16 (RX2) |
| | RX | GPIO 17 (TX2) |
| Buzzer | + | GPIO 22 |
| | – | GND |
| LED | Anode (+) | GPIO 21 + register (200 Ω) |
| | Cathode (–) | GND |

> Note: UART2 (GPIO 16 and 17) is commonly used for GPS to avoid conflicts with USB serial.

---

## Code Overview
The file `overspeed_detector.ino` contains:
- GPS initialization and UART communication
- Speed extraction from GPS NMEA sentences
- Comparison with overspeed threshold
- Alert activation logic (buzzer + LED)
- Optional push notification support

---

## How to Run
1. Install Arduino IDE and ESP32 board package
2. Install required libraries:
   - TinyGPS++ or TinyGPS
3. Connect ESP32 and GPS according to wiring table
4. Upload the `.ino` file to ESP32
5. Open Serial Monitor to view real-time speed
6. Increase speed (or simulate movement) to test overspeed alarm

---

## Applications
- Car / motorcycle overspeed monitoring
- Fleet tracking and safety system
- Student/college transport monitoring
- Speed-based vehicle automation projects

---

## Future Scope
- Send overspeed alerts to cloud / Blynk / SMS
- GPS location logging on Google Maps
- Integration with GSM or LoRa module
- OLED / TFT speed display on dashboard

---

## Author
Developer: Brijesh Maurya  
Final Year IT Engineering Student  
Domain: IoT, Embedded Systems, Automotive Safety

