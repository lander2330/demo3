// Sketch: demo3.ino
// Version: 2025.11.12
// Author: Larry Anderson
//
// This ESP32 microcontroller program writes and reads microsd files.
//
// It uses the following 2 hardware components:
//
// 1. Microsd writer/reader and 32GB microsd memory card
//
// 2. Espressif Systems
//    ESP32-C6-DEVKITC-1-N8-Microcontroller

// include the serial peripheral interface library
#include "SPI.h"
#define CS 4      
#define SCK 5     
#define MOSI 6   
#define MISO 7   

// include the microsd library
#include "SD.h"

// define global variables
char ssidFile[] = "/ssid.txt";
char ssid[32+1] = "myssid";

char passwordFile[] = "/password.txt";
char password[63+1] = "mypassword";

char msg[100];

void setup()
    {
    // initialize the arduino ide serial monitor  
    Serial.begin(9600);
    while(!Serial)
      {
      delay(100);
      }      

    // initialize the serial peripheral interface
    SPI.begin(SCK, MISO, MOSI, CS);
    if (!SD.begin(CS))
      {
      Serial.println("SD.begin error");
      while (true)
        {
        // loop forever       
        }
      }   
    }

// write, read, and display contents of the ssid.txt and password.txt files every 10 seconds
void loop()
    {
    fileWrite(ssidFile,ssid);
    fileRead(ssidFile,ssid,sizeof(ssid)-1);
    Serial.println(ssid);    

    fileWrite(passwordFile,password);
    fileRead(passwordFile,password,sizeof(password)-1);
    Serial.println(password);

    delay(1000*10);
    }

// write a microsd file
void fileWrite(char * file, char * record)
  {
  File fileOut = SD.open(file, FILE_WRITE);
  if (fileOut)
    {  
    fileOut.print(record);
    fileOut.close();
    }
  else
    {
    sprintf(msg,"%s fileWrite error",file);  
    Serial.println(msg);   
    }  
  } 

// read a microsd file
void fileRead(char * file, char * record, int size)
  {
  int bytesDelivered = 0; 
  if (SD.exists(file))
    {
    File fileIn = SD.open(file, FILE_READ);
    if (fileIn)
      {
      while (fileIn.available())
        {   
        bytesDelivered = fileIn.readBytes(record, size);
        record[bytesDelivered] = '\0';
        } 
      fileIn.close(); 
      }
    }
  else
    {
    sprintf(msg,"%s fileRead error",file);  
    Serial.println(msg);  
    }  
  }

// show my software development environment
// Microsoft Windows 10 
// Arduino IDE 2.3.6
// Board: ESP32C6 Dev Module (specifically Espressif Systems ESP32-C6-DEVKITC-1-N8 Microcontroller)
// Flash Size: 8MB(64Mb)
// Partition Scheme: 8M with spiffs (3MB APP/1.5MB SPIFFS)
// Using library SPI at version 3.3.0 in folder: C:\Users\larry\AppData\Local\Arduino15\packages\esp32\hardware\esp32\3.3.0-alpha1\libraries\SPI 
// Using library SD at version 3.3.0 in folder: C:\Users\larry\AppData\Local\Arduino15\packages\esp32\hardware\esp32\3.3.0-alpha1\libraries\SD 
// Using library FS at version 3.3.0 in folder: C:\Users\larry\AppData\Local\Arduino15\packages\esp32\hardware\esp32\3.3.0-alpha1\libraries\FS 

  