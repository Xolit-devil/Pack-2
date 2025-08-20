#include <Servo.h>
#include <Arduino.h>
const byte JOY_X = A0;
const byte JOY_Y = A1;
const byte SERVO_X_PIN = 6;
const byte SERVO_Y_PIN = 7;

Servo servoX, servoY;

void setup() {
  Serial.begin(9600);
  servoX.attach(SERVO_X_PIN);
  servoY.attach(SERVO_Y_PIN);
}

void loop() {
  int x = analogRead(JOY_X);           // 0..1023
  int y = analogRead(JOY_Y);           // 0..1023

  int angleX = map(x, 0, 1023, 0, 180);
  int angleY = map(y, 0, 1023, 0, 180);
  int AngleX = map(angleX,0,60,0,180);
  int AngleY = map(angleY,0,60,0,180);


  servoX.write(AngleX);
  servoY.write(AngleY);
  Serial.print("X: ");
  Serial.print(AngleX); 
  Serial.print(" Y: ");
  Serial.println(AngleY);
}
