# FireSafe Robotics: Arduino-Based Fire-Suppression Prototype

> **Project status: In development.** This repository documents the Arduino control code and the current wiring reference for a low-cost robotic fire-suppression prototype. It does not claim that the complete system has been fully integrated, tested, or validated.

## Overview

FireSafe Robotics is a prototype concept exploring a low-cost mobile platform that can detect a flame and activate a water pump. The current Arduino sketch uses a flame sensor as an input and controls a motor driver, a servo motor, and a relay module.

The broader motivation is to explore whether an affordable robotic system could support fire-response applications in existing infrastructure. The prototype and its research are still in progress.

## Current documented hardware

The wiring reference depicts the following components:

- Arduino Uno
- Flame sensor module
- L298N-style dual H-bridge motor-driver module
- Four DC gear motors
- Relay module
- DC water pump
- Servo motor
- Battery packs / DC power sources

**Important:** Confirm the exact model and voltage ratings of every component in your physical build before connecting power. The diagram is a wiring reference, not proof that every connection has been tested.

## Pin configuration

The following signal-pin assignments are taken from the current Arduino sketch.

| Component / function | Arduino pin | Purpose |
|---|---:|---|
| Flame sensor | A0 | Reads the sensor's analog output |
| Relay module | D7 | Switches the pump relay (active-LOW in the sketch) |
| Servo motor | D9 | Controls the servo position |
| Motor driver input 1 | D5 | Motor control |
| Motor driver input 2 | D6 | Motor control |
| Motor driver input 3 | D10 | Motor control |
| Motor driver input 4 | D11 | Motor control |

The diagram labels the flame-sensor signal as A0, relay signal as D7, and servo signal as D9. The motor-driver input assignments above come from the sketch. Check the physical wiring against the driver board's input labels before powering the system.

## How the current sketch is intended to work

1. The Arduino reads the flame sensor's analog value on A0.
2. The sketch treats a reading below `400` as flame detection. This threshold is a placeholder and must be calibrated for the actual sensor, environment, and module.
3. When no flame is detected, the motors are stopped, the relay is switched off, and the servo sweeps between approximately 60° and 120°.
4. When a flame is detected, the sketch attempts to stop the servo, drives the motors forward for one second, activates the relay and pump for three seconds, then stops the motors.

This is the behaviour programmed in the current sketch. It should not be interpreted as evidence of autonomous navigation, accurate fire localisation, safe approach distance, or successful fire extinguishment.

## Repository contents

- `FireFighting.ino` — Arduino sketch.
- `pin-diagram.webp` — wiring reference image.
- `README.md` — project overview, pin assignments, and current implementation notes.

## Uploading the sketch

1. Install the Arduino IDE.
2. Open `FireFighting.ino`.
3. Select **Arduino Uno** under **Tools → Board**.
4. Select the correct serial/COM port under **Tools → Port**.
5. Verify the sketch and resolve any compilation errors.
6. Upload only when the circuit has been checked and the electronics are powered appropriately.
7. Open Serial Monitor at **9600 baud** to view the flame-sensor readings and startup message.

## Known limitations and next steps

The current sketch is an early implementation and needs further development and testing.

- **Servo reattachment:** `stopServo()` calls `detach()`. The current code does not call `attach()` again, so the servo may not resume sweeping after the first flame-detection event. This needs to be corrected and tested.
- **Blocking delays:** The use of `delay()` pauses the main loop during movement and pump activation, so the sensor is not continuously monitored during those periods.
- **Fixed threshold:** The value `400` must be calibrated using recorded sensor readings under relevant conditions.
- **Fixed movement:** The robot moves forward for a fixed duration; it does not calculate distance to a flame or navigate around obstacles.
- **Detection logic:** Sensor readings can be affected by ambient light, flame distance, orientation, and sensor characteristics. More robust detection and false-positive testing are needed.
- **System validation:** The complete motor, pump, relay, sensor, and servo integration still requires systematic testing.

Future work may include correcting the servo state handling, replacing blocking delays with a non-blocking control loop, calibrating the sensor, adding safety interlocks, and documenting controlled test results.

## Safety

This is an educational prototype, not a certified firefighting device. Do not test it on an uncontrolled fire or in an occupied building. Keep water and electrical connections appropriately separated, use power supplies within component ratings, provide suitable protection for motors and the pump, and supervise all tests. A qualified person should review the power wiring before operation.

## Research status

The related research project, **“Design and Experimental Evaluation of a Low-Cost Robotic Fire-Suppression System for Retrofitting Existing Infrastructure in Pakistan,”** is in progress. Any performance figures, cost comparisons, or effectiveness claims should be presented only when supported by documented measurements and a reproducible test method.

## Author

Add your name, school/organisation (if appropriate), and contact or portfolio link here.
