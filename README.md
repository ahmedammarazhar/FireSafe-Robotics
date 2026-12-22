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

The sketch uses a non-blocking finite state machine (`IDLE`, `MOVING`, `SPRAYING`, and `WAITING_FOR_CLEAR`) driven by `millis()` timing so the loop never stalls on `delay()` calls:

1. **IDLE:** The Arduino polls the flame sensor on `A0`, keeps the motors stopped and the active-LOW relay `HIGH` (off), and sweeps the servo between `60°` and `120°` every `30 ms`.
2. **MOVING:** When the analog reading drops below `FLAME_THRESHOLD` (`400`), the servo holds its current angle and the chassis drives forward for `1000 ms`.
3. **SPRAYING:** After `1000 ms`, the motors stop and the relay switches `LOW` to power the water pump for `3000 ms`.
4. **WAITING_FOR_CLEAR:** Once the spray cycle finishes, the pump turns off and the system waits until the sensor rises above `CLEAR_THRESHOLD` (`450`) before returning to `IDLE`—preventing rapid relay oscillation.


This is the behaviour programmed in the current sketch. It should not be interpreted as evidence of autonomous navigation, accurate fire localisation, safe approach distance, or successful fire extinguishment.

## Repository contents

- `prototype-program.ino` — Arduino sketch.
- `wiring-diagram.webp` — wiring reference image.
- `README.md` — project overview, pin assignments, and current implementation notes.


## Uploading the sketch

1. Install the Arduino IDE.
2. Open `prototype-program.ino`.
3. Select **Arduino Uno** under **Tools → Board**.
4. Select the correct serial/COM port under **Tools → Port**.
5. Verify the sketch and resolve any compilation errors.
6. Upload only when the circuit has been checked and the electronics are powered appropriately.
7. Open Serial Monitor at **9600 baud** to view the flame-sensor readings and startup message.

## Known limitations and next steps

The current sketch implements non-blocking `millis()` timing and state-based servo control, though several areas still require hardware calibration and testing:

- **Fixed thresholds:** The detection threshold (`400`) and clear threshold (`450`) are placeholders that must be calibrated using recorded sensor readings under relevant lighting and distance conditions.
- **No heading alignment:** The robot drives forward for a fixed `1000 ms` duration without turning toward the recorded `servoPos` angle or measuring distance to the flame.
- **Detection logic:** Sensor readings can be affected by ambient light, flame distance, orientation, and sensor characteristics. More robust filtering and false-positive testing are needed.
- **System validation:** Full hardware integration across the motors, pump, relay, sensor, and isolated power rails still requires systematic bench testing and documented measurements.

Future work includes adding a `TURNING` state to align the chassis with the detected flame angle, calibrating thresholds empirically, adding distance/safety interlocks, and recording controlled test 


## Safety

This is an educational prototype, not a certified firefighting device. Do not test it on an uncontrolled fire or in an occupied building. Keep water and electrical connections appropriately separated, use power supplies within component ratings, provide suitable protection for motors and the pump, and supervise all tests. A qualified person should review the power wiring before operation.

## Research status

The related research project, **“Design and Experimental Evaluation of a Low-Cost Robotic Fire-Suppression System for Retrofitting Existing Infrastructure in Pakistan,”** is in progress. Any performance figures, cost comparisons, or effectiveness claims should be presented only when supported by documented measurements and a reproducible test method.

## Author

Ahmed Ammar Azhar — [GitHub](https://github.com/ahmedammarazhar)

