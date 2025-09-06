#include <Wire.h>
#include <RTClib.h>
#include <SD.h>
#include <LiquidCrystal_I2C.h>

// Define constants for pin connections
const int ldrPin1 = A0;
const int ldrPin2 = A1;
const int ldrPin3 = A2;
const int muxPin = A3; // Multiplexer connected to A3
const int relayPin1 = 2;
const int relayPin2 = 3;
const int relayPin3 = 4;
const int relayPin4 = 5;
const int muxS0 = 8; // Multiplexer control pin S0
const int muxS1 = 9; // Multiplexer control pin S1
const int muxS2 = 10; // Multiplexer control pin S2
const int SD_CS = 7; // SD card chip select pin

const unsigned long relayInterval = 3000; // Relay time in milliseconds
const unsigned long displayUpdateInterval = 5000; // LCD update interval in milliseconds

const int threshold = 650; // Universal threshold value

int sensorValue1 = 0;
int sensorValue2 = 0;
int sensorValue3 = 0;
int sensorValue4 = 0;

DS1307 RTC;
LiquidCrystal_I2C lcd(0x27, 20, 4);

unsigned long lastRelayUpdate = 0;
unsigned long lastDisplayUpdate = 0;

// Function prototypes
void readSensors();
void controlRelays();
void activateRelay(int relayPin);
void deactivateAllRelays();
void updateDisplay();
void setRTCDateTime(int year, int month, int day, int hour, int minute, int second);
float readVoltage();
float readCurrent();
int readMux(int channel);

void setup() {
  // Pin setup
  pinMode(ldrPin1, INPUT);
  pinMode(ldrPin2, INPUT);
  pinMode(ldrPin3, INPUT);
  pinMode(muxPin, INPUT);
  pinMode(relayPin1, OUTPUT);
  pinMode(relayPin2, OUTPUT);
  pinMode(relayPin3, OUTPUT);
  pinMode(relayPin4, OUTPUT);
  pinMode(muxS0, OUTPUT);
  pinMode(muxS1, OUTPUT);
  pinMode(muxS2, OUTPUT);

  // LCD setup
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Solar Tracking System");
  delay(2000);
  lcd.clear();

  // RTC setup
  Wire.begin();
  if (!RTC.begin()) {
    lcd.setCursor(0, 1);
    lcd.print("RTC failed");
    Serial.println("RTC initialization failed.");
    while (1); // Halt if RTC fails
  }

    if (!SD.begin(SD_CS)) {
    lcd.setCursor(0, 1); // Set LCD cursor to position (0,1)
    lcd.print("SD card failed"); // Print error message on LCD
    while (1); // Stop if SD card initialization fails
  } else {
    lcd.setCursor(0, 1); // Set LCD cursor to position (0,1)
    lcd.print("SD card ready"); // Print success message on LCD
  }

  // Check if RTC is running
  DateTime now = RTC.now();
  if (now.year() < 2000) {
    lcd.setCursor(0, 1);
    lcd.print("RTC lost power");
    Serial.println("RTC lost power.");
    while (1); // Halt if RTC has lost power
  } else {
    Serial.println("RTC initialized successfully.");
    // Set RTC time manually if needed
    //setRTCDateTime(2024, 8, 9, 5, 45, 0); // Set to August 7, 2024, 12:00:00
  }

  Serial.begin(9600);
}

void loop() {
  unsigned long currentMillis = millis(); // Get the current time

  // Read sensors and switch
  readSensors();

  // Control relays based on sensor values
  if (currentMillis - lastRelayUpdate >= relayInterval) {
    controlRelays();
    lastRelayUpdate = currentMillis;
  }

  // Update LCD display
  if (currentMillis - lastDisplayUpdate >= displayUpdateInterval) {
    updateDisplay();
    lastDisplayUpdate = currentMillis;
  }

  
  Log data to SD card
  logData();

  delay(100); // Short delay to avoid rapid loop iterations
}

void readSensors() {
  sensorValue1 = analogRead(ldrPin1);
  sensorValue2 = analogRead(ldrPin2);
  sensorValue3 = analogRead(ldrPin3);
  sensorValue4 = readMux(0); // Read LDR4 from multiplexer channel 0
}

void controlRelays() {
  
    if (sensorValue1 > sensorValue2 && sensorValue1 > sensorValue3 && sensorValue1 > sensorValue4 && sensorValue1 > threshold) {
      activateRelay(relayPin1);
    } else if (sensorValue2 > sensorValue1 && sensorValue2 > sensorValue3 && sensorValue2 > sensorValue4 && sensorValue2 > threshold) {
      activateRelay(relayPin2);
    } else if (sensorValue3 > sensorValue1 && sensorValue3 > sensorValue2 && sensorValue3 > sensorValue4 && sensorValue3 > threshold) {
      activateRelay(relayPin3);
    } else if (sensorValue4 > sensorValue1 && sensorValue4 > sensorValue2 && sensorValue4 > sensorValue3 && sensorValue4 > threshold) {
      activateRelay(relayPin4);
    } else {
      deactivateAllRelays();
    }
  }

void activateRelay(int relayPin) {
  digitalWrite(relayPin, HIGH);
}

void deactivateAllRelays() {
  digitalWrite(relayPin1, LOW);
  digitalWrite(relayPin2, LOW);
  digitalWrite(relayPin3, LOW);
  digitalWrite(relayPin4, LOW);
}

void logData() {
  DateTime now = RTC.now();
  dataFile = SD.open("datalog.txt", FILE_WRITE);
  if (dataFile) {
    dataFile.print("Time: ");
    dataFile.print(now.hour());
    dataFile.print(":");
    dataFile.print(now.minute());
    dataFile.print(":");
    dataFile.print(now.second());
    dataFile.print(", LDR1: ");
    dataFile.print(sensorValue1);
    dataFile.print(", LDR2: ");
    dataFile.print(sensorValue2);
    dataFile.print(", LDR3: ");
    dataFile.print(sensorValue3);
    dataFile.print(", LDR4: ");
    dataFile.print(sensorValue4);

    float voltage = readVoltage();
    float current = readCurrent();
    float power = voltage * current;

    dataFile.print(", Voltage: ");
    dataFile.print(voltage, 2);
    dataFile.print(", Current: ");
    dataFile.print(current, 2);
    dataFile.print(", Power: ");
    dataFile.println(power, 2); // Format to 2 decimal places
    dataFile.close();
  } else {
    Serial.println("Error opening datalog.txt");
  }
}

void updateDisplay() {
  DateTime now = RTC.now(); // Get the current date and time

  lcd.init();
  lcd.backlight();
  lcd.clear();

  // Update the first row: Time, N, S
  lcd.setCursor(0, 0); // Start at the first row, first column
  char timeString[9];
  sprintf(timeString, "%02d:%2d", now.hour(), now.minute());
  lcd.print("T:");
  lcd.print(timeString);
  lcd.print(now.hour());   // Display the hour
  lcd.print(":");
  lcd.print(now.minute()); // Display the minute
  

  lcd.setCursor(8, 0); // Move cursor to column 8
  Serial.print("N:");
  Serial.print(sensorValue1); // Display the value of LDR 1

  lcd.setCursor(14, 0); // Move cursor to column 14
  lcd.print("S:"); // Display label S
  lcd.print(sensorValue2); // Display the value of LDR 2

  // Update the second row: E, W, V, C, P
  lcd.setCursor(0, 1); // Start at the first column of the second row
  lcd.print(sensorValue2);

  lcd.setCursor(4, 1);
  lcd.print("E:");
  lcd.print(sensorValue3); // Display the value of LDR 3

  lcd.setCursor(8, 1); // Move cursor to column 6
  lcd.print("W:");
  lcd.print(sensorValue4); // Display the value of LDR 48

  float voltage = readVoltage();
  float current = readCurrent();
  float power = voltage * current;

  lcd.setCursor(7, 0); // Move cursor to column 11
  lcd.print("V:");
  lcd.print(voltage, 2); // Display the voltage

  lcd.setCursor(0, 1); // Move to the third row
  lcd.print("C:");
  lcd.print(current, 2); // Display the current

  lcd.setCursor(7, 1); // Move to the fourth row
  lcd.print("P:");
  lcd.print(power, 2); // Display the power
}

void setRTCDateTime(int year, int month, int day, int hour, int minute, int second) {
  DateTime dt(year, month, day, hour, minute, second);
  RTC.adjust(dt); // Set the RTC to the specified date and time
}

float readVoltage() {
  int sensorValue = readMux(1); // Read voltage sensor from multiplexer channel 1
  float voltage = sensorValue * (25.0 / 1023.0); // Scale reading to actual voltage (0-25V range)
  return voltage;
}

float readCurrent() {
  int sensorValue = readMux(2); // Read current sensor from multiplexer channel 2
  // Convert the analog reading to current (ACS712 5A example)
  float current = (sensorValue - 512) * (5.0 / 1023.0) / 0.100; // Adjust sensitivity (0.185 V/A) for your specific ACS712 model
  return current;
}

int readMux(int channel) {
  // Set the multiplexer channel
  digitalWrite(muxS0, bitRead(channel, 0));
  digitalWrite(muxS1, bitRead(channel, 1));
  digitalWrite(muxS2, bitRead(channel, 2));

  // Read the value from the multiplexer
  return analogRead(muxPin);
}
