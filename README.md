# 🚗 IoT Smart Rover with ThingsBoard Control & Gas Monitoring (Remote expedition vehicle to test Human habitabilty)
uses sim module for worldwide communicatio and can be controlled thorugh thinksborad app from anywere
used dismembered mobile device for camera feed through Alfredcamera free app

<div align="center">

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?style=for-the-badge\&logo=arduino)
![ESP8266](https://img.shields.io/badge/ESP8266-NodeMCU-E7352C?style=for-the-badge)
![ThingsBoard](https://img.shields.io/badge/ThingsBoard-IoT-blue?style=for-the-badge)
![MQ135](https://img.shields.io/badge/Sensor-MQ135-green?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)

**A Wi-Fi controlled 4WD smart rover using Arduino UNO, NodeMCU ESP8266, AFMotor Shield and ThingsBoard Dashboard with real-time gas monitoring.**

</div>

---

# 📖 Overview

This project demonstrates a **Wi-Fi controlled 4-wheel rover** capable of remote navigation through the **ThingsBoard IoT Dashboard**. The rover uses an **Arduino UNO** for motor control and a **NodeMCU ESP8266** for Wi-Fi communication.

Along with movement control, the rover continuously monitors air quality using an **MQ135 Gas Sensor** and sends the readings to the ThingsBoard dashboard in real time.

---

# ✨ Features

✅ Wi-Fi Controlled Rover

✅ Forward, Backward, Left & Right Movement

✅ Tank Steering

✅ Real-Time Speed Control

✅ Press-and-Hold Driving Controls

✅ Real-Time MQ135 Gas Sensor Monitoring

✅ ThingsBoard Cloud Integration

✅ Arduino + ESP8266 Communication

---

# 🛠 Hardware Used

| Component            | Quantity    |
| -------------------- | ----------- |
| Arduino UNO          | 1           |
| NodeMCU ESP8266      | 1           |
| L293D AFMotor Shield | 1           |
| DC Gear Motors       | 4           |
| Wheels               | 4           |
| MQ135 Gas Sensor     | 1           |
| Battery Pack         | 1           |
| Chassis              | 1           |
| Jumper Wires         | As Required |

---

# 📷 Project Preview

> Add your project images here

```
images/
│
├── rover.jpg
├── dashboard.png
├── circuit.png
└── working.gif
```

Example:

```md
![Rover](images/rover.jpg)

![Dashboard](images/dashboard.png)
```

---

# 🔌 Wiring Diagram

## Motor Connections

| Motor Shield | Wheel       |
| ------------ | ----------- |
| M1           | Left Front  |
| M2           | Left Rear   |
| M3           | Right Front |
| M4           | Right Rear  |

---

## NodeMCU ↔ Arduino

| NodeMCU | Arduino |
| ------- | ------- |
| D7      | D2 (RX) |
| GND     | GND     |

---

## MQ135

| MQ135 | Arduino |
| ----- | ------- |
| VCC   | 5V      |
| GND   | GND     |
| AO    | A0      |

---

# 🕹 Rover Controls

| Button | Action     |
| ------ | ---------- |
| ▲      | Forward    |
| ▼      | Backward   |
| ◀      | Left Turn  |
| ▶      | Right Turn |
| ■      | Stop       |

---

# 🚘 Steering Logic

| Command  | Left Wheels | Right Wheels |
| -------- | ----------- | ------------ |
| Forward  | Forward     | Forward      |
| Backward | Backward    | Backward     |
| Left     | Backward    | Forward      |
| Right    | Forward     | Backward     |
| Stop     | Stop        | Stop         |

---

# 🎛 Speed Control

A ThingsBoard slider allows real-time adjustment of rover speed.

Speed levels are internally mapped to provide sufficient torque for reliable motion.

| Slider Range | Motor PWM |
| ------------ | --------- |
| 0            | Stop      |
| 1–50         | 230       |
| 51–100       | 240       |
| 101–150      | 245       |
| 151–200      | 250       |
| 201–255      | 255       |

---

# 🌐 ThingsBoard Dashboard

Dashboard includes:

* 🎮 Rover Direction Controls
* ⚡ Speed Slider
* 🌡 MQ135 Gas Level Display
* 📈 Live Sensor Graph
* 🚨 Gas Alert Indicator

---

# ⚙ Software Stack

* Arduino IDE
* ESP8266 Board Package
* AFMotor Library
* PubSubClient
* SoftwareSerial
* ThingsBoard Cloud

---

# 📂 Project Structure

```
IoT-Smart-Rover/
│
├── Arduino/
│   └── Rover_Control.ino
│
├── NodeMCU/
│   └── ESP8266_ThingsBoard.ino
│
├── images/
│   ├── rover.jpg
│   ├── dashboard.png
│   ├── wiring.png
│   └── working.gif
│
├── README.md
└── LICENSE
```

---

# 🚀 Getting Started

## Clone Repository

```bash
git clone https://github.com/yourusername/IoT-Smart-Rover.git
```

---

## Upload Arduino Code

Upload the Arduino sketch to the Arduino UNO.

---

## Upload NodeMCU Code

Upload the ESP8266 sketch after updating:

```cpp
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
#define TOKEN "YOUR_THINGSBOARD_TOKEN"
```

---

## Configure Dashboard

Create:

* Direction Buttons
* Speed Slider
* Gas Gauge
* Gas Chart

Bind them to your ThingsBoard device.

---

# 📡 Communication Flow

```text
ThingsBoard Dashboard
          │
          ▼
 NodeMCU ESP8266
          │
  SoftwareSerial
          │
          ▼
   Arduino UNO
          │
    AFMotor Shield
          │
          ▼
      DC Motors

MQ135
   │
   ▼
Arduino UNO
   │
NodeMCU ESP8266
   │
ThingsBoard Dashboard
```

---

# 📊 Future Improvements

* 📷 ESP32-CAM Live Video Streaming
* 🛰 GPS Tracking
* 📍 Autonomous Navigation
* 🤖 Obstacle Avoidance
* ☁ OTA Firmware Updates
* 🔋 Battery Percentage Monitoring
* 📱 Mobile App Integration
* 🎮 Joystick Control

---

# 🎥 Demo

Add a GIF or YouTube link showcasing the rover in action.

```md
![Demo](images/working.gif)
```

or

```
https://youtu.be/your-demo-video
```

---

# 🤝 Contributing

Contributions are welcome!

1. Fork the repository
2. Create a new branch

```bash
git checkout -b feature-name
```

3. Commit changes

```bash
git commit -m "Added feature"
```

4. Push

```bash
git push origin feature-name
```

5. Open a Pull Request

---

# 📜 License

This project is licensed under the MIT License.

---

# 👨‍💻 Author

**Suyash V**

GitHub: **[https://github.com/suyash010](https://github.com/suyash010)**

---

<div align="center">

### ⭐ If you found this project useful, consider giving it a star!

**Made with ❤️ using Arduino, ESP8266 and ThingsBoard**

</div>
