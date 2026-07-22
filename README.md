<p align="center">
  <img src="Images/Logo.png" width="220" alt="DeQuasimodo Logo">
</p>

<h1 align="center">DeQuasimodo</h1>

<p align="center">
  <strong>Helping Humans Rediscover Upright Posture</strong>
</p>

<p align="center">
  A wearable posture monitoring and corrective device powered by an ATtiny85 and MPU6050.
</p>

---

# DeQuasimodo

A compact wearable embedded system designed to monitor and improve posture through real-time haptic feedback.

**DeQuasimodo** takes its name from *Quasimodo*, the iconic hunchback character from *The Hunchback of Notre-Dame*. The project's goal is simple: gently help users move away from prolonged slouched posture and return to a healthier upright position. In that sense, the device represents a transition from "Quasimodo" to "De-Quasimodo".

Built around the ATtiny85 microcontroller and MPU6050 inertial sensor, the device continuously monitors upper-back inclination and provides vibration-based reminders whenever poor posture is maintained for an extended period.

---

## Inspiration Behind the Name

Quasimodo has become a cultural symbol of severe spinal curvature and poor posture. While the character himself represents much more than his physical appearance, the name is instantly recognizable as an image of a hunched back.

**DeQuasimodo** symbolizes the opposite direction:

> From slouching to standing tall.  
> From unconscious posture habits to awareness.  
> From Quasimodo to DeQuasimodo.

---

## Overview

Poor posture often develops gradually during desk work, studying, gaming, or prolonged device usage.

Rather than continuously vibrating whenever a user bends forward, DeQuasimodo focuses on detecting **prolonged unhealthy posture**. A built-in time-delay algorithm ignores normal movements such as walking, stretching, or briefly reaching for an object, reducing false alerts and improving daily usability.

The result is a simple and unobtrusive wearable reminder that encourages healthier posture habits throughout the day.

---

## Hardware Architecture

### Components

| Component | Description |
|-----------|-------------|
| **Microcontroller** | ATtiny85 (8-bit AVR RISC) |
| **Sensor** | MPU6050 (6-axis IMU) |
| **Actuator** | 3V Coreless Micro Vibration Motor |
| **Power Source** | 3.7V 170mAh LiPo Battery |
| **User Input** | Tactile Push Button |

### Pin Configuration

The system uses the `TinyWireM` library for I2C communication because the ATtiny85 does not provide dedicated hardware I2C support.

| Component | ATtiny85 Pin (Logical) | ATtiny85 Pin (Physical) |
|------------|-----------------------|-------------------------|
| MPU6050 SDA | PB0 | Pin 5 |
| MPU6050 SCL | PB2 | Pin 7 |
| Vibration Motor | PB4 | Pin 3 |
| Push Button | PB3 | Pin 2 |

---

## Circuit Schematic

![Circuit Schematic](Images/01_circuit_schematic.png)

---

## Development Stages

### 1. I2C Communication & Breadboard Verification

Initial development focused on establishing stable communication between the ATtiny85 and MPU6050.

Raw inclination data was collected and tested on a breadboard prototype while evaluating various posture-detection approaches.

To fit within the limited resources of the ATtiny85, computationally expensive filtering methods such as Kalman filtering were intentionally avoided in favor of a practical time-based validation algorithm.

![Breadboard Test](Images/02_i2c_breadboard_test.jpg)

---

### 2. Firmware Upload (Arduino as ISP)

The firmware is uploaded directly to the ATtiny85 using an Arduino Nano configured as an In-System Programmer (ISP).

![Arduino as ISP](Images/03_arduino_as_isp.jpg)

---

### 3. Form Factor Prototype

A physical prototype was assembled to validate:

- Component placement
- Battery integration
- Wiring constraints
- Wearability and ergonomics

This stage demonstrated that the design could be successfully miniaturized into a wearable form factor.

![Form Factor Mock-up](Images/04_form_factor_mockup.jpg)

---

## Firmware Features

### Dynamic Calibration

The device can be calibrated at any time.

- Triple-tapping the button stores the current posture angle as the reference posture.
- The reference value is saved in EEPROM and preserved after power loss.

### Factory Reset

- Holding the button for 5 seconds clears the stored EEPROM calibration.
- Allows the device to be recalibrated without reflashing firmware.

### Time-Delayed Haptic Feedback

To prevent false alarms:

- Postural deviation must persist continuously for more than **5 seconds**.
- Short-term movements are ignored.
- If poor posture continues:
  - Motor vibrates for **200 ms**
  - Pauses for **800 ms**
  - Repeats until posture is corrected.

The feedback stops immediately when the user returns to the calibrated posture.

---

## How to Use

### 1. Power On & Placement

- Connect the 3.7V LiPo battery.
- A short vibration confirms successful startup.
- Attach the device to the upper back using a strap, clip, or medical tape.

### 2. Calibrate Your Posture

- Sit or stand in your ideal upright posture.
- Triple-tap the push button.
- A 500 ms vibration confirms successful calibration.

Your current posture is now stored as the baseline reference.

### 3. Daily Monitoring

The device continuously monitors upper-back inclination.

If posture deviates beyond the allowed threshold:

1. A 5-second timer starts.
2. If posture is corrected before the timer expires, the timer resets.
3. If poor posture persists:
   - Haptic feedback begins.
   - The motor pulses repeatedly.
   - Feedback stops automatically when posture is corrected.

### 4. Factory Reset

To clear the stored calibration:

- Press and hold the button for 5 seconds.
- The motor pulses three times to confirm EEPROM reset.

---

## Future Work

- Design a custom PCB to eliminate jumper wires.
- Further reduce device size and weight.
- Implement interrupt-based sleep modes for lower power consumption.
- Integrate onboard charging and battery protection circuitry.
- Investigate adaptive posture thresholds based on user habits.

---

## Project Status

**Current Stage:** Form Factor Prototype

- ✅ I2C communication verified
- ✅ MPU6050 integration completed
- ✅ EEPROM calibration implemented
- ✅ Haptic feedback system operational
- ✅ Wearable prototype assembled
- ⬜ Custom PCB design
- ⬜ Low-power optimization
- ⬜ Final enclosure development

---

## License

Released under the MIT License.

---

<p align="center">
  <strong>DeQuasimodo</strong><br>
  From Quasimodo to DeQuasimodo.
</p>
