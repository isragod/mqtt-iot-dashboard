# MQTT IoT Dashboard

This project implements a complete **IoT system** using an **ESP32**, **MQTT (Mosquitto broker)**, and a **Python-based web server (Flask)** to collect, store, and visualize sensor data in real time.

The system reads an analog signal from a potentiometer connected to the ESP32, publishes the data via MQTT, logs it on a server, and displays it through a web dashboard.

---

## 🧩 System Architecture

ESP32 → MQTT Broker → Python MQTT Client → Web Dashboard

---

## 📁 Project Structure

```
mqtt-iot-dashboard/
│
├── broker/
│ ├── main.py # MQTT subscriber and data logger
│ ├── web_server.py # Flask web server for data visualization
│ ├── requirements.txt # Python dependencies
│ └── templates/
│ └── index.html # Web dashboard
│
├── esp32/
│ ├── src/main.cpp # ESP32 firmware (PlatformIO)
│ └── platformio.ini
│
├── .gitignore
└── README.md
```

---

## ⚙️ Requirements

### Software
- Python 3.10 or higher
- Mosquitto MQTT Broker
- PlatformIO
- Flask
- paho-mqtt
- matplotlib

### Hardware
- ESP32 development board
- Potentiometer
- USB cable
- WiFi network

---

## 🚀 How to Run the Project

### 1️⃣ Start the MQTT Broker
```bash
mosquitto
```

### 2️⃣ Run the MQTT Client (Data Logger)
```bash
cd broker
python main.py
```
This script subscribes to the MQTT topic and stores incoming data in a log file.

### 3️⃣ Start the Web Server
```bash
python web_server.py
```
Open your browser and go to:

```
http://localhost:5000
```

### 4️⃣ Upload Code to ESP32
- Configure the MQTT broker IP address
- Build and upload the firmware using PlatformIO
- Rotate the potentiometer to change the transmitted value

---

## 📊 Features
- Real-time sensor data acquisition
- MQTT communication
- Data logging with timestamps
- Web-based data visualization
- Modular and scalable architecture

---

## 🧠 Educational Purpose
This project was developed as part of the Embedded Systems course and demonstrates:

- IoT communication protocols
- Embedded programming with ESP32
- Client-server architecture
- Data visualization with Python

---

## 👨‍💻 Author
Academic Project – Embedded Systems  
Universidad Autónoma de Querétaro (UAQ)