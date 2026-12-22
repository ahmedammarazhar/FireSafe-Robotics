FireSafe Robotics

Status: Active Prototype (Hardware & Control Validation)
FireSafe Robotics is an affordable, mobile fire-response prototype built on an Arduino Uno. It scans an area for heat signatures, advances toward the source, and triggers a water pump using non-blocking embedded control logic.

Motivation

Many residential and commercial structures in Pakistan lack automated fire-suppression hardware due to high installation costs. This project investigates whether a low-cost, modular robotic platform can provide early localized suppression in existing buildings.

System Architecture

The firmware (prototype-program.ino) runs a non-blocking finite state machine driven by millis() timing rather than blocking delay() loops, allowing continuous sensor sampling throughout operation:
1. IDLE (Scanning): Sweeps a servo between 60° and 120° every 30 ms while polling the analog flame sensor on A0.
2. MOVING (Approach): Triggers when the sensor reading drops below FLAME_THRESHOLD (400), holding the detection angle and driving forward for 1000 ms.
3. SPRAYING (Suppression): Halts the chassis and switches the active-LOW relay on D7 to run the DC pump for 3000 ms.
4. WAITING_FOR_CLEAR (Hysteresis Lockout): Cuts pump power and waits until the reading rises above CLEAR_THRESHOLD (450) before resuming scans, preventing rapid relay oscillation.

Hardware & Pinout

• Microcontroller: Arduino Uno
• Flame Sensor (A0): Analog IR flame detector
• Motor Driver (D5, D6, D10, D11): Dual H-bridge controller driving four DC gear motors
• Servo Motor (D9): Sensor/nozzle sweep actuator
• Pump Relay (D7): Active-LOW relay module switching a DC water pump (initialized HIGH before OUTPUT mode to prevent boot-time relay chatter)
• Power: Dedicated DC battery packs (motor/pump rail isolated from logic power)
Verify component voltage ratings and physical pin labels before connecting power.

Setup & Telemetry

1. Open prototype-program.ino in the Arduino IDE and select Arduino Uno.
2. Verify circuit polarity and isolated power rails before uploading.
3. Open the Serial Monitor at 9600 baud to view throttled (250 ms) state transitions and raw analog sensor readings.

Current Limitations & Next Steps

• Sensor Calibration: Threshold values (400 / 450) require empirical calibration across varying distances and ambient lighting conditions.
• Heading Alignment: Adding a timed TURNING state to pivot the chassis toward the recorded servoPos angle before moving forward.
• Distance & Obstacle Sensing: Integrating ultrasonic sensing to stop at a safe suppression distance rather than relying on a fixed 1000 ms drive duration.
• Experimental Validation: Documenting response times, false-positive rates, and total bill-of-materials cost in PKR/USD.

Safety Notice

This repository documents an educational prototype, not a certified firefighting system. Conduct all tests under supervision in controlled environments with isolated water and electrical pathways.

Author

Ahmed Ammar Azhar — GitHub Profile
