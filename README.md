# SOS Beacon with Mode Controller

## Overview

An Arduino-based LED signalling system that generates an SOS Morse code pattern and supports four operating modes controlled using a single push button.

This project was developed as part of the GDSC Embedded Systems Domain Inductions at NIT Calicut.

## Features

- SOS Morse code generation
- Four selectable operating modes
- Non-blocking timing using `millis()`
- Software button debouncing (50 ms)
- Finite state machine implementation
- Responsive mode switching
- No use of `delay()`

## Hardware Requirements

- Quad Robotics R4 Lite microcontroller
- LED
- Push button
- 1 kΩ resistor
- Breadboard
- Jumper wires
- USB cable

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| LED | Digital Pin 8 |
| Push button | Digital Pin 2 |
| Ground | GND |

The push button uses the internal pull-up resistor through `INPUT_PULLUP`.

## Operating Modes

| Mode | Function | Timing |
|---|---|---|
| 0 | SOS beacon | Morse code pattern |
| 1 | Slow blinking | 1000 ms ON / 1000 ms OFF |
| 2 | Fast blinking | 200 ms ON / 200 ms OFF |
| 3 | OFF | LED remains OFF |

The system initially starts in OFF mode. Each confirmed button press cycles through the four modes.

## Working Principle

### Non-blocking Timing

The program uses `millis()` to track elapsed time instead of blocking execution with `delay()`. This allows the microcontroller to monitor button inputs while simultaneously controlling LED patterns.

### Button Debouncing

A button reading is accepted only after it remains unchanged for at least 50 ms. This prevents mechanical contact bounce from causing unintended mode transitions.

### State Machine

A `switch-case` structure controls the four operating modes. The mode variable is updated using modulo arithmetic.

### SOS Generation

The SOS pattern consists of three short pulses, three long pulses and three short pulses.

- Dot: 200 ms
- Dash: 600 ms
- Gap between symbols: 200 ms
- Gap between letters: 600 ms
- Gap between repeated sequences: 1400 ms

An array stores the pulse and gap durations, allowing the pattern to repeat continuously.

## Embedded Systems Concepts Applied

- GPIO input and output
- Internal pull-up resistors
- Edge detection
- Software debouncing
- Non-blocking programming
- Finite state machines
- Array-based timing
- Modular arithmetic

## Development Environment

- Arduino IDE
- Arduino C/C++
- Quad Robotics R4 Lite

## Testing

The project was implemented and tested on physical hardware. All four operating modes, button debouncing, mode transitions and SOS pattern restarting were verified.

## Hardware Implementation

### Complete Setup

![Hardware Setup](images/hardware_setup.jpeg)

### Circuit Connections

![Circuit Connections](images/circuit_connection.jpeg)

### LED Output

![LED Output](images/led_on.jpeg)

### Circuit Schematic

![Circuit Schematic](images/schematic.png)

The circuit schematic was created using LTspice for
hardware documentation. The voltage-controlled switch
symbol represents the physical momentary push button.

### Circuit diagram

![Circuit diagram](images/diagram.png)

