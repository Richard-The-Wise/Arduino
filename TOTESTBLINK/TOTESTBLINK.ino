#include "Arduino.h"
#include "Mindwave.h"
//HC05 (VCC)	- ARDUINO (5V)
//HC05 (GND)	- ARDUINO (GND)
//HC05 (RX)	- ARDUINO (11)
//HC05 (TX)	- ARDUINO (10)
//HC05 (EV)	- ARDUINO (09)
Mindwave mindwave;

void setup() {
  Serial.begin(115200);
  Serial.println("Start");
  Serial2.begin(MINDWAVE_BAUDRATE);
}

void onMindwaveBlink() {
 if (mindwave.blink() == 1) {
    Serial.println();
    Serial.println("Single Blink!");
    Serial.println();   
  }
  
  if (mindwave.blink() == 2) {
    Serial.println();
    Serial.println("Double Blink!");
    Serial.println();
  }
}

void onMindwaveData() {
  Serial.print("Quality: ");
  Serial.println(mindwave.quality());
  Serial.print("Attention: ");
  Serial.println(mindwave.attention());
  Serial.print("Meditation: ");
  Serial.println(mindwave.meditation());  
  Serial.println();
}

void loop() {
  //mindwave.update(Serial2, onMindwaveData);    // This works without blink detection 
  mindwave.update(Serial2, onMindwaveData, onMindwaveBlink); // This with blink detection. onMindwaveBlink is an optional parameter.
}