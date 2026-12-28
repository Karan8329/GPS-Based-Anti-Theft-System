/*
  PROJECT: GPS-Based Anti-Theft Security System
           for Agricultural Pumps

  Board: Arduino UNO (ATmega328P)
  GPS: NEO-6M
  GSM: SIM7600 4G LTE
  Vibration Sensor: SW-420
  Current Sensor: ACS712 (20A)
  Buzzer: Active buzzer

  Code preparation date: 28 December 2026
*/

#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include <math.h>

// ---------------- PIN CONFIGURATION ----------------

// GPS connections
// GPS TX -> Arduino pin 4
// GPS RX -> Arduino pin 3
SoftwareSerial gpsSerial(4, 3);

// GSM connections
// SIM7600 TX -> Arduino pin 7
// SIM7600 RX -> Arduino pin 8
SoftwareSerial gsmSerial(7, 8);

// Sensors
const int vibrationPin = 2;
const int currentPin = A0;
const int buzzerPin = 5;

// ---------------- PROJECT SETTINGS ----------------

const char phoneNumber[] = "+918329646802";

// SW-420 modules commonly need polarity testing.
// Change LOW to HIGH if your module behaves oppositely.
const int vibrationActiveState = LOW;

// ACS712 20A sensitivity = 100mV per Ampere
const float sensorSensitivity = 0.100;

// Arduino UNO ADC reference voltage
const float referenceVoltage = 5.0;

// Alert cooldown
const unsigned long alertInterval = 60000;

// GPS wait time before sending an alert
const unsigned long gpsWaitTime = 10000;

// ---------------- VARIABLES ----------------

TinyGPSPlus gps;

float zeroCurrentVoltage = 2.5;
float pumpCurrent = 0.0;

unsigned long lastAlertTime = 0;

bool alertSent = false;

// ---------------- CURRENT MEASUREMENT ----------------

void calibrateCurrentSensor() {
  long total = 0;

  // Keep the pump OFF during calibration.
  for (int i = 0; i < 500; i++) {
    total += analogRead(currentPin);
    delay(2);
  }

  float averageReading = total / 500.0;

  zeroCurrentVoltage =
    averageReading * referenceVoltage / 1023.0;
}

float readPumpCurrent() {
  const int samples = 500;

  float sumSquares = 0;

  for (int i = 0; i < samples; i++) {
    float voltage =
      analogRead(currentPin) * referenceVoltage / 1023.0;

    float current =
      (voltage - zeroCurrentVoltage) / sensorSensitivity;

    sumSquares += current * current;

    // Continue collecting GPS data during sampling
    while (gpsSerial.available()) {
      gps.encode(gpsSerial.read());
    }

    delayMicroseconds(200);
  }

  float rmsCurrent = sqrt(sumSquares / samples);

  return rmsCurrent;
}

// ---------------- GPS DATA ----------------

String getGPSLocation() {
  unsigned long startTime = millis();

  while (millis() - startTime < gpsWaitTime) {
    while (gpsSerial.available()) {
      gps.encode(gpsSerial.read());
    }

    if (gps.location.isValid() &&
        gps.location.age() < 5000) {

      String latitude =
        String(gps.location.lat(), 6);

      String longitude =
        String(gps.location.lng(), 6);

      return "https://maps.google.com/?q=" +
             latitude + "," + longitude;
    }
  }

  return "GPS location not available";
}

// ---------------- GSM INITIALIZATION ----------------

void initializeGSM() {
  gsmSerial.listen();

  gsmSerial.println("AT");
  delay(1000);

  gsmSerial.println("ATE0");
  delay(500);

  gsmSerial.println("AT+CMGF=1");
  delay(500);

  gsmSerial.println("AT+CSCS=\"GSM\"");
  delay(500);
}

// ---------------- SEND SMS ALERT ----------------

void sendSMS(String message) {
  gsmSerial.listen();

  gsmSerial.println("AT+CMGF=1");
  delay(500);

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(phoneNumber);
  gsmSerial.println("\"");

  delay(1000);

  gsmSerial.print(message);

  delay(500);

  gsmSerial.write(26);  // CTRL+Z to send SMS

  delay(5000);
}

// ---------------- THEFT ALERT ----------------

void sendTheftAlert() {
  digitalWrite(buzzerPin, HIGH);

  String location = getGPSLocation();

  pumpCurrent = readPumpCurrent();

  String message =
    "ALERT! Possible agricultural pump theft or tampering detected.\n";

  message += "Vibration detected.\n";

  message += "Pump Current: ";
  message += String(pumpCurrent, 2);
  message += " A\n";

  message += "Location: ";
  message += location;

  sendSMS(message);

  digitalWrite(buzzerPin, LOW);

  lastAlertTime = millis();
  alertSent = true;
}

// ---------------- SETUP ----------------

void setup() {
  pinMode(vibrationPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);

  Serial.begin(9600);

  // Confirm your module's configured baud rate.
  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  delay(2000);

  calibrateCurrentSensor();

  initializeGSM();

  Serial.println("GPS Anti-Theft System Started");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Continuously read GPS data
  gpsSerial.listen();

  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  int vibrationStatus = digitalRead(vibrationPin);

  // Vibration is the theft-alert trigger.
  // Current is measured and included in the SMS.
  if (vibrationStatus == vibrationActiveState) {

    if (!alertSent ||
        millis() - lastAlertTime >= alertInterval) {

      Serial.println("Vibration detected!");

      sendTheftAlert();
    }
  } else {
    alertSent = false;
  }

  delay(20);
}
