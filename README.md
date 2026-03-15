# Push-Up Counter with Ultrasonic Sensor and IR Remote

This Arduino project counts push-ups using an HC-SR04 ultrasonic sensor,
shows the result on a 16x2 I2C LCD, and allows control with an IR
remote.

## Features

-   Push-up detection using distance measurement
-   LCD display for push-up count
-   Two operating modes:
    -   Count Up Mode
    -   Countdown Mode
-   IR remote control
-   Adjustable countdown value

## Hardware

Required components:

-   Arduino (Uno / Nano / similar)
-   HC-SR04 Ultrasonic Sensor
-   16x2 LCD with I2C module
-   IR Receiver (e.g. VS1838B)
-   IR Remote Controller

## Wiring

Ultrasonic Sensor

TRIG -\> D9\
ECHO -\> D10\
VCC -\> 5V\
GND -\> GND

IR Receiver

OUT -\> D12\
VCC -\> 5V\
GND -\> GND

LCD (I2C)

SDA -\> A4\
SCL -\> A5\
VCC -\> 5V\
GND -\> GND

Typical LCD I2C address: 0x27

![alt text](image.png)

## How It Works

The ultrasonic sensor measures the distance between the user and the
sensor.

A push-up is detected when: - distance goes below 10 cm - then increases
above 20 cm

This avoids false triggers.

## Modes

Count Up Mode - Every push-up increases the counter.

Countdown Mode - You can set a starting number using the remote. - Each
push-up decreases the number.

## IR Remote Controls

MODE -\> switch between modes\
PLUS -\> increase countdown value\
MINUS -\> decrease countdown value\
RESET -\> reset counter

Note: button codes depend on the remote. Use Serial Monitor to see the
values.

## Serial Debug

Open Serial Monitor at 9600 baud to see:

-   measured distance
-   IR command values

Example:

Distance: 12.4 command=0x43

## Libraries

-   IRremote
-   LiquidCrystal_I2C

Install them via Arduino Library Manager.

## License

Free to use and modify.
