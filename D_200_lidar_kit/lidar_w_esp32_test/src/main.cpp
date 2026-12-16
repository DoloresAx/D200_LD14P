
#include <Arduino.h>

// LiDAR UART Configuration
#define LIDAR_RX_PIN 18
#define LIDAR_BAUD   230400

HardwareSerial LidarSerial(1);

void setup()
{
    // USB Serial for PC Debugging
    Serial.begin(115200);

    // UART1 for D200 LiDAR
    LidarSerial.begin(
        LIDAR_BAUD,
        SERIAL_8N1,
        LIDAR_RX_PIN,
        -1
    );

    delay(1000);

    Serial.println();
    Serial.println("D200 LiDAR UART Test");
    Serial.println("--------------------");
    Serial.println("RX Pin: GPIO18");
    Serial.println("Baud Rate: 230400");
}

void loop()
{
    static uint16_t count = 0;

    while (LidarSerial.available())
    {
        uint8_t data = LidarSerial.read();

        if (data < 0x10)
            Serial.print("0");

        Serial.print(data, HEX);
        Serial.print(" ");

        count++;

        if (count >= 32)
        {
            Serial.println();
            count = 0;
        }
    }
}
