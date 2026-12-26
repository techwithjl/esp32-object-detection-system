
# Circuit Connections

## Project: JL Object Detection System

This document describes the hardware connections between the ESP32, HC-SR04 ultrasonic sensor, SSD1306 OLED display and LED.

## Components

- ESP32 development board
- HC-SR04 ultrasonic distance sensor
- SSD1306 128x64 I2C OLED display
- LED
- 1kΩ resistor
- 2kΩ resistor
- Breadboard and jumper wires

## Pin Connections

| Component | Pin | ESP32 connection |
|---|---|---|
| HC-SR04 | TRIG | GPIO 5 |
| HC-SR04 | ECHO | GPIO 18 (through voltage divider) |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| OLED | VCC | 3.3V |
| OLED | GND | GND |
| LED | Control | GPIO 25 |

## HC-SR04 Echo Voltage Divider

The HC-SR04 operates with a 5V supply, while ESP32 GPIO pins use 3.3V logic and are not 5V tolerant.

A voltage divider is used to reduce the sensor's Echo signal before it reaches GPIO 18.

Connection:

1. HC-SR04 ECHO → 1kΩ resistor.
2. Other end of 1kΩ resistor → junction.
3. Junction → ESP32 GPIO 18.
4. Junction → 2kΩ resistor.
5. Other end of 2kΩ resistor → GND.

This reduces the 5V Echo signal to approximately 3.33V.

## System Operation

1. ESP32 sends a trigger pulse to the HC-SR04.
2. The sensor transmits an ultrasonic signal.
3. The sensor's Echo output indicates the time taken for the signal to return.
4. ESP32 calculates the distance.
5. The OLED displays the measurement and detection status.
6. The LED turns on when an object is detected within 10cm.

## Detection Logic

| Condition | Display status | LED |
|---|---|---|
| Valid distance ≤ 10cm | OBJECT! | ON |
| Valid distance > 10cm | Clear | OFF |
| No valid echo | N/A | OFF |

## Important Notes

- All components must share a common ground.
- Never connect the HC-SR04 Echo pin directly to an ESP32 GPIO.
- Do not connect a 9V battery directly to the HC-SR04 or ESP32 3.3V pin.
- Use a suitable regulated power supply.

## Current Limitations

- Angular measurement is not implemented.
- Servo-based scanning is not implemented.
- The system currently measures distance in a fixed direction.
