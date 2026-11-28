# Embedded Systems Learning Portfolio

This repository documents my development in embedded programming and microprocessor architecture through university coursework and hands-on microcontroller exercises. It includes a mix of C and ARM Assembly source, STM32CubeIDE/CubeMX project files, and selected firmware support files.

## About Me

I am a Computer Engineering student at Embry-Riddle Aeronautical University, expected to graduate in May 2029. This is a learning portfolio: some projects extend instructor-provided starter code, generated STM32 project files, or course frameworks. The repository does not claim that every line was written independently or that every exercise is complete.

## Hardware and Development Environment

The project configurations target STM32F412 and STM32G431 microcontrollers. The archive includes STM32CubeIDE project metadata, `.ioc` files used with STM32CubeMX, STM32 HAL/CMSIS sources, ARM Cortex-M startup and assembly files, and Renode scripts for selected projects.

UART exercises show console input and output through a serial interface. The archive does not include a PuTTY session/configuration, so PuTTY is not listed as a verified project tool. Hardware testing results are not included in the archive.

## Learning Topics

The source and project files provide examples or coursework scaffolding for:

- Embedded C and ARM Assembly
- Bitwise operations, register-level memory access, and load/store instructions
- GPIO input/output and direct STM32 register access
- UART input/output and interrupt callbacks
- Timers, timer callbacks, and PWM output
- Pseudo-random noise (PRN) generation and logic-level sampling
- Accelerometer and gyroscope data paths using an LSM6DSO motion-sensor driver
- STM32CubeIDE project setup and firmware debugging exercises

Some areas appear as partial assignment scaffolds. The project notes call those out instead of presenting them as finished implementations.

## Featured Coursework

### Bit Reversal

The `fi4b_bit_reversal` project contains C implementations of bit-reversal routines, including iterative and mask-based approaches, alongside ARM Assembly source. It provides practice translating bit manipulation into register-level operations. Some assembly routines remain stubs in the archived source.

### Load and Store Operations

The `ge4a_load_n_store` project contains C examples for modifying integer values through pointers, copying strings, and summing absolute array values. The ARM Assembly file contains placeholder routines that return without implementing those operations, so the assembly translations are presented as unfinished coursework.

### String Case Conversion

The `cb4a_str_case_cvt` project demonstrates converting a string to uppercase in C and to lowercase in ARM Assembly. The source shows the C uppercase function and an implemented assembly lowercase routine, together with CubeMX/CubeIDE project variants.

### GPIO Register Access

The `de2f_direct_gpio_reg_access` project configures GPIO input/output pins through STM32 register fields, reads an input pin, and toggles LED outputs. It illustrates register masks and the `MODER`, `PUPDR`, `IDR`, and `ODR` registers.

### UART Redirection

The `cc1s_uart_redirect` and `cc4d_hello_from_uart` projects demonstrate serial console output and input. The redirect example prints a greeting, reads a name, and maps `~` characters to spaces before responding. Project files include UART configuration and output redirection support.

### PRN Generation

The `dk5u_prn_generation_in_c` project builds a pseudo-random sequence from a shift register and polynomial tap positions. Its source also includes timer and UART callbacks, providing practice with bit operations and interrupt-driven firmware flow.

### Logic Analyzer Exercise

The `de5d_logic_analyzer` project samples three GPIO logic values at intervals and prints the resulting channels over UART. The code demonstrates GPIO register reads, packed sample storage, and time-based sampling.

### Accelerometer and Gyroscope Exercises

The `dq6b_acc_gyro_z` project includes an LSM6DSO motion-sensor driver and separate accelerometer and gyroscope-Z applications. The accelerometer path initializes the IMU and reads three axes. The gyroscope-Z application defaults to simulation-only mode in the archived source; it explicitly states that this mode does not take physical measurements.

### LED Control and PWM

The `dm5d_led_candle` project uses timer PWM compare values to control LED brightness. It includes deterministic and randomized candle-state logic and accepts UART commands to switch modes and choose brightness levels.

### Additional ARM Assembly and Debugging Exercises

- `fo4b_ccs_n_cond_branch` and the Lab 10 load/store macro project contain additional ARM Assembly practice. The conditional-branch project includes partial scaffolding.
- `ce5d_debug_fib-f412` is a Fibonacci firmware debugging exercise. Its archived application contains explicit `Add your code here` placeholders, so it is shown as an incomplete exercise snapshot.
- `ci5d_more_cubeide` contains additional STM32CubeIDE/C coursework.

## Development and Debugging

The archive contains projects configured for STM32CubeIDE and multiple exercises that use instructor-provided frameworks, generated STM32 setup code, and starter implementations. I worked with those project structures and modified coursework source files. The Fibonacci debugging exercise is present, but the archive does not include debugger-session records or notes that verify specific breakpoint, stepping, or register-inspection sessions; this README does not claim those results.

## Future Learning

I plan to build more firmware independently, deepen my understanding of interrupt-driven design and hardware interfaces, and continue learning how to structure, document, and debug embedded systems projects.

## Repository Layout

- `coursework/arm-assembly/` — bit reversal, load/store, string case conversion, conditional branching, and load/store macros
- `coursework/c-programming/` — firmware debugging and additional CubeIDE exercises
- `coursework/gpio-and-register-access/` — direct GPIO register access
- `coursework/uart-and-serial-communication/` — UART output and redirection exercises
- `coursework/timers-interrupts-and-pwm/` — LED PWM coursework
- `coursework/signal-processing-and-logic/` — PRN, logic-analyzer, and motion-sensor exercises
- `documentation/` — portfolio curation notes
- `resources/` — notes on the project dependencies and archive contents

See [coursework notes](documentation/coursework-notes.md) and [archive curation notes](documentation/archive-scope.md) for status and inclusion details.
