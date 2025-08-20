
#include <Arduino.h>

#include <AFMotor.h>
AF_DCMotor motor(4); //calling motor 1

AF_DCMotor motor2(3);
AF_DCMotor motor3(2); //calling motor 3
AF_DCMotor motor4(1); //calling motor 4
 //calling motor 2
 const int Receive_Pin = A5;
void setup() {
  
  Serial.begin(9600);           // set up Serial library at 9600 bps
  Serial.println("Motor test!");
  
  // turn on motor
  motor.setSpeed(250);
  motor2.setSpeed(255);
  motor3.setSpeed(255);
  motor4.setSpeed(255);
  motor.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);  
  motor4.run(RELEASE);
  motor.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
 
  // BLuetooth
  BTSerial.begin(9600);
  
}

void loop() {
}

//https://youtu.be/VajbKZA7VbE?si=ixsgrGM_TTLQwUVn

//comands:
//AF_DCMotor motor(1); naming the motor
//motor.setSpeed(50); setting speep 0-255
//motor.run(Direction); FORWARD or BACKWARD