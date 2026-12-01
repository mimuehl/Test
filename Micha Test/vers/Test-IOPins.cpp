/*
 * Created by ArduinoGetStarted.com
 *
 * This example code is in the public domain
 *
 * Tutorial page: https://arduinogetstarted.com/tutorials/arduino-led-blink
 */
// Bibliothek einbinden 
#include <Arduino.h>

#include <WiFi.h>
#include <WebServer.h>
#include <TaskScheduler.h>
#include <EEPROM.h>

// PIN Assignments          Am Na NM  
#define punktStelle  16 // [ 1; 5;16] Dezimal Punkte
#define zehnerStelle  4 // [A1; 4; 4] Digit Zehner
#define einerStelle   2 // [A0; 3; 2] Digit Einer
#define TasterADD    32 // [A2;A2;32] Zähler +1
#define TasterDEC    33 // [A3;A3;33] Zähler -1
#define TasterOFF    27 // [--;A5;27] Zähler Reset

#define buzzerPin    26 // [--;A4;26] buzzer (sk 10)
#define xBuError LED_BUILTIN  // signal LED

// the setup function runs once when you press reset or power the board
// Arrays
byte segmente[16] = 
{ B01111110, // 0
  B00110000, // 1
  B01101101, // 2
  B01111001, // 3
  B00110011, // 4
  B01011011, // 5
  B01011111, // 6
  B01110000, // 7
  B01111111, // 8
  B01111011, // 9
  B01110111, // 10 A
  B00011111, // 11 B
  B01001110, // 12 C
  B00111101, // 13 D
  B01001111, // 14 E
  B01000111, // 15 F
};
byte pinArray[] = {23,22,21,19,18, 5,17}; // Array for Segments a-g [NMCUV3]
void setup()
{
  // Initialize:
  Serial.begin(115200);
  delay(500);  // Warten bis Serial bereit ist
  
  // Bootloader-Output überspringen
  Serial.println("\n\n\n");
  Serial.println("=====================================");
  Serial.println("IOPort:" + String(pinArray[1]));

  // IO MODES
  pinMode(xBuError, OUTPUT);
  // digitalWrite(xBuError, HIGH); // turn the LED ON (init start)
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // turn the buzzer OFF (init start)

  // Anzeige Ports setzen
  for(int i = 0; i < 7; i++)
  {
    pinMode(pinArray[i], OUTPUT);
    digitalWrite(pinArray[i], LOW);
  }
  pinMode(einerStelle, OUTPUT);
  pinMode(zehnerStelle, OUTPUT);
  pinMode(punktStelle, OUTPUT);

  // Set default values
  digitalWrite(einerStelle, LOW);
  digitalWrite(zehnerStelle, LOW);
  digitalWrite(punktStelle, LOW);

  pinMode(TasterADD, INPUT_PULLUP);
  pinMode(TasterDEC, INPUT_PULLUP);
  pinMode(TasterOFF, INPUT_PULLUP);
}

// the loop function runs over and over again forever
void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)
  // digitalWrite(einerStelle, HIGH);            // turn the LED on (HIGH is the voltage level)
  delay(1000);                      // wait for a second
  digitalWrite(LED_BUILTIN, LOW);   // turn the LED off by making the voltage LOW
  // digitalWrite(einerStelle, LOW);             // turn the LED off by making the voltage LOW
  delay(1000);                      // wait for a second
}