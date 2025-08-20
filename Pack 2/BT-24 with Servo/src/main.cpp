#include "Arduino.h"
#include <SoftwareSerial.h>
#include <Servo.h>

const byte rxPin = 10;
const byte txPin = 11;
SoftwareSerial BTSerial(rxPin, txPin); // RX, TX
Servo ServoX;
const int ServoXPin = 2;

int Servoangle = 90; //start centered

// command buffer
const int BUF_SIZE = 16;
char cmdBuf[BUF_SIZE];
int bufPos = 0;

void setup() {
  ServoX.attach(ServoXPin);
  pinMode(rxPin, INPUT);
  pinMode(txPin, OUTPUT);
  BTSerial.begin(9600);
  Serial.begin(9600);
  ServoX.write(Servoangle);
  delay(100); // allow servo to initialize
  ServoX.write(0); // set initial position
  delay(1000); // wait for servo to move to initial position
  ServoX.write(Servoangle); // set to initial angle
  Serial.println("Servo Control Ready");
}

void processCommand(const char *cmd) {
  // Expect single-character commands like "1" or "2"
  char c = cmd[0];
  switch (c) {
    case '1':
      Servoangle += 5;
      break;
    case '2':
      Servoangle -= 5;
      break;
    default:
      Serial.print("Unknown command: ");
      Serial.println(c);
      return;
  }
  // constrain to valid servo range
  if (Servoangle < 0) Servoangle = 0;
  if (Servoangle > 180) Servoangle = 180;

  ServoX.write(Servoangle);

  Serial.print("Received command: ");
  Serial.print(c);
  Serial.print("  Servo Angle: ");
  Serial.println(Servoangle);

  // echo back including semicolon
  BTSerial.print(cmd);
  BTSerial.print(';');
}

void loop() {
  while (BTSerial.available()) {
    char incoming = (char)BTSerial.read();
    if (incoming == ';') {
      // terminate and process
      cmdBuf[bufPos] = '\0'; // null-terminate
      if (bufPos > 0) { // only if something is there
        Serial.print("Command received: ");
        Serial.println(cmdBuf);
        processCommand(cmdBuf);
        delay(50);
      }
      bufPos = 0; // reset for next message
    } else {
      // accumulate up to buffer limit
      if (bufPos < BUF_SIZE - 1) {
        cmdBuf[bufPos++] = incoming;
      } else {
        // overflow: reset to avoid corrupt state
        bufPos = 0;
      }
    }
  }

  // Optional small delay to avoid hammering
  delay(20);
}
