# CanSat nRF24 Link Test

ESP32 + nRF24L01 wiring and SPI diagnostic, written as the first bring-up step for a CanSat radio telemetry link.

It sets up the SPI bus on custom pins, reads the nRF24L01 STATUS register (0x07) and prints it over serial in hex and binary. A value of 0x00 or 0xFF means the module is not answering, and the sketch lists what to check (power, SPI lines, chip select).

## Hardware

| nRF24L01 | ESP32 GPIO |
|----------|------------|
| CE       | 27 |
| CSN      | 12 |
| SCK      | 26 |
| MOSI     | 14 |
| MISO     | 34 |
| VCC      | 3.3V |
| GND      | GND |

## Build

PlatformIO, board `esp32dev`, Arduino framework, RF24 library.

```
pio run -t upload
pio device monitor -b 115200
```
