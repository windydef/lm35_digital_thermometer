# LM35 Digital Thermometer — Arduino + Delphi

Final project for a temperature-detection system using an **LM35** analog temperature sensor, an **op-amp signal-conditioning stage**, an **Arduino Uno** for acquisition, and a **Delphi** desktop application for display on a PC (alongside a 16×2 LCD).

## System overview

```
LM35 sensor → Op-Amp (LM741, level-shift + gain) → Arduino Uno (ADC, serial)
                                                         ├──→ 16×2 LCD
                                                         └──→ PC (serial) → Delphi GUI
```

The LM35 outputs a small analog voltage proportional to temperature. Because that voltage is too low and offset-shifted for the desired Arduino input range, an LM741 op-amp conditions it (level shift + amplification) so the temperature band of interest maps onto the Arduino's 0–5 V ADC range. The Arduino reads the analog value, converts it to a temperature, drives a local LCD, and streams the reading over serial to a Delphi application on a PC.

## Hardware

### Components
Voltage regulator (±9 V rails), resistors, capacitors, potentiometer, LM741 op-amp, LM35 sensor, 16×2 LCD, Arduino Uno.

### LM35 sensor
- Converts temperature to a voltage with a **linear** characteristic.
- Range: −55°C to +150°C *(see note)*.
- Supply (bias) voltage per datasheet: **+4 V to +30 V**; supplying outside this range can damage the sensor.
- Transfer function: **10 mV/°C**, i.e. `Vout = T × 0.01 V`.

### Arduino Uno specs (as listed in the report)
| Spec | Value |
|---|---|
| Microcontroller | ATmega328 |
| Operating voltage | 5 V |
| Input voltage (recommended) | 7–12 V |
| Input voltage (limit) | 6–20 V |
| I/O pins | 14 (6 PWM) |
| DC current per I/O pin | 50 mA |
| Flash memory | 32 KB |
| SRAM | 2 KB |
| EEPROM | 1 KB |
| Clock speed | 16 MHz |

### Signal conditioning (op-amp calibration)
The LM741 is wired as a non-inverting amplifier with calibration so that:
- **70°C → 0 V** at the op-amp output
- **90°C → 5 V** at the op-amp output

This maps the 70–90°C band (a 0.70–0.90 V LM35 output, i.e. a 200 mV span) onto the Arduino's full 0–5 V ADC range via an offset (subtracting the ~0.70 V floor) plus a gain of ~25×. The potentiometer provides the calibration trim. *(Exact resistor values aren't given in the report — fill in from the schematic.)*

```
/arduino
  └── <sketch>.ino
```

```
/delphi
  ├── <Project>.dpr
  ├── <Unit>.pas
  └── <Form>.dfm
```

## Build & run

1. **Hardware:** wire the LM35 → LM741 conditioning stage → Arduino analog input per the schematic; set the ±9 V rails via the regulator; calibrate with the potentiometer so 70°C reads 0 V and 90°C reads 5 V at the op-amp output.
2. **Firmware:** open the sketch in the Arduino IDE, select Arduino Uno + the correct port, upload.
3. **Desktop:** open the Delphi project, set the matching COM port and baud rate, build and run.

---

## Author

**Windy Deftia M**  
Created in: 2018

Biomedical Engineering  
Institut Teknologi Sepuluh Nopember (ITS)