<<<<<<< HEAD
# ESP8266 MQTT Telemetry System

A distributed embedded telemetry system that streams multi-sensor data from an Arduino node to a Raspberry Pi using an ESP8266 gateway.

The system implements a **custom binary telemetry protocol with CRC error detection** and **MQTT wireless streaming**.

---

## System Architecture

Arduino → ESP8266 NodeMCU → MQTT → Raspberry Pi

1. Arduino collects sensor data
2. Data is encoded into binary telemetry packets
3. ESP8266 receives packets via UART
4. Packets are verified using CRC
5. Sensor data is published via MQTT
6. Raspberry Pi subscribes and displays telemetry

---

## Features

- Binary telemetry packet protocol
- Multi-sensor packet format
- CRC error detection
- UART communication
- MQTT wireless telemetry
- No external internet required

---

## Repository Structure

```
firmware/
arduino_sensor_node/
nodemcu_gateway/

raspberry_pi/
subscriber.py

protocol/
telemetry_packet.md

docs/
setup_guide.md
```

---

## Hardware Used

- Arduino (sensor node)
- ESP8266 NodeMCU (communication gateway)
- Raspberry Pi (MQTT broker + subscriber)

---

## Technologies

- Embedded C / Arduino
- ESP8266 WiFi
- UART communication
- MQTT protocol
- Python
- Mosquitto MQTT Broker

---

## Applications

- IoT telemetry systems
- robotics sensor streaming
- distributed embedded systems
- wireless monitoring
=======
# TelemetrySystem
>>>>>>> 6da556ae0af88dbdc7d9991013af2a2793d44210
