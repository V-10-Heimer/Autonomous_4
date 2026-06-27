# Autonomous_4

An Arduino sketch for a small autonomous robot car that avoids obstacles using
three ultrasonic distance sensors (left, front, and right).

## How it works

On each loop the car reads all three sensors and decides what to do:

1. **Front clear** (front distance > `FRONT_SAFE`): drive forward.
2. **Front blocked**: stop, reverse briefly, then re-read the sensors.
3. **Pick a turn**: steer toward whichever side has more open space, then continue.

Distances are measured with integer-only math (no floating point) to keep the
loop fast on an 8-bit AVR.

## Hardware

- Arduino Uno / Nano (or compatible ATmega328P board)
- Dual H-bridge motor driver (e.g. L298N) driving two DC gear motors
- 3 × HC-SR04 ultrasonic sensors

### Pin mapping

| Function          | Pins                          |
|-------------------|-------------------------------|
| Motor A (left)    | `ENA=9`, `IN1=7`, `IN2=4`     |
| Motor B (right)   | `ENB=3`, `IN3=10`, `IN4=11`   |
| Ultrasonic TRIG   | `2` (left), `5` (front), `12` (right) |
| Ultrasonic ECHO   | `8` (left), `6` (front), `13` (right) |

## Tuning

Behavior is controlled by the constants at the top of the sketch:

| Constant         | Meaning                                      |
|------------------|----------------------------------------------|
| `FORWARD_SPEED`  | PWM speed when driving forward (0–255)       |
| `TURN_SPEED`     | PWM speed while turning                       |
| `REVERSE_SPEED`  | PWM speed while backing up                    |
| `FRONT_SAFE`     | Minimum clear distance ahead, in cm          |
| `SIDE_SAFE`      | Minimum clear distance to a side, in cm      |
| `REVERSE_TIME`   | How long to back up, in ms                   |
| `TURN_TIME_SHORT`/`TURN_TIME_LONG` | Turn durations, in ms      |

## Usage

1. Open `Autonomous_4.ino` in the Arduino IDE.
2. Select your board and port.
3. Upload. Open the Serial Monitor at **9600 baud** to watch live
   distance readings (`L:` / `F:` / `R:`).
