# Potentiometer-Controlled Robotic Arm

An Arduino Uno reads three 50 kΩ potentiometers and moves three servo motors. Turning a knob moves the matching joint.

[Download the demo video (27 seconds, 4 MB)](robotic-arm-demo.mp4?raw=true)

![Arm close-up](images/arm-close-up.jpg)

## Wiring

![Circuit diagram](images/circuit.png)

*Suggested circuit diagram from the CSAI 205 course project handout.*

| Joint | Potentiometer | Servo signal | Angle range |
|---|---|---|---|
| Lower | A0 | D2 | 10° to 85° |
| Middle | A1 | D3 | 95° to 170° |
| Hand | A2 | D4 | 30° to 150° |

The servos use a separate 5 V supply. Its ground is connected to the Arduino ground.

## How it works

- **Steadier readings:** each potentiometer value is the average of 8 samples.
- **Limited movement:** each joint has its own angle range.
- **Less jitter:** a servo moves only when its target changes by 3° or more, then it is detached.

## Limitation

A detached servo does not actively hold its position, so a heavy load could move the arm.

## Team

Mohamed Eladawi, Yaser Zaher, Abdelrahman Ashraf
