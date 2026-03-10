# Setup Guide

## Step 1 — Arduino

Upload firmware:

firmware/arduino_sensor_node/sensor_node.ino

Connections:

Arduino TX → NodeMCU RX  
Arduino GND → NodeMCU GND

---

## Step 2 — NodeMCU

Upload:

firmware/nodemcu_gateway/nodemcu_gateway.ino

Install libraries:

- ESP8266WiFi
- PubSubClient

The NodeMCU creates a WiFi Access Point.

SSID:
NodeMCU_AP

---

## Step 3 — Raspberry Pi

Install MQTT broker:

sudo apt update
sudo apt install mosquitto mosquitto-clients

Install Python library:

pip install paho-mqtt

Run subscriber:

python3 subscriber.py
