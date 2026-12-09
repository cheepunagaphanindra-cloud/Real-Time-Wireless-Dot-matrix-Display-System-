# Real-Time User-Interactive Wireless Dot-Matrix Display System

An embedded systems project built around the **NXP LPC2148** microcontroller. It drives an LED dot-matrix display and provides serial menu control for fixed, blinking, and scrolling text, along with real-time clock, temperature, and text/time editing features.

## Features

- Fixed text, blinking text, and scrolling text display modes
- UART menu and user input, intended for wireless control through an HC-05 Bluetooth serial module
- RTC time/date display and editing
- LM35 temperature reading through the LPC2148 ADC
- 25LC512 SPI EEPROM storage for the selected display mode
- 74HC164 serial-to-parallel interface used by the dot-matrix display

## Hardware

- NXP LPC2148 microcontroller board
- LED dot-matrix display and 74HC164 shift-register interface
- HC-05 Bluetooth serial module (or a UART terminal for wired testing)
- 25LC512 SPI EEPROM
- LM35 temperature sensor connected to an ADC input
- RTC peripheral (the main application uses the LPC21xx on-chip RTC)

The source uses LPC21xx register definitions and contains GPIO/peripheral setup in the driver files. Check those definitions and your board schematic before wiring; a complete pin-by-pin wiring diagram is not included in this repository.

## Repository layout

| Files | Purpose |
| --- | --- |
| `project_main.c` | Main integrated application and mode selection loop |
| `dot_matrix.c`, `dot_matrix.h` | Dot-matrix rendering, display modes, and text/time editing |
| `uart_interrupt.c`, `uart_interrupt.h` | Interrupt-driven UART input and menu handling |
| `rtc.c`, `rtc.h`, `rtc_defines.h` | RTC setup, read/write, and display helpers |
| `adc.c`, `adc.h`, `adc_defines.h` | ADC and LM35 temperature handling |
| `spi.c`, `spi.h`, `spi_defines.h` | SPI interface |
| `spi_eemprom.c`, `spi_eeprom.h`, `spi_eeprom_defines.h` | 25LC512 EEPROM operations (the source file is spelled `spi_eemprom.c`) |
| `sipo_74hc164.c`, `sipo_74hc164.h` | 74HC164 interface |
| `delay.c`, `delay.h`, `defines.h`, `types.h` | Shared timing, register helpers, and type definitions |
| `HC_05*.c`, `uart.c`, `lcd.c`, `fixed_string.c` and `*_main.c` | Additional peripheral examples and standalone/demo entry points |
| `Real-Time User-Interactive Wireless Dot-Matrix Display System.uvproj` | Keil µVision project file |

## Build

1. Install Keil µVision with the ARM toolchain/device support needed for the LPC2148.
2. Open `Real-Time User-Interactive Wireless Dot-Matrix Display System.uvproj`.
3. Select/configure the target for **LPC2148**, then review the source list and output settings.
4. Build the project in µVision and program the resulting image to the board using your LPC2148-compatible programmer.

**Project configuration note:** The checked-in `.uvproj` currently names **LPC2129** as its target, while this project uses LPC2148 hardware. Update the µVision target/device configuration to LPC2148 before relying on the build or programming settings. The C sources include `<LPC21xx.h>`; confirm that the installed toolchain's device headers and startup/linker settings match the LPC2148.

The repository contains multiple `main()` functions in demo files. Build the integrated application using `project_main.c` as the entry point and ensure standalone demo entry points are excluded from that target if the project configuration includes them.

## Operating the application

1. Power up the board and connect to the UART interface (or pair/connect over the HC-05 Bluetooth serial link).
2. Send `!` to display the menu and change the active mode.
3. Select a display mode:
   - `1` — fixed string
   - `2` — blinking string
   - `3` — scrolling string
   - `4` — display minutes/seconds
   - `5` — display RTC date/time information
   - `6` — LM35 temperature
4. Use `7` to edit display text and `8` to edit RTC date/time. Follow the prompts sent over UART.

The selected mode (`1`–`6`) is saved at EEPROM address `0x0001` and read during the main loop. Exact serial settings and module wiring should be taken from the source and adjusted to the board setup.


## COMPONENTS

1.LPC2148_MICROCONTROLLER_BOARD

![image alt](https://github.com/cheepunagaphanindra-cloud/Real-Time-Wireless-Dot-matrix-Display-System-/blob/fc8bdb45808c20b122cb626dfaf7ae980a1718c5/LPC2148_BOARD.png)

2.8X8 DOTMATRIX

![image alt](https://github.com/cheepunagaphanindra-cloud/Real-Time-Wireless-Dot-matrix-Display-System-/blob/a9edc9906c46679413ef8826d57e29bd03359272/8x8%20DOT%20MATRIX%20DISPLAY.jpeg)

3.HC-05_BLUETOOTH MODULE

![image alt](https://github.com/cheepunagaphanindra-cloud/Real-Time-Wireless-Dot-matrix-Display-System-/blob/c253580465d72f89be918203ab057903fc8a34e5/HC-05_BLUETOOTH_MODULE.jpg)

4.LM35_TEMPERATURE SENSOR

![image alt](https://github.com/cheepunagaphanindra-cloud/Real-Time-Wireless-Dot-matrix-Display-System-/blob/71fdb18b6fc2092125d11794e4b14a2b98ef06b9/LM35_TEMPERATURE_SENSOR.png)
