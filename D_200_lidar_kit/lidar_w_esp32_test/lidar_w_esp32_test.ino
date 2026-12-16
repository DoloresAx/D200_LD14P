#include <Arduino.h>

#define LIDAR_RX_PIN 18  // D200 TX (Pin 3) နှင့် ချိတ်ထားသည့် Pin
#define LIDAR_TX_PIN 17  // မသုံးပါ (D200 PWR/RX ကို GND ချထားပြီးဖြစ်သည်)
#define LIDAR_BAUD   230400

void setup() {
  Serial.begin(115200);
  unsigned long start = millis();
  while (!Serial && (millis() - start < 3000)) {
    delay(10);
  }
  Serial.println("ESP32-S3 D200 Raw Hex Debug စတင်နေပါပြီ...");

  // LiDAR အတွက် Serial1 စတင်ခြင်း
  Serial1.begin(LIDAR_BAUD, SERIAL_8N1, LIDAR_RX_PIN, LIDAR_TX_PIN);
}

void loop() {
  static int count = 0;

  while (Serial1.available()) {
    uint8_t b = Serial1.read();
    Serial.printf("%02X ", b);
    count++;

    if (count % 16 == 0) {
      Serial.println();
    }
  }
}