#include <Arduino.h>
#include <ESP32Servo.h>

Servo lighterServo;
Servo lighterTiltServo;
Servo lighterBaseServo;
Servo cigServo;
Servo taserServo;
Servo taserRelayServo;

int lighterServoPin = 13;
int lighterTiltServoPin = 12;
int lighterBaseServoPin = 14;
int cigServoPin = 27;
int taserServoPin = 26;
int relayPin = 25;
int taserRelayServoPin = 33;
int irPin = 32; // IR sensor pin

int lighter_up_pos = 110;
int lighter_down_pos = 0;
bool atX = true; // Track current position

bool firstCycleDone = false;
bool objectPreviouslyDetected = false;

void setup() {
  Serial.begin(9600);

  pinMode(irPin, INPUT);

  lighterServo.attach(lighterServoPin);
  lighterTiltServo.attach(lighterTiltServoPin);
  lighterBaseServo.attach(lighterBaseServoPin);
  cigServo.attach(cigServoPin);
  taserServo.attach(taserServoPin);
  taserRelayServo.attach(taserRelayServoPin);

  lighterServo.write(lighter_up_pos);
  lighterBaseServo.write(0);
  lighterTiltServo.write(90);
  cigServo.write(155);
  taserServo.write(175);
  taserRelayServo.write(90);

  Serial.println("Ready. Waiting for IR trigger...");
}

void loop() {
  if (firstCycleDone) return; // Stop after first cycle is complete

  bool objectDetected = digitalRead(irPin) == LOW;
  // Change to == HIGH if your sensor outputs HIGH when object detected

  if (objectDetected && !objectPreviouslyDetected) {
    // FIRST TRIGGER: Run the full lighter-down sequence
    Serial.println("IR sensor triggered! Running first part...");

    cigServo.write(5);
    delay(500);
    lighterBaseServo.write(140);
    delay(750);
    lighterTiltServo.write(70);
    delay(250);
    taserServo.write(0);
    delay(1000);
    lighterServo.write(lighter_down_pos);
    delay(500);

    // Turn ON relay servo and keep it ON until IR clears
    taserRelayServo.write(180);
    Serial.println("Relay ON - waiting for IR sensor to clear...");
    while (digitalRead(irPin) == LOW) { 
      delay(50); // small delay to avoid busy looping
    }

    Serial.println("IR sensor cleared! Turning relay OFF and resetting...");
    taserRelayServo.write(90);

    // Reset sequence
    lighterServo.write(lighter_up_pos);
    delay(250);
    taserServo.write(175);
    delay(250);
    lighterTiltServo.write(100);
    delay(250);
    lighterBaseServo.write(0);
    delay(500);

    cigServo.write(155);
    firstCycleDone = true; // Disable any further triggering
  }
}
