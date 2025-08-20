// Adafruit Motor shield library copyright 
// Adafruit Industries LLC, 2009
// this code is public domain, enjoy!
#include <Arduino.h>
#include <AFMotor.h>
AF_Stepper motor(48, 1); // 48 Steps / revolution, port 2, M3+M4
// Object name: motor
int speed =255;
const int revolution=2048;
void setup() {
Serial.begin(9600); // Serial Interface with 9600 bps
Serial.println("Stepper test!");
motor.setSpeed(speed); // 10 revolutions / Minute
Serial.println("INTERLEAVE");
motor.step(revolution, FORWARD, DOUBLE);
Serial.println("SINGLE");
motor.step(revolution, FORWARD, SINGLE);
Serial.println("INTERLEAVE");
motor.step(revolution,FORWARD,DOUBLE);
Serial.println("INTERLEAVE finished");
delay(1000);


}
void loop() {
// 100 steps each in different modes
motor.step(1000, FORWARD, SINGLE);
motor.step(100, BACKWARD, SINGLE);
motor.step(100, FORWARD, DOUBLE);
motor.step(100, BACKWARD, DOUBLE);
motor.step(100, FORWARD, INTERLEAVE);
motor.step(100, BACKWARD, INTERLEAVE);
motor.step(100, FORWARD, MICROSTEP);
motor.step(100, BACKWARD, MICROSTEP);
}

//interleave makes a half turn when SINGLE makes a full one
//