# JL Object Detection System

An ESP32-based object detection and distance monitoring system built using an HC-SR04 ultrasonic sensor, an SSD1306 OLED display and an LED indicator.

The system measures the distance of nearby objects, displays the readings in real time and activates an LED when an object enters a predefined detection range of 10 cm.

This project is an ongoing embedded systems development exercise and will serve as the foundation for a future ultrasonic radar system.

## Project Preview

![Project Setup](images/project_setup.jpeg)

### OLED Output

Example of the system detecting a nearby object:

```text
JL OBJECT SYSTEM

Distance: 5.20 cm
Angle: N/A
Status: OBJECT!
```

## Features

- Ultrasonic distance measurement using HC-SR04.
- Real-time distance display through an OLED interface.
- Object detection using a configurable 10 cm threshold.
- LED activation when an object is detected within the threshold.
- Automatic detection status updates.
- No-echo detection and invalid measurement handling.

## Hardware Components

| Component | Description |
|---|---|
| ESP32-WROOM-32 | Main microcontroller |
| HC-SR04 | Ultrasonic distance sensor |
| SSD1306 OLED | 128 × 64 I2C display |
| LED | Visual detection indicator |
| 220Ω resistor | LED current limiting |
| 1kΩ resistor | ECHO voltage divider |
| 2kΩ resistor | ECHO voltage divider |
| Breadboard | Circuit prototyping |
| Jumper wires | Electrical connections |

## Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| HC-SR04 TRIG | GPIO5 |
| HC-SR04 ECHO | GPIO18 |
| LED | GPIO25 |
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |

The HC-SR04 ECHO signal is connected through a voltage divider to reduce its 5V output to a level suitable for the ESP32's 3.3V GPIO.

## Operating Logic

The system continuously triggers the ultrasonic sensor and measures the duration of the returning echo pulse.

The distance is calculated using:

Distance = (Echo Duration × 0.0343) / 2

The measured distance determines the system's response.

| Condition | OLED Status | LED |
|---|---|---|
| Distance ≤ 10 cm | OBJECT! | ON |
| Distance > 10 cm | Clear | OFF |
| No valid echo | N/A | OFF |

The angle field currently displays N/A because angular positioning has not yet been implemented.

## Software Requirements

- Arduino IDE
- ESP32 board support package
- Adafruit GFX Library
- Adafruit SSD1306 Library
- Wire library

## Current Development Status

**Implemented**
- ESP32 initialization.
- HC-SR04 sensor integration.
- Distance calculation.
- OLED display interface.
- 10 cm object detection threshold.
- LED indication.
- Invalid measurement handling.

**Planned**
- Servo motor integration.
- Angular positioning.
- Multi-angle distance measurements.
- Ultrasonic radar scanning.
- Graphical radar visualization.

## Future Development

The next development phase will introduce a servo motor to rotate the ultrasonic sensor across a defined angular range.

Distance measurements will then be associated with their corresponding angles, allowing the system to identify the approximate direction of detected objects.

The long-term goal is to develop a functional ultrasonic radar system.

## Author

JL  
Computer Engineering Student | Embedded Systems Enthusiast

This project is actively under development.
