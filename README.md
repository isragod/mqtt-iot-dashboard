# MQTT IoT Dashboard 📡📊

Proyecto de IoT que integra un **ESP32**, **MQTT (Mosquitto)** y un **servidor web en Python (Flask)** para visualizar datos en tiempo real.

## 🧩 Arquitectura
ESP32 → MQTT Broker → Python (Subscriber) → Web Dashboard

## 📁 Estructura del proyecto
mqtt-iot-dashboard/
│
├── broker/
│ ├── main.py # Cliente MQTT que guarda datos
│ ├── web_server.py # Servidor web (Flask)
│ ├── requirements.txt
│ └── templates/
│ └── index.html
│
├── esp32/
│ ├── src/main.cpp # Código ESP32
│ └── platformio.ini
│
└── README.md


## ⚙️ Requisitos
- Python 3.10+
- Mosquitto MQTT Broker
- ESP32
- PlatformIO
- MQTTX (opcional para pruebas)

## 🚀 Ejecución

### 1️⃣ Broker MQTT
```bash
mosquitto


2️⃣ Cliente MQTT (Python)
cd broker
python main.py


3️⃣ Servidor Web
python web_server.py

Abrir en navegador: