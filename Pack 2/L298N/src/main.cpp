#include <Arduino.h>

// enA and enB have to be connected to PMW pins on the Arduino
// Arduino and Motor Driver GNDs have to be connected
// Motor A pins
int enA = 3;
int in1 = 4;
int in2 = 5;

// Motor B pins
int enB = 10;
int in3 = 11;
int in4 = 9;

void setup() {
  // Set all the motor control pins to outputs
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
}

void motorAForward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA, 200);
}

void motorABackward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  analogWrite(enA, 200);
}

void motorBForward() {
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enB, 200);
}

void motorBBackward() {
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enB, 200);
}

void motorsStop() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}

void loop() {
  // Motor A forward, Motor B backward
  motorAForward();
  motorBBackward();
  delay(2000);

  // Motor A backward, Motor B forward
  motorABackward();
  motorBForward();
  delay(2000);

  // Stop both motors
  motorsStop();
  delay(2000);
}
