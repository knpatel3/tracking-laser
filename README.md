# Stabilized Laser Tracker

A two-axis laser pointer on a pan-tilt mount. The goal is for it to stay aimed when its base is shaken, then follow a hand seen through a laptop webcam. It is being built and tested on an Arduino Uno first, then rewritten in C for an STM32 Nucleo-F401RE.

**Status:** in progress. The repository has code for stages 0 to 3.

## Progress

| Stage | Goal | Status | Code |
| :-: | :-- | :-- | :-- |
| 0 | Setup and blink test | Code added | [stage0_blink](Arduino/stage0_blink/stage0_blink.ino) |
| 1 | Servo and button | Servo code added; button and LED sketch not in the repo | [stage1_servo](Arduino/stage1_servo/stage1_servo.ino) |
| 2 | Read the motion sensor | Code added | [stage2_mpu6050](Arduino/stage2_mpu6050/stage2_mpu6050.ino) |
| 3 | Stable angle and first servo reaction | Code added | [stage3_stable_angle](Arduino/stage3_stable_angle/stage3_stable_angle.ino) |
| 4 | Mount the hardware | Not started | |
| 5 | PID stabilization on Arduino | Not started | |
| 6 | Port to STM32 in C | Not started | |
| 7 | Camera hand tracking | Not started | |
| 8 | Measure, document and demo | Not started | |

## What each sketch does

- **Stage 0, blink:** flashes the Uno's built-in LED once every two seconds to confirm that uploads work.
- **Stage 1, servo:** moves the servo to any angle from 0 to 180 degrees typed into the Serial Monitor.
- **Stage 2, MPU-6050:** wakes the sensor over I2C and prints acceleration (g) and rotation rate (degrees per second) every 200 ms.
- **Stage 3, stable angle:** combines the gyro and accelerometer readings into one steady tilt angle, turns the servo the opposite way to the tilt, and prints the angle in degrees.

## Parts list

This is the planned list for the whole project.

| Part | Qty | Used for | First needed |
| :-- | :-: | :-- | :-: |
| ELEGOO UNO R3 Super Starter Kit (Uno, breadboard, jumper wires, power module, one SG90 servo) | 1 | Arduino prototype | Stage 0 |
| MPU-6050 (GY-521) sensor, pre-soldered pins | 1 (bought as a 2-pack) | Measuring tilt and rotation | Stage 2 |
| Pan-tilt kit with two SG90-type micro servos | 1 | Aiming the laser on two axes | Stage 4 |
| Laser module, 5 mW red, KY-008 style, 3 pins | 1 | The pointer | Stage 4 |
| 9V or 12V DC wall adapter, 5.5 mm barrel plug | 1 | Powering the breadboard power module | Stage 4 |
| Double-sided foam tape or zip ties | As needed | Mounting the laser and sensor | Stage 4 |
| Small Phillips screwdriver | 1 | Assembly | Stage 4 |
| STM32 Nucleo-F401RE board | 1 | Final version in C | Stage 6 |
| USB-A to Mini-B data cable | 1 | Connecting the Nucleo | Stage 6 |

## Wiring so far

| Stage | Part | Part pin | Uno pin |
| :-: | :-- | :-- | :-- |
| 0 | Built-in LED | None | 13 |
| 1 | SG90 servo | Brown (ground) | GND |
| 1 | SG90 servo | Red (power) | 5V |
| 1 | SG90 servo | Orange (signal) | 9 |
| 2 | MPU-6050 | SDA | A4 |
| 2 | MPU-6050 | SCL | A5 |
| 2 | MPU-6050 | GND | GND |
| 2 | MPU-6050 | VCC | 5V (typical for GY-521 boards) |

Stage 3 uses the stage 1 servo wiring and the stage 2 sensor wiring together.

## Running a sketch

1. Open the stage's `.ino` file in the Arduino IDE.
2. Choose **Arduino Uno** under **Tools > Board**, and its port under **Tools > Port**.
3. Click **Upload**.
4. For stages 1 to 3, open the Serial Monitor at **115200 baud**. For stage 1, set the line ending to **Newline**. For stage 3, keep the sensor still for the first few seconds while it calibrates.

## Laser safety

Keep the beam away from eyes, pets and shiny surfaces. Test it only against a wall or a target card.