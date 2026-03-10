# Telemetry Packet Protocol

The system uses a custom binary telemetry packet for reliable sensor transmission.

## Packet Structure

Byte | Field | Description
---- | ---- | ----
0 | Start Byte | Packet start indicator (0xAA)
1 | Packet Type | Telemetry packet identifier
2 | Payload Length | Length of sensor payload
3-4 | Temperature | 16-bit sensor value
5-6 | Pressure | 16-bit sensor value
7-8 | Light | 16-bit sensor value
9 | CRC | XOR checksum of previous bytes

Total Packet Size: 10 bytes

## CRC Calculation

CRC is computed as XOR of all previous bytes.

```
crc = byte0 ^ byte1 ^ ... ^ byte8
```

## Example Packet

```
AA 01 06 01F4 012C 00FA CRC
```

Meaning:

Temperature = 500  
Pressure = 300  
Light = 250
