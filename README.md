# AVR Hardware-Agnostic Drivers

Step-by-step experiments in C on the ATmega328P: starting from direct register
access and moving towards GPIO drivers whose application code does not depend on
the microcontroller.

Each folder is a small, separate project that takes the idea one step further.

## Projects

| Folder | Topic |
| --- | --- |
| `01_led_without_abstraction` | Baseline: LEDs driven directly through `DDRx` / `PORTx` |
| `02_led_abstraction` | `iLed` interface built from function pointers, one function pair per LED |
| `03_led_abstraction_step_2` | Shared vtable plus a per-LED context (register addresses and channel) |
| `04_init_abstraction` | Pin direction, write and read functions using register lookup tables |
| `05_oop_in_c` | Object-style C: init, create, reset and destroy functions |
| `06_digital_input_output` | Digital input/output objects: on, off, toggle, read |
| `07_generic_led_button` | Generic `Led.h` interface, separate AVR implementation and MCU header |
| `08_led_button_test` | Input/output vtable experiments; the split under `inc/` and `src/` is unfinished and not part of the build |
| `stm32_style_gpio_init` | Skeleton for an STM32-style `GPIO_InitStruct` (work in progress) |

## The idea

The interface knows nothing about the hardware (`Led.h`):

```c
typedef struct{
	void (*On)(void* ctx);
	void (*Off)(void* ctx);
	void (*Toggle)(void* ctx);
}LedFunctions;

static inline void LedOn(Led* led) { led->vtable->On(led); }
```

The AVR side (`Led_Avr.h`) supplies the functions and the register access, and
the application only uses the interface:

```c
static Led led01;

initLed(&led01, PORT_B, 5);
LedOn(&led01);
```

Supporting another microcontroller means writing another implementation of the
same interface. The port and pin are packed into a single byte (`channel_t`) to
keep RAM usage low.

## Hardware

- ATmega328P at 16 MHz (for example an Arduino Uno)
- LED on `PB5` (the Uno's on-board LED)
- Projects 01-03 also use an LED on `PD1`
- Project 06 configures a button input on `PD7`

`PD1` is also the UART TX pin, so avoid using the serial port with projects 01-03.

## Building

1. Open `avr_hardware_agnostic_drivers.atsln` in Microchip Studio (or Atmel Studio 7).
2. Right-click a project and choose **Set as StartUp Project**.
3. Build with **F7** and program the board with your programmer.

## Status

This is a learning repository, not a finished driver library. Some projects
contain unfinished code and test loops.

## License

Released under the [MIT License](LICENSE).
