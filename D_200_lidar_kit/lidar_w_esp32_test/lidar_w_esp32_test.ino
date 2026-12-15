#include <Arduino.h>

#define LED_PIN 48

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32-S3 is working!");

  pinMode(48, OUTPUT);
  pinMode(38, OUTPUT);
}

void loop() {
  digitalWrite(48, HIGH);
  digitalWrite(38, HIGH);
  Serial.println("ON");
  delay(1000);

  digitalWrite(48, LOW);
  digitalWrite(38, LOW);
  Serial.println("OFF");
  delay(1000);
}
