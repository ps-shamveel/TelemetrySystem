"""
Raspberry Pi MQTT Subscriber

Part of the ESP8266 MQTT Telemetry System.
Subscribes to sensor telemetry, decodes JSON payloads,
and displays real-time telemetry data.
"""

import paho.mqtt.client as mqtt
import json
import time

# MQTT Configuration
MQTT_BROKER = "localhost"  # Raspberry Pi usually runs the broker locally
MQTT_TOPIC = "telemetry/sensors"

def on_connect(client, userdata, flags, rc):
    print(f"Connected to MQTT broker with result code: {rc}")
    client.subscribe(MQTT_TOPIC)

def on_message(client, userdata, msg):
    try:
        # Decode JSON payload
        payload = msg.payload.decode()
        data = json.loads(payload)
        
        # Display formatted telemetry
        print(f"\n[{time.strftime('%H:%M:%S')}] Telemetry Received:")
        print(f"  - Temperature: {data['temp'] / 10.0:.1f}°C")
        print(f"  - Pressure:    {data['press']} hPa")
        print(f"  - Light Level: {data['light']} (0-1023)")
        
    except Exception as e:
        print(f"Error processing message: {e}")

def main():
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message

    print(f"Starting Telemetry Ground Station (subscribing to {MQTT_TOPIC})...")
    
    try:
        client.connect(MQTT_BROKER, 1883, 60)
        client.loop_forever()
    except KeyboardInterrupt:
        print("\nGround Station shutdown.")
    except Exception as e:
        print(f"Connection failed: {e}")

if __name__ == "__main__":
    main()
