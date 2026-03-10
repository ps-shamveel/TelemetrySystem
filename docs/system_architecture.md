# System Architecture

The telemetry system consists of three main components.

## 1 Arduino Sensor Node

Reads sensors and constructs binary telemetry packets.

Communication:
UART

---

## 2 ESP8266 NodeMCU Gateway

Responsibilities:

- Receive UART packets
- Verify CRC
- Extract sensor values
- Publish data to MQTT topics

---

## 3 Raspberry Pi

Acts as

- MQTT broker
- telemetry subscriber
- data visualization endpoint
