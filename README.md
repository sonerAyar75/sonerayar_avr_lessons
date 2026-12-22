# AVR Lessons

ATmega328P (Arduino Uno) projects in C: from a minimal program and direct
register access to interrupt-driven UART drivers, a static library, motor
control with a Qt desktop interface, and hardware-independent GPIO drivers.

## Contents

### `avr_lessons` - first steps

| Project | Topic |
| --- | --- |
| `code01` | Structure of a C program: before `main`, `main`, after `main` |
| `code02` | Minimal project with `<avr/io.h>`, turning on the on-board LED |
| `code03` | Blinking an LED without any library: register addresses and a cycle-counted delay |
| `Code04` | `printf` on an HD44780 LCD with a small 4-bit driver |

### Other projects

| Folder | Topic |
| --- | --- |
| `uart_pro` | Interrupt-driven UART driver with ring buffers, error flags and statistics, plus a small command line; includes a Proteus schematic |
| `static_library_01` | UART library built as a static library (`sa`) and a program that links it (`test`): `printf`, byte order and Modbus frame examples |
| `motor_drive_01` | DC motor control over the serial port: AVR firmware and a Qt 6 desktop interface (`qt`) |
| `cli` | PC serial terminals: Python (PyQt5) and several Processing versions |
| `avr_hardware_agnostic_drivers` | Step-by-step GPIO drivers whose application code does not depend on the microcontroller ([README](avr_hardware_agnostic_drivers/README.md)) |

## Hardware

All firmware targets an ATmega328P at 16 MHz.

**`Code04` - LCD.** The driver only writes to the display, so RW is tied to GND.
The pins can be changed in `lcd.h`.

| LCD | AVR | Arduino Uno |
| --- | --- | --- |
| RS | PB0 | D8 |
| RW | GND | GND |
| E | PB2 | D10 |
| D4-D7 | PD4-PD7 | D4-D7 |

**`motor_drive_01` - H-bridge**

| Signal | AVR | Arduino Uno |
| --- | --- | --- |
| Direction 1 | PD5 | D5 |
| Direction 2 | PD7 | D7 |
| PWM (enable) | PD6 / OC0A | D6 |

## Serial settings

All projects use 8 data bits, no parity and 1 stop bit.

| Project | Baud rate |
| --- | --- |
| `uart_pro` | 38400 |
| `static_library_01` | 19200 |
| `motor_drive_01` | 250000 |

`uart_pro` commands: `help`, `status`, `reset`, `echo <text>`.

`motor_drive_01` commands, each ending with a newline:

| Command | Action |
| --- | --- |
| `F200` | Forward, PWM 200 (0-255) |
| `R200` | Reverse, PWM 200 (0-255) |
| `S` | Stop |

The firmware reports the PWM value every 100 ms, for example `FB:200`. It runs in
open loop. A PID loop is included for use with an encoder; see `CLOSED_LOOP` in
`main.c`.

## Building

**Firmware:** open the `.atsln` file of the project in Microchip Studio (or Atmel
Studio 7), set the startup project and build with **F7**. In `static_library_01`,
the `test` project links the library built by `sa`.

**Qt interface:** open `motor_drive_01/qt/CMakeLists.txt` in Qt Creator. It needs
Qt 6 with the Serial Port module.

**Python terminal:**

```
pip install pyqt5 pyserial
python cli/Serial_Terminal_v1.py
```

**Processing terminals:** open the `.pde` file in Processing 4.

## License

Released under the [MIT License](LICENSE).
