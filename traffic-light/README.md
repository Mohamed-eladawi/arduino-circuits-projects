# Two-Direction Traffic Light

An Arduino Uno controls six LEDs for two traffic directions. Only one direction is green at a time.

| One direction green | Other direction green |
|---|---|
| ![First state](images/state-1.jpg) | ![Second state](images/state-2.jpg) |

## Wiring

| Pin | LED |
|---|---|
| D2 | Direction A, green |
| D3 | Direction A, yellow |
| D4 | Direction A, red |
| D5 | Direction B, green |
| D6 | Direction B, yellow |
| D7 | Direction B, red |

Each LED has its own 220 Ω resistor and returns to the Arduino ground.

## Sequence

| Direction A | Direction B | Time |
|---|---|---|
| Green | Red | 5 s |
| Yellow | Red | 2 s |
| Red | Red | 1 s |
| Red | Green | 5 s |
| Red | Yellow | 2 s |
| Red | Red | 1 s |

The 16-second cycle repeats while the board is powered. This is a classroom prototype, not a real traffic controller.

## Team

Mohamed Eladawi, Yaser Zaher, Abdelrahman Ashraf
