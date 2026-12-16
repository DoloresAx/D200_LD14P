
#include <Arduino.h>

#define LIDAR_RX_PIN 18
#define LIDAR_BAUD   230400

#define PACKET_SIZE  47
#define POINT_COUNT  12

HardwareSerial LidarSerial(1);

uint8_t packet[PACKET_SIZE];
uint8_t packetIndex = 0;

// CRC8 table generation (Polynomial 0x4D)
uint8_t crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0;

    for (uint8_t i = 0; i < len; i++)
    {
        crc ^= data[i];

        for (uint8_t j = 0; j < 8; j++)
        {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x4D;
            else
                crc <<= 1;
        }
    }

    return crc;
}

uint16_t readUint16(uint8_t low, uint8_t high)
{
    return (uint16_t)low | ((uint16_t)high << 8);
}

void decodePacket()
{
    uint16_t speed = readUint16(packet[2], packet[3]);

    uint16_t startAngle =
        readUint16(packet[4], packet[5]);

    uint16_t endAngle =
        readUint16(packet[42], packet[43]);

    uint16_t timestamp =
        readUint16(packet[44], packet[45]);

    float start = startAngle / 100.0f;
    float end = endAngle / 100.0f;

    if (end < start)
        end += 360.0f;

    float angleStep = (end - start) / (POINT_COUNT - 1);

    Serial.printf(
        "\nSpeed: %u deg/s | Timestamp: %u ms\n",
        speed, timestamp
    );

    Serial.println("Angle(deg) | Distance(mm) | Intensity");
    Serial.println("-------------------------------------");

    for (int i = 0; i < POINT_COUNT; i++)
    {
        int offset = 6 + (i * 3);

        uint16_t distance =
            readUint16(packet[offset], packet[offset + 1]);

        uint8_t intensity = packet[offset + 2];

        float angle = start + (angleStep * i);

        if (angle >= 360.0f)
            angle -= 360.0f;

        Serial.printf(
            "%9.2f | %12u | %u\n",
            angle, distance, intensity
        );
    }
}

void processByte(uint8_t data)
{
    // Find packet header
    if (packetIndex == 0)
    {
        if (data == 0x54)
        {
            packet[packetIndex++] = data;
        }
        return;
    }

    if (packetIndex == 1)
    {
        if (data == 0x2C)
        {
            packet[packetIndex++] = data;
        }
        else
        {
            packetIndex = (data == 0x54) ? 1 : 0;
            if (packetIndex == 1)
                packet[0] = 0x54;
        }
        return;
    }

    packet[packetIndex++] = data;

    if (packetIndex >= PACKET_SIZE)
    {
        uint8_t calculatedCRC = crc8(packet, 46);
        uint8_t receivedCRC = packet[46];

        if (calculatedCRC == receivedCRC)
        {
            decodePacket();
        }
        else
        {
            Serial.println("CRC ERROR");
        }

        packetIndex = 0;
    }
}

void setup()
{
    Serial.begin(115200);

    LidarSerial.begin(
        LIDAR_BAUD,
        SERIAL_8N1,
        LIDAR_RX_PIN,
        -1
    );

    delay(1000);

    Serial.println("D200 LiDAR Packet Decoder");
    Serial.println("Waiting for packets...");
}

void loop()
{
    while (LidarSerial.available())
    {
        uint8_t data = LidarSerial.read();
        processByte(data);
    }
}
