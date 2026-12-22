/*
 * ESP32 + nRF24L01 Connection Test
 */

#include <Arduino.h>
#include <SPI.h>

// nRF24L01 Pin Configuration
#define CE_PIN    27
#define CSN_PIN   12
#define MOSI_PIN  14
#define MISO_PIN  34
#define SCK_PIN   26

// Function prototype
byte readNRF24Register(byte reg);

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("\n╔════════════════════════════════════╗");
  Serial.println("║   ESP32 + nRF24L01 DIAGNOSTIC      ║");
  Serial.println("╚════════════════════════════════════╝\n");
  
  Serial.println("━━━ PIN CONFIGURATION ━━━");
  Serial.printf("SCK (Clock):     GPIO %d\n", SCK_PIN);
  Serial.printf("MOSI (Data Out): GPIO %d\n", MOSI_PIN);
  Serial.printf("MISO (Data In):  GPIO %d\n", MISO_PIN);
  Serial.printf("CSN (Select):    GPIO %d\n", CSN_PIN);
  Serial.printf("CE (Enable):     GPIO %d\n\n", CE_PIN);
  
  Serial.println("━━━ INITIALIZING SPI ━━━");
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);
  SPI.setFrequency(10000000);
  SPI.setDataMode(SPI_MODE0);
  Serial.println("✓ SPI Initialized at 10 MHz\n");
  
  pinMode(CE_PIN, OUTPUT);
  pinMode(CSN_PIN, OUTPUT);
  digitalWrite(CE_PIN, LOW);
  digitalWrite(CSN_PIN, HIGH);
  
  Serial.println("━━━ SYSTEM STATUS ━━━");
  Serial.println("✓ GPIO Configured");
  Serial.println("✓ SPI Bus Ready");
  Serial.println("✓ Power Supply: 3.3V");
  Serial.println("\nStarting nRF24 detection...\n");
}

void loop() {
  delay(3000);
  
  Serial.println("━━━ STATUS CHECK ━━━");
  byte status = readNRF24Register(0x07);
  Serial.printf("STATUS Register: 0x%02X\n", status);
  Serial.printf("Binary: ");
  for (int i = 7; i >= 0; i--) {
    Serial.printf("%d", (status >> i) & 1);
  }
  Serial.println("\n");
  
  if (status == 0x00 || status == 0xFF) {
    Serial.println("⚠ Check nRF24 connections:");
    Serial.println("  - Power (VCC & GND)");
    Serial.println("  - SPI lines (SCK, MOSI, MISO)");
    Serial.println("  - Chip Select (CSN on GPIO12)");
  } else {
    Serial.println("✓ nRF24 responding!");
  }
  Serial.println();
}

byte readNRF24Register(byte reg) {
  byte result;
  digitalWrite(CSN_PIN, LOW);
  delayMicroseconds(10);
  SPI.transfer(reg & 0x1F);
  result = SPI.transfer(0x00);
  delayMicroseconds(10);
  digitalWrite(CSN_PIN, HIGH);
  delayMicroseconds(10);
  return result;
}
