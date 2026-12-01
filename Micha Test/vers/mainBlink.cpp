// Bibliothek einbinden 
#include <Arduino.h>

int led = 13;
int PulsH = 1000;
int PulsL = 2000;
 
// ======>  SET UP AREA <=====
void setup()
{
  // Initialize:
  Serial.begin(115200);  // Serial
  
  pinMode(led, OUTPUT);
} 
 
void loop() 
{  
  digitalWrite(led, HIGH);   // turn the LED on (HIGH is the voltage level)
  Serial.println("LED ON");  // print on Serial Monitor
  delay(PulsH);              // wait for a second
  digitalWrite(led, LOW);    // turn the LED off by making the voltage LOW
  Serial.println("LED OFF"); // print on Serial Monitor
  delay(PulsL);              // wait for a second
  // bleibt leer, Pro­gramm wird nur ein­mal aus­ge­führt 
}