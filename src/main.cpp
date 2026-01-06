#include <Arduino.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

#define trigPin  25
#define echoPin  33
#define ledSignalPin 32

float duration;
float distance;

const float thresholdDistance = 50.0;
const unsigned long cooldownTime = 2500;

bool triggered = false;
unsigned long triggerTime = 0;

void triggerPulse();
float readDistance();

void setup() {
  Serial.begin(115200);
  SerialBT.begin("Checkpoint");

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ledSignalPin, OUTPUT);
  digitalWrite(ledSignalPin, LOW);
}

void loop() {
  distance = readDistance();
  if (!triggered && distance > 0 && distance < thresholdDistance) {
    triggered = true;
    triggerTime = millis();

    // Serial.println("Object passed");
    SerialBT.write('1');
  }

  if (triggered && millis() - triggerTime > cooldownTime && distance > thresholdDistance) {
    triggered = false;
  }

  if (triggered == true) 
    digitalWrite(ledSignalPin, HIGH);
  else digitalWrite(ledSignalPin, LOW);

  delay(50);
}

void triggerPulse() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
}

float readDistance() {
  triggerPulse();
  duration = pulseIn(echoPin, HIGH, 25000); 

  if (duration == 0) return -1; 

  float d = (duration * 0.0343) / 2;
  return d;
}
