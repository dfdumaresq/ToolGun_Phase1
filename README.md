# Tool Gun - Phase 1

A battery-powered handheld device with LCD display and button controls, inspired by the iconic Tool Gun from Garry's Mod.

## Concept

This project is a real-world implementation of the Tool Gun concept from [Garry's Mod](https://gmod.facepunch.com) - a versatile physics manipulation device. While the original Tool Gun exists in a virtual sandbox environment, this hardware version brings the concept into reality with a portable Arduino-based device featuring real-time display and interactive controls.

## Overview

This is a portable Arduino-based device featuring a 20x4 LCD display, two-button navigation, and battery monitoring. The Tool Gun displays a welcome screen and real-time battery status with voltage, percentage, and visual bar graph indicators.

## Hardware

- **Microcontroller:** Arduino Nano (ATmega328P)
- **Display:** 20x4 LCD with I2C interface (address 0x27)
- **Power:** 1000mAh LiPo battery (3.7V)
- **Power Management:** MT3608 DC-DC boost converter (5V output, max 28V/5W)
- **Input:** 2x tactile push buttons (D2, D3)
- **Battery Monitoring:** Voltage sensing via A0
- **Power Control:** Physical SPST switch

## Features

- **Battery-Powered Operation:** ~8-9 hours runtime on 1000mAh LiPo
- **LCD Display System:**
  - Welcome/startup screen
  - Real-time battery monitoring (voltage, percentage, bar graph)
  - Low battery warnings (< 3.3V warning, < 3.1V critical)
- **Button Navigation:** Debounced button input for screen switching
- **Power Management:** Physical on/off switch with regulated 5V output

## Pin Configuration

```
LCD (I2C):
- SDA → A4
- SCL → A5
- VCC → 5V
- GND → GND

Buttons:
- Button 1 → D2 (INPUT_PULLUP)
- Button 2 → D3 (INPUT_PULLUP)

Battery Monitor:
- LiPo+ → A0 (voltage sensing)
```

## Power Architecture

```
LiPo Battery (3.7V)
    ↓
[Power Switch]
    ↓
MT3608 Boost Converter (→ 5.0V)
    ↓
Arduino Nano + LCD + Buttons
```

## Build Instructions

1. Install PlatformIO IDE extension in VSCode
2. Clone this repository
3. Open project in PlatformIO
4. Connect Arduino Nano via USB
5. Build and upload firmware

## Battery Specifications

- **Type:** Single-cell LiPo (1S)
- **Capacity:** 1000mAh
- **Voltage Range:** 3.0V (empty) to 4.2V (full)
- **Warning Threshold:** 3.3V
- **Critical Threshold:** 3.1V
- **Estimated Runtime:** 8-9 hours continuous use

## Dependencies

- Arduino Framework
- LiquidCrystal_I2C library (v1.1.4)

## Usage

1. Power on using the physical switch
2. Wait for boot sequence (2 seconds)
3. Press Button 1 or Button 2 to toggle between:
   - Welcome screen
   - Battery monitoring screen

## Future Enhancements (Phase 2+)

- Menu system for multiple tool modes
- Tool mode selection (Gravity Gun, Portal Gun, Physics Gun, etc.)
- LED visual feedback
- Sound effects/buzzer
- TP4056 charging circuit integration
- Custom enclosure design

## Credits

Inspired by the Tool Gun from Garry's Mod by Facepunch Studios.
https://gmod.facepunch.com

## License

MIT License