#include <Arduino.h>

#define BUTTON 15

volatile int16_t counter = 0;

int16_t last_printed_counter = 0;

void IRAM_ATTR reaction() {
  counter++; 
}

void setup() {
  
  pinMode(BUTTON, INPUT_PULLDOWN); 
  Serial.begin(115200);
  
  delay(100);
  Serial.println("System Ready. Waiting for bounces...");
  
  attachInterrupt(digitalPinToInterrupt(BUTTON), reaction, RISING);
}

void loop() {
 
  if (counter != last_printed_counter) {
    Serial.print("Falling edges (bounces) caught: ");
    Serial.println(counter);
    last_printed_counter = counter;
  }
  
  delay(10);
}