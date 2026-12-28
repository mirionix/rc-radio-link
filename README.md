# RC Radio Link

A homemade 2.4 GHz remote control: a joystick transmitter and a servo receiver, both built on Arduino Nano.

![The transmitter on a prototype board](transmitter.jpg)

![Building the receiver](receiver-build.jpg)

## How it works

The transmitter reads the joystick and sends its position 50 times per second. The receiver moves two servos. If no packet arrives for half a second, both servos return to the center.

## Code

| Sketch | Runs on |
|---|---|
| [`transmitter`](transmitter/transmitter.ino) | The remote |
| [`receiver`](receiver/receiver.ino) | The model |

Install the **RF24** and **Servo** libraries in the Arduino IDE, then upload each sketch to its own Nano.

> The sketches were written for this repository. They compile for the Arduino Nano, but they have not been tested on the hardware in the photos yet. Check the pins against your own wiring first, and test without a propeller.

## Wiring

| Part | Arduino Nano pins |
|---|---|
| nRF24L01 (both units) | CE D9, CSN D10, SCK D13, MOSI D11, MISO D12 |
| Joystick (transmitter) | X A0, Y A1, button D2 |
| Servos (receiver) | D5, D6 |

The nRF24L01 runs on **3.3 V**. Use an adapter board with its own regulator if you power it from 5 V. Give the servos a separate 5 V supply and connect all grounds.

## Videos

- [Transmitter and receiver](https://www.youtube.com/shorts/qSqoKFxiYmY)
- [Receiver on Arduino Uno](https://www.youtube.com/shorts/t_Tn7pLyyLI)

## Azərbaycanca

Öz əlimizlə yığdığımız 2.4 GHz radio idarəetmə: coystikli verici və iki servonu idarə edən qəbuledici. Siqnal yarım saniyə kəsilsə, servolar mərkəzə qayıdır.
