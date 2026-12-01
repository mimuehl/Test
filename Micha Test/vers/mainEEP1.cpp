#define startEEPROM   1 // [  1] start of EEPROM (1 for sign check)
#define laengEEPROM  48	// [ 48] laenght of the EEPROM
#define resetEEPROM 255 // [255] reset value of EEPROM cells

// Bibliothek einbinden 
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <TaskScheduler.h>
#include <EEPROM.h>
 
byte Zufallszahl; 
byte MaxWuerfeln = 5; 
long Minimum = 1; 
long Maximum = 7; 
 
// ======>  SET UP AREA <=====
void setup()
{
  // Initialize:
  Serial.begin(115200);  // Serial
  
  EEPROM.begin(laengEEPROM);
  // Zufallsgenerator starten   
  randomSeed(analogRead(A0)); 
 
  // Zufallszahlen schreiben   
  Serial.println("Zufallszahlen schreiben"); 
  for (byte i = 0; i < MaxWuerfeln; i++)   
  { 
    Zufallszahl = random(Minimum, Maximum); 
    Serial.println("Adr: " + String(i) + " Wert: " + String(Zufallszahl));
    EEPROM.write(i, Zufallszahl);  
  } 
  EEPROM.commit();

  // Zufallszahlen lesen 
  Serial.println("Zufallszahlen lesen"); 
  for (byte i = 0; i < laengEEPROM; i++) 
  { 
    Serial.println("Adr: " + String(i) + " Wert: " + String(EEPROM.read(i)));
  } 
} 
 
void loop() 
{  
  // bleibt leer, Pro­gramm wird nur ein­mal aus­ge­führt 
}