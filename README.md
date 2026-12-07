# LPG Monitoring System

An IoT-based LPG cylinder monitor built with an ESP32. It measures the cylinder's weight with a load cell, calculates the remaining gas percentage, shows it on an OLED display, and sends it live to the Blynk mobile app. A low-gas notification is sent when the level falls below 15%.

## Working
A load cell and HX711 measure the weight. An IR sensor detects whether the cylinder is placed on the platform. The ESP32 converts the reading into grams, calculates the gas percentage and sets the status (FULL, HALF, LOW or EMPTY). The result is shown on the OLED and sent over Wi-Fi to the Blynk cloud.

## Components
- ESP32 Dev Module
- 5 kg load cell with HX711 module
- IR obstacle sensor
- 0.96" I2C OLED display (SSD1306)
- Blynk IoT app

## Libraries
Blynk, Adafruit GFX, Adafruit SSD1306, HX711 (Bogdan Necula)

## Note
This is a prototype. A standard weight stands in for the gas cylinder.
