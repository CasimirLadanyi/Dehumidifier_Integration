// This is a Arudino project to make a dehumidifier using a relay switch, two DHT22 sensors, a RTC module, and a micro SD card adapter. The project will read the temperature and humidity data from the DHT22 sensors, log the data to the micro SD card with timestamps from the RTC module, and control the relay switch to turn on/off the dehumidifier based on the humidity levels.

// Component -> Arduino Nano Pin:
// RTC HW-111 (12C):
// VCC → 5V
// GND → GND
// SDA → A4
// SCL → A5

// Micro SD Adapter:
// VCC → 5V
// GND → GND
// MOSI → D11
// MISO → D12
// SCK → D13
// CS → D10

// Relay Switch:
// VCC → 5V
// GND → GND
// IN → D7

// DHT22 Sensor 1:
// VCC → 5V
// GND → GND
// Data → D2

// DHT22 Sensor 2:
// VCC → 5V
// GND → GND
// Data → D3

// The objective for now is to test each component individually to ensure they are working correctly before integrating them together in the final project. This will involve writing separate code for each component to read data from the DHT22 sensors, log data to the micro SD card, and control the relay switch based on humidity levels. Once each component is tested and verified, we can then combine the code to create the complete dehumidifier system.


#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <RTClib.h>

const int chipSelect = 10; // CS pin for SD card
RTC_DS1307 rtc; // Create RTC object (works for DS1307 and similar modules)

void setup() {
  Serial.begin(9600);
  // while (!Serial) {
  //   ; // Wait for serial port to connect. Needed for native USB
  // }
  delay(2000); // Give time for serial monitor to connect
  
  Serial.println("=== Component Testing ===");
  Serial.println();
  
  // ===== TEST RTC MODULE =====
  Serial.println("--- RTC Module Test ---");
  Serial.print("Initializing RTC...");
  
  if (!rtc.begin()) {
    Serial.println("FAILED!");
    Serial.println("Possible issues:");
    Serial.println("- Check wiring (SDA→A4, SCL→A5)");
    Serial.println("- Check power connections (VCC→5V, GND→GND)");
    Serial.println("- Check if RTC module is functioning");
    while (1); // Stop here
  }
  Serial.println("SUCCESS!");
  
  // Check if RTC needs to be set or has invalid data
  DateTime now = rtc.now();
  
  // Check if date is valid (year should be reasonable)
  if (!rtc.isrunning() || now.year() < 2020 || now.year() > 2100) {
    Serial.println("RTC has invalid data! Setting time to compile time...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    now = rtc.now(); // Read again after setting
  } else {
    Serial.println("RTC is running!");
  }
  
  // Display current time
  Serial.println();
  Serial.println("Current RTC Time:");
  Serial.print("  Date: ");
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.println(now.day(), DEC);
  Serial.print("  Time: ");
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.println(now.second(), DEC);
  Serial.println();
  
  // ===== TEST SD CARD =====
  Serial.println("--- SD Card Test ---");
  Serial.print("Initializing SD card...");
  
  if (!SD.begin(chipSelect)) {
    Serial.println("FAILED!");
    Serial.println("Possible issues:");
    Serial.println("- Check wiring (MOSI→D11, MISO→D12, SCK→D13, CS→D10)");
    Serial.println("- Check if SD card is inserted properly");
    Serial.println("- Check if SD card is formatted (FAT16/FAT32)");
    Serial.println("- Check power connections");
    while (1); // Stop here
  }
  Serial.println("SUCCESS!");
  
  delay(100); // Small delay after SD card initialization
  
  // Test writing to SD card with timestamp
  Serial.println();
  Serial.print("Creating test file with timestamp...");
  
  // First delete old file if it exists
  if (SD.exists("test.txt")) {
    SD.remove("test.txt");
  }
  
  File testFile = SD.open("test.txt", FILE_WRITE);
  
  if (testFile) {
    Serial.println("SUCCESS!");
    Serial.print("Writing timestamped data...");
    
    now = rtc.now(); // Get current time
    testFile.println("Arduino Nano Component Test");
    testFile.print("Timestamp: ");
    testFile.print(now.year(), DEC);
    testFile.print('/');
    testFile.print(now.month(), DEC);
    testFile.print('/');
    testFile.print(now.day(), DEC);
    testFile.print(" ");
    testFile.print(now.hour(), DEC);
    testFile.print(':');
    testFile.print(now.minute(), DEC);
    testFile.print(':');
    testFile.println(now.second(), DEC);
    testFile.println("RTC: Working");
    testFile.println("SD Card: Working");
    testFile.close();
    Serial.println("SUCCESS!");
  } else {
    Serial.println("FAILED!");
    Serial.println("Possible issues:");
    Serial.println("- SD card is write-protected (check physical switch)");
    Serial.println("- SD card is full");
    Serial.println("- SD card may need reformatting (use FAT32)");
    Serial.println();
    Serial.println("Trying to read root directory...");
    File root = SD.open("/");
    if (root) {
      Serial.println("Can read SD card. Write protection issue likely.");
      root.close();
    } else {
      Serial.println("Cannot read SD card at all.");
    }
    while (1); // Stop here
  }
  
  // Test reading from SD card
  Serial.println();
  Serial.print("Reading test file...");
  testFile = SD.open("test.txt", FILE_READ);
  
  if (testFile) {
    Serial.println("SUCCESS!");
    Serial.println();
    Serial.println("--- File Contents ---");
    while (testFile.available()) {
      Serial.write(testFile.read());
    }
    Serial.println("--- End of File ---");
    testFile.close();
  } else {
    Serial.println("FAILED to read file!");
  }
  
  Serial.println();
  Serial.println("=== All Tests Complete ===");
  Serial.println("RTC: Working");
  Serial.println("SD Card: Working");
  Serial.println();
  Serial.println("Now showing live timestamps every second...");
}

void loop() {
  // Display live timestamp every second
  DateTime now = rtc.now();
  
  Serial.print("Current Time: ");
  Serial.print(now.year(), DEC);
  Serial.print('/');
  if (now.month() < 10) Serial.print('0');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  if (now.day() < 10) Serial.print('0');
  Serial.print(now.day(), DEC);
  Serial.print(" ");
  if (now.hour() < 10) Serial.print('0');
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  if (now.minute() < 10) Serial.print('0');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  if (now.second() < 10) Serial.print('0');
  Serial.println(now.second(), DEC);
  
  delay(1000); // Update every second
}
