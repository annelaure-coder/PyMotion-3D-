// --- Wireless 3D Sprite Control (Full Version) ---
// Components:
// Arduino UNO + HC-05 + Joystick (X, Y, Z, SW)
// HC-05 connections: 
// VCC → 5V | GND → GND | TX → 10 | RX → 11 (via voltage divider)

#include <SoftwareSerial.h>

SoftwareSerial BT(10, 11); // RX, TX

int xPin = A0;  // Joystick X
int yPin = A1;  // Joystick Y
int zPin = A2;  // Optional Z-axis (e.g., throttle)
int buttonPin = 7; // Joystick button (usually active LOW)

int xVal, yVal, zVal, buttonState;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  pinMode(buttonPin, INPUT_PULLUP); // Button active LOW
  Serial.println("Bluetooth 3D joystick ready...");
}

void loop() {
  xVal = analogRead(xPin);
  yVal = analogRead(yPin);
  zVal = analogRead(zPin);
  buttonState = digitalRead(buttonPin);

  // Map joystick values (-100 to +100)
  int xMapped = map(xVal, 0, 1023, -100, 100);
  int yMapped = map(yVal, 0, 1023, -100, 100);
  int zMapped = map(zVal, 0, 1023, -100, 100);

  // Button: 1 = released, 0 = pressed
  // Send data in format: x,y,z,b
  BT.print(xMapped);
  BT.print(",");
  BT.print(yMapped);
  BT.print(",");
  BT.print(zMapped);
  BT.print(",");
  BT.println(buttonState);

  delay(100);
}
