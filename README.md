# Dehumidifier Integration

An Arduino Nano project for building a humidity-controlled dehumidifier. The system reads two DHT22 sensors, switches the dehumidifier through a relay based on the humidity, and logs timestamped readings to a micro SD card.

## Status
**Work in progress.** Components are being tested individually before they are combined.


## Hardware

- Arduino Nano (ATmega328)
- RTC module HW-111 (I²C, driven as a DS1307)
- Micro SD card adapter and a FAT16/FAT32-formatted card
- Relay module (for later)
- 2 × DHT22 sensors (for later)

## Wiring

Connect each module's VCC to **5V** and GND to **GND**.

| Module | Module pin → Nano pin |
| --- | --- |
| RTC | SDA → A4, SCL → A5 |
| SD adapter | MOSI → D11, MISO → D12, SCK → D13, CS → D10 |
| Relay | IN → D7 |
| DHT22 sensor 1 | Data → D2 |
| DHT22 sensor 2 | Data → D3 |


## Getting started

You need [PlatformIO](https://platformio.org/), either the CLI or the VS Code extension. The libraries (`SD` and Adafruit `RTClib`) are listed in `platformio.ini` and installed automatically.

```bash
git clone https://github.com/CasimirLadanyi/Dehumidifier_Integration.git
cd Dehumidifier_Integration
pio run --target upload
pio device monitor --baud 9600
```

## Project layout

```text
src/main.cpp      Component test program and wiring notes
platformio.ini    Board, framework and library settings
include/, lib/    Project headers and private libraries (placeholders)
test/             PlatformIO tests (placeholder)
```
