#include <Arduino.h>

int Xpin = A1;
int Ypin =A0;
int Buttonpin =2;
int Xval;
int Yval;
bool Buttonpressed;

void setup() {
  
  Serial.begin(9600);
  pinMode(Xpin,INPUT);
  pinMode(Ypin,INPUT);
  pinMode(Buttonpin,INPUT_PULLUP);//pullup resistor reasons
}

void loop() {
  Xval= analogRead(Xpin);
  Yval=analogRead(Ypin);
  Buttonpressed=digitalRead(Buttonpin);
  Serial.print("X: ");
  Serial.print(Xval);
  Serial.print(" // Y: ");
  Serial.print(Yval);
  Serial.print(" // Button: ");
  Serial.println(Buttonpressed);

  delay(1000);
  


}





//https://www.youtube.com/watch?v=9z5FsTzYWE4&pp=0gcJCdgAo7VqN5tD robotic arm guide