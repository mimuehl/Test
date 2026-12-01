#define Version "0.5.x" // (Test = 9.8.x ==> 9.8.8)
#define startEEPROM   1 // [  1] start of EEPROM (1 for sign check)
#define laengEEPROM  48	// [ 48] laenght of the EEPROM
#define resetEEPROM 255 // [255] reset value of EEPROM cells

// Bibliothek einbinden 
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <TaskScheduler.h>
#include <EEPROM.h>
  
int  checkEEPROM(int start, int length); // Function to check values in EEPROM
void progEEPROM(int adr, int valueS);    // Function to set values in EEPROM
void clearEEPROM(int start, int length); // Function to clear EEPROM
// Integer Wert (1-99)
int currentValue = 1;
int eepromValAdr = startEEPROM; // Adresswert für currentValue im EEPROM

String inStr = "";      // a string to hold incoming data
String IDENT = "";      // identifier for remote access control
 
// ======>  SET UP AREA <=====
void setup()
{
  // Initialize:
  Serial.begin(115200);  // Serial
  inStr.reserve(40);    // reserve for instr serial input
  IDENT.reserve(5);     // reserve for IDENT serial output
  EEPROM.begin(laengEEPROM);
  // Check EEPROM for values
  if (checkEEPROM(startEEPROM, laengEEPROM) != 1) clearEEPROM(startEEPROM, laengEEPROM);
  if (eepromValAdr < 0) progEEPROM(abs(eepromValAdr), currentValue); // set currentValue to value in EEPROM if found
}
// Setup End -----------------------------------

// FUNCTIONS ------------------------------------
int getNum(String strNum) // Check if realy numbers
{
  strNum.trim();
  for (byte i = 0; i < strNum.length(); i++)
  {
    if (!isDigit(strNum[i])) 
    {
      Serial.println(String(IDENT) + ";?;" + inStr + ";Num?;" + strNum);
      return 0;
    }
  }
  return strNum.toInt();
}

// Function: Check values not resetEEPROM and his position EEPROM
int checkEEPROM (int sta = startEEPROM, int lae = laengEEPROM)
{
  eepromValAdr = sta * -1;  //set to negative value to check if any value is found
  byte countValues = 0;
  for (int adr = sta; adr < lae; adr++)
  {
    byte value = EEPROM.read(adr);
    Serial.println("EEValue:" + String(value) + ";Adr " + String(adr));
    if (value !=resetEEPROM)
    {
      countValues++;
      eepromValAdr = adr;
      currentValue = value;
    }  
  }
  Serial.println("EEPROM Value: " + String(currentValue) + " Adr: " + String(eepromValAdr) + " Count values: " + String(countValues));
  return countValues;
} 

// Function: Set value in EEPROM, if value is the same, do nothing, if value is different, set to resetEEPROM and write new value to next position
void progEEPROM (int adr, int valueS)
{
  byte valueI = EEPROM.read(adr);
  if (valueI == valueS)  return;  //same value, same place
  if (valueI == resetEEPROM)
  {
    EEPROM.write(adr, valueS);
  }
  else
  {
    EEPROM.write(adr, resetEEPROM);
    adr++;
    if (adr > laengEEPROM) adr = startEEPROM;
    EEPROM.write(adr, valueS);
    delay(5);
    eepromValAdr = adr;
  }
  EEPROM.commit();
}

// Function: Set value in the whole EEPROM to 0
void clearEEPROM (int sta = startEEPROM, int lae = laengEEPROM)
{
  for (int adr = sta; adr < lae; adr++)
  {
    EEPROM.write(adr, resetEEPROM);
  }
  EEPROM.commit();
}

void BuzzerOff()  // switch buzzer off
{
  // tBU.setCallback(&BuzzerOn);
}

void BuzzerOn()   // switch buzzer on
{
  // tBU.setCallback(&BuzzerOff);
}
// End Funktions --------------------------------

// Funktions Serial Input (Event) ---------------
void evalSerialData()
{
  inStr.toUpperCase();
  if (inStr.startsWith("SETC") && inStr.length() >= 5 && inStr.length() < 7) 
  {
    int value = getNum(inStr.substring(4));
    if (value > 0 && value < 100) 
    {
      // digitalWrite(punktStelle, HIGH);
      currentValue = value;
      progEEPROM(eepromValAdr, currentValue); // save value in EEPROM
      checkEEPROM(startEEPROM, laengEEPROM);
    }
  }
  else
  {
    Serial.println(String(IDENT) + ";cmd?;" + inStr);
  }
  inStr = "";
}
// End Funktions Serial Input -------------------

// PROGRAM LOOP AREA ----------------------------
void loop()
{
  // bleibt leer, Pro­gramm wird nur ein­mal aus­ge­führt 
  if (Serial.available() > 0)
  {
    char inChar = (char)Serial.read();
    if (inChar == '\x0d')
    {
      evalSerialData();
      inStr = "";
    }
    else if (inChar != '\x0a')
    {
      inStr += inChar;
    }
  }
}