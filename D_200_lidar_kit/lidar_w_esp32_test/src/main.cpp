
#include <Arduino.h>
#include <math.h>

#define LIDAR_RX_PIN 18
#define LIDAR_BAUD   230400

#define PACKET_SIZE  47
#define POINT_COUNT  12

#define SCAN_SIZE    360

HardwareSerial LidarSerial(1);

uint8_t packet[PACKET_SIZE];
uint8_t packetIndex = 0;

// 360-degree scan buffer
struct ScanPoint
{
    uint16_t distance;
    uint8_t intensity;
    bool valid;
};

ScanPoint scanBuffer[SCAN_SIZE];

uint16_t validCount = 0;
uint32_t scanNumber = 0;

float previousStartAngle = -1.0f;
bool scanStarted = false;


// CRC8 - Polynomial 0x4D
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
    return (uint16_t)low |
           ((uint16_t)high << 8);
}


// Clear 360-degree buffer
void clearScanBuffer()
{
    for (int i = 0; i < SCAN_SIZE; i++)
    {
        scanBuffer[i].distance = 0;
        scanBuffer[i].intensity = 0;
        scanBuffer[i].valid = false;
    }

    validCount = 0;
}


// Store one LiDAR point
void storePoint(float angle,
                uint16_t distance,
                uint8_t intensity)
{
    if (distance == 0)
        return;

    int index = (int)roundf(angle);

    if (index >= SCAN_SIZE)
        index -= SCAN_SIZE;

    if (index < 0)
        index += SCAN_SIZE;

    if (!scanBuffer[index].valid)
        validCount++;

    scanBuffer[index].distance = distance;
    scanBuffer[index].intensity = intensity;
    scanBuffer[index].valid = true;
}


// Output one complete scan as CSV
void outputScan()
{
    scanNumber++;

    Serial.printf(
        "SCAN,%lu,%u",
        (unsigned long)scanNumber,
        validCount
    );

    for (int i = 0; i < SCAN_SIZE; i++)
    {
        uint16_t distance = scanBuffer[i].valid
                          ? scanBuffer[i].distance
                          : 0;

        Serial.printf(",%u", distance);
    }

    Serial.println();
}


// Detect 360-degree revolution boundary
void checkScanBoundary(float startAngle)
{
    if (previousStartAngle >= 0.0f)
    {
        // Detect transition from high angle to low angle
        if (previousStartAngle > 300.0f &&
            startAngle < 60.0f)
        {
            if (scanStarted)
            {
                outputScan();
            }

            clearScanBuffer();
            scanStarted = true;
        }
    }

    previousStartAngle = startAngle;
}


// Decode LiDAR packet
void decodePacket()
{
    uint16_t startAngleRaw =
        readUint16(packet[4], packet[5]);

    uint16_t endAngleRaw =
        readUint16(packet[42], packet[43]);

    float start = startAngleRaw / 100.0f;
    float end = endAngleRaw / 100.0f;

    if (end < start)
        end += 360.0f;

    float angleStep =
        (end - start) / (POINT_COUNT - 1);

    checkScanBoundary(start);

    for (int i = 0; i < POINT_COUNT; i++)
    {
        int offset = 6 + (i * 3);

        uint16_t distance =
            readUint16(
                packet[offset],
                packet[offset + 1]
            );

        uint8_t intensity = packet[offset + 2];

        float angle = start + (angleStep * i);

        if (angle >= 360.0f)
            angle -= 360.0f;

        if (scanStarted)
        {
            storePoint(
                angle,
                distance,
                intensity
            );
        }
    }
}


// Process incoming serial byte
void processByte(uint8_t data)
{
    if (packetIndex == 0)
    {
        if (data == 0x54)
            packet[packetIndex++] = data;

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

        packetIndex = 0;
    }
}


void setup()
{
    Serial.begin(921600);

    LidarSerial.begin(
        LIDAR_BAUD,
        SERIAL_8N1,
        LIDAR_RX_PIN,
        -1
    );

    clearScanBuffer();

    delay(1000);

    Serial.println("LD19 360 Degree Scanner");
    Serial.println("Waiting for LiDAR...");
}


void loop()
{
    while (LidarSerial.available())
    {
        uint8_t data = LidarSerial.read();

        processByte(data);
    }
}
