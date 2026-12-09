
# STM32F103 Bare-Metal Timer

A standalone countdown timer based on the STM32F103C8T6
microcontroller, featuring an SSD1306 OLED display,
a rotary encoder and hardware timer interrupts.

The firmware is written in C using direct register access
without the STM32 HAL or LL libraries.

## Features

- Adjustable countdown from 00:00 to 59:59.
- Independent minutes and seconds adjustment.
- Rotary encoder input using hardware encoder mode.
- Dedicated countdown start button.
- Blinking indication of the selected time digits.
- Visual indication of countdown completion.
- Interrupt-driven countdown and display blinking.
- Software debouncing of the encoder push button.
- Hardware debouncing of the start button.
- Custom SSD1306 graphics and I2C drivers.
- Doxygen API documentation.

## Hardware

- STM32F103C8T6 (Blue Pill)
- SSD1306 OLED display (128x64, I2C)
- KY-040 rotary encoder
- Push button with an external RC debounce circuit
- ST-Link programmer/debugger
- Active buzzer module (planned)

## Pin Configuration

| Component | Signal | STM32 Pin |
|-----------|--------|-----------|
| SSD1306 | SCL | PB6 |
| SSD1306 | SDA | PB7 |
| KY-040 | CLK | PA0 |
| KY-040 | DT | PA1 |
| KY-040 | SW | PA3 |
| Start button | Signal | PA2 |

## Peripheral Configuration

| Peripheral | Purpose |
|------------|---------|
| I2C1 | Communication with the SSD1306 display |
| TIM2 | Rotary encoder interface |
| TIM3 | Countdown timer (1000 ms) |
| TIM4 | Display blinking (500 ms) |
| SysTick | Millisecond time base, delays and timeouts |
| GPIO | Button input and peripheral configuration |

## Operating Modes

The application implements four operating modes:

| Mode | Description |
|------|-------------|
| Minutes adjustment | Adjusts the minutes value |
| Seconds adjustment | Adjusts the seconds value |
| Active countdown | Decrements the remaining time |
| Countdown completion | Indicates that the countdown has finished |

## Controls

- Rotate the encoder clockwise to increase the selected value.
- Rotate the encoder counterclockwise to decrease the selected value.
- Press the encoder push button to switch between minutes and seconds.
- Press the start button to start the countdown.
- Press the encoder push button during the countdown to stop it.
- Press the encoder push button to dismiss the completion indication.

## Project Structure

```text
stm32f103-baremetal-timer/
├── Inc/
│   ├── btn.h
│   ├── i2c.h
│   ├── ky040.h
│   ├── ssd1306.h
│   ├── systick.h
│   └── timers.h
├── Src/
│   ├── btn.c
│   ├── i2c.c
│   ├── ky040.c
│   ├── ssd1306.c
│   ├── systick.c
│   └── timers.c
├── RTE/
├── main.c
├── stm32f103_timer.uvprojx
└── README.md
```

## Software Modules

| Module | Description |
|--------|-------------|
| I2C | Register-level I2C communication driver |
| SSD1306 | OLED display driver and graphics primitives |
| KY040 | Rotary encoder configuration |
| Timers | General-purpose hardware timer management |
| Button | GPIO button configuration and state detection |
| SysTick | System tick counter and millisecond delays |
| Main | Application logic and operating modes |

## Architecture

The firmware uses a bare-metal superloop architecture
combined with hardware interrupts.

Hardware timers generate periodic events for countdown
processing and display blinking.

Interrupt handlers update the countdown state and set
event flags, while display rendering and I2C communication
are performed in the main application loop.

Peripheral drivers are implemented as separate modules
to simplify maintenance and reuse in other STM32 projects.

## Development Environment

- Keil MDK / µVision
- ARM Compiler 6
- CMSIS
- STM32F1 Device Family Pack
- ST-Link

## Build and Flash

1. Clone the repository.
2. Open `stm32f103_timer.uvprojx` in Keil µVision.
3. Install the required STM32F1 Device Family Pack.
4. Build the project.
5. Connect the ST-Link programmer.
6. Download the firmware to the microcontroller.

## Documentation

Public driver interfaces and application functions
are documented using Doxygen.

## Project Status

The countdown timer is currently functional.

Planned improvements:

- [ ] Audible countdown completion indication.
- [ ] Application code refactoring.
- [ ] Battery-powered operation.
- [ ] Custom PCB.
- [ ] Custom 3D-printed enclosure.

## Project Goals

The primary goal of this project is to explore
bare-metal embedded software development, peripheral
configuration and hardware interaction without relying
on high-level hardware abstraction libraries.
