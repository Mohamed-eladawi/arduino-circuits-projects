# Obstacle Avoidance Robot with Bluetooth Control

A two-wheel Arduino Uno robot that scans for obstacles and turns toward the clearest direction. It can also be driven from a phone over Bluetooth.

[Download the demo video (76 seconds, 15 MB)](obstacle-avoidance-robot-demo.mp4?raw=true)

| Robot | Side view | Phone control |
|---|---|---|
| ![Robot from above](images/robot-top.jpg) | ![Robot from the side](images/robot-side.jpg) | ![Bluetooth terminal on a phone](images/bluetooth-control.jpg) |

## How it works

1. A servo turns the ultrasonic sensor to 30°, 60°, 90°, 120° and 150°.
2. The robot measures the distance at each angle, using the median of up to three readings.
3. If the three front directions are clear for at least 25 cm, it moves forward and keeps checking.
4. If not, it turns toward the direction with the most space.
5. If every direction is blocked, it backs up and turns around.

## Bluetooth commands

The robot starts in automatic mode. Send `M` before driving it by hand.

| Command | Action |
|---|---|
| `A` / `M` | Automatic / manual mode |
| `F` `B` `L` `R` | Forward, backward, left, right |
| `S` | Stop and stay in manual mode |
| `V` + 70 to 255 | Set the speed, for example `V120` |
| `D` + 100 to 10000 | Set the automatic forward time in ms |
| `T` + 1 to 30 | Set the turn time per degree in ms |
| `C` | Test a 90° turn |

In manual mode, the robot stops moving forward when an obstacle is closer than 20 cm.

## Wiring

| Part | Arduino pins |
|---|---|
| HC-SR04 ultrasonic sensor | Trig D9, Echo D8 |
| Servo | D10 |
| L298N motor driver | IN1 D5, IN2 D4, IN3 D3, IN4 D2, ENA D6, ENB D11 |
| HC-05 Bluetooth module | TXD to D12, RXD to D7 through a voltage divider |

## Limitation

Turns are timed because the wheels have no encoders. The angle changes with the battery level and the floor, so the turn time may need calibration.

## Team

Mohamed Eladawi, Yaser Zaher, Abdelrahman Ashraf
