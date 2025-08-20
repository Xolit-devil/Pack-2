#include <Arduino.h>
#include <IRremote.hpp>

const int Receive_Pin =6;
const int Fan_pin =2;
void setup() {
 Serial.begin(9600); // here we initialize the thing that gives us text to pc "serial monitor"
 IrReceiver.begin(Receive_Pin, ENABLE_LED_FEEDBACK); // enable the pin to receive signals
 pinMode(Fan_pin,OUTPUT);// enable the pin to turn on/off the fan
}

void loop() {
  if (IrReceiver.decode())
  {
    Serial.println(IrReceiver.decodedIRData.decodedRawData,HEX); 
    IrReceiver.printIRResultShort(&Serial);
    
    switch(IrReceiver.decodedIRData.decodedRawData)
    {
      case 0xF30CFF00:
      Serial.println("1");
      digitalWrite(Fan_pin,HIGH);
      break;
      case 0xE916FF00:
      Serial.println("0");
      digitalWrite(Fan_pin,LOW);  
      break;
    }
    IrReceiver.resume();
  }
  
}

//Here I had the following problem: each time the motor started (I pressed 1), the infrared sensor would go wild with noise and get so hot it started emmiting infrared itself.
//Ther problem occures only whe nthe infrared and the motor(or the wiring of the motor and the batery) are close(less than 4 cm)
//Possible solution: Put capacitators around https://electronics.stackexchange.com/questions/491605/my-ir-receiver-becomes-erratic-after-one-motor-in-the-circuit-starts-spinning forum on capacitator
//https://www.youtube.com/watch?v=jXEVZga9l1s&ab_channel=TechsPassion video on relay
