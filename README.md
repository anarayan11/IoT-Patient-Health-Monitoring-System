
# IoT-Based Real-Time Patient Health Monitoring System Using ESP32 and MAX30102

This project implements a low-cost IoT-based health monitoring system capable of measuring **heart rate (BPM)** and **oxygen saturation (SpO₂)** using the MAX30102 sensor and ESP32 microcontroller. The data is transmitted in real-time to the **Blynk IoT Cloud** and visualized on a mobile dashboard.

## 🚀 Features
- Real-time heart rate and SpO₂ monitoring  
- Wireless transmission using ESP32’s Wi-Fi  
- Live visualization on Blynk IoT app  
- Low power, compact, and modular design  
- Extendable for temperature, ECG, and AI analytics  

## 🧠 Hardware Components
- ESP32 Development Board  
- MAX30102 Pulse Oximeter Sensor  
- Breadboard and jumper wires  
- Power supply (USB or Li-ion)  

## 🧩 Software Tools
- Arduino IDE  
- Blynk IoT Platform  
- SparkFun MAX3010x Library  
- WiFi and Wire libraries for ESP32  

## 📊 System Architecture
The ESP32 reads SpO₂ and BPM data from MAX30102 through the I²C interface, processes the readings, and uploads them to the Blynk Cloud. The app displays values on digital gauges and plots live graphs.

## 📁 Repository Structure
IoT-Patient-Health-Monitoring/
├── paper/ → IEEE-formatted report and diagrams
├── code/ → Arduino source code
└── README.md → Project overview

## 🧪 Results
- Average deviation from medical oximeter: < 2%
- Transmission delay: 20–100 ms
- Power consumption: ~200 mA

## 🧾 Citation
If you use this work, please cite:
**A. Narayan**, “IoT-Based Real-Time Patient Health Monitoring System Using ESP32 and MAX30102,” *VIT Vellore, 2025.*

## 🧑‍💻 Author
**Atmikha Narayan**  
School of Computer Science and Engineering  
Vellore Institute of Technology, India  

