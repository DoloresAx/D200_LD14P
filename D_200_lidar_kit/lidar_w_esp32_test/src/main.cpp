
#include <Arduino.h>

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println("ESP32-S3 Initialized");
}

void loop()
{
    Serial.println("PlatformIO is working!");
    delay(1000);
}
