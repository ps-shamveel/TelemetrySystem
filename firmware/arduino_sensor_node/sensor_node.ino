/**
 * Arduino Sensor Node
 * 
 * Part of the ESP8266 MQTT Telemetry System.
 * Reads sensors, constructs a binary telemetry packet with CRC,
 * and transmits it via UART to the ESP8266 gateway.
 */

#define START_BYTE 0xAA
#define PACKET_TYPE 0x01
#define PAYLOAD_SIZE 6

struct TelemetryPacket {
    uint8_t startByte;
    uint8_t packetType;
    uint8_t length;
    uint16_t temperature;
    uint16_t pressure;
    uint16_t light;
    uint8_t crc;
} __attribute__((packed));

void setup() {
    Serial.begin(9600);
}

uint8_t calculateCRC(TelemetryPacket* pkt) {
    uint8_t crc = 0;
    uint8_t* ptr = (uint8_t*)pkt;
    for (int i = 0; i < sizeof(TelemetryPacket) - 1; i++) {
        crc ^= ptr[i];
    }
    return crc;
}

void loop() {
    TelemetryPacket pkt;
    
    // Simulate sensor readings
    pkt.startByte = START_BYTE;
    pkt.packetType = PACKET_TYPE;
    pkt.length = PAYLOAD_SIZE;
    pkt.temperature = random(200, 350); // 20.0C to 35.0C (scaled by 10)
    pkt.pressure = random(980, 1020);   // hPa
    pkt.light = analogRead(A0);         // 0-1023

    pkt.crc = calculateCRC(&pkt);

    // Transmit binary packet
    Serial.write((uint8_t*)&pkt, sizeof(TelemetryPacket));

    delay(2000); // Send every 2 seconds
}
