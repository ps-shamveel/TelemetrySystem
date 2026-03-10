/**
 * NodeMCU Gateway
 * 
 * Part of the ESP8266 MQTT Telemetry System.
 * Receives UART packets from Arduino, verifies CRC,
 * and publishes sensor data to an MQTT broker.
 */

#include <ESP8266WiFi.h>
#include <PubSubClient.h>

const char* ssid = "NodeMCU_AP";
const char* password = "telemetry_pwd";
const char* mqtt_server = "192.168.1.1"; // Replace with your Raspberry Pi IP

WiFiClient espClient;
PubSubClient client(espClient);

struct TelemetryPacket {
    uint8_t startByte;
    uint8_t packetType;
    uint8_t length;
    uint16_t temperature;
    uint16_t pressure;
    uint16_t light;
    uint8_t crc;
} __attribute__((packed));

void setup_wifi() {
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }
}

void reconnect() {
    while (!client.connected()) {
        if (client.connect("ESP8266_Gateway")) {
            client.subscribe("telemetry/control");
        } else {
            delay(5000);
        }
    }
}

void setup() {
    Serial.begin(9600);
    setup_wifi();
    client.setServer(mqtt_server, 1883);
}

void loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();

    if (Serial.available() >= sizeof(TelemetryPacket)) {
        TelemetryPacket pkt;
        Serial.readBytes((char*)&pkt, sizeof(TelemetryPacket));

        if (pkt.startByte == 0xAA) {
            uint8_t crc = 0;
            uint8_t* ptr = (uint8_t*)&pkt;
            for (int i = 0; i < sizeof(TelemetryPacket) - 1; i++) {
                crc ^= ptr[i];
            }

            if (crc == pkt.crc) {
                // Publish validated sensor data
                String payload = "{\"temp\":" + String(pkt.temperature) + 
                                 ", \"press\":" + String(pkt.pressure) + 
                                 ", \"light\":" + String(pkt.light) + "}";
                client.publish("telemetry/sensors", payload.c_str());
            }
        }
    }
}
