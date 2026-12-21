# Robot and Device Firmware Intern | Sensor Node Firmware in C: Tick, Driver, Ring Buffer, Scheduler, Watchdog and a Cortex-M3 Run in QEMU

A practice project built from four internship postings for firmware on real machines. Waymo's 2027 Summer Intern, Embedded Software Engineer prefers experience with microcontrollers such as ARM Cortex-M, bare-metal environments or RTOS. Figure AI's Firmware Engineering Intern asks for low level software on bare-metal systems and RTOS. Skydio's Embedded Software Engineer Intern team writes bare metal and RTOS code for STM32 microcontrollers. Samsara's Firmware Engineer Co-Op asks for bare metal and RTOS-based systems such as Zephyr or FreeRTOS. You build the firmware for a small temperature sensor node in plain C, one layer at a time: a 1 ms tick, a register-level driver, a ring buffer between an interrupt and the main loop, a cooperative scheduler with budgets, an integer filter, fault detection and a watchdog. A simulated board lets every step run on your computer, and the last step cross-compiles the same source for an STM32F205 (Cortex-M3) and runs it in QEMU. The sensor is always simulated, and the project says so where it matters.

Built step-by-step with [KhwajaLabs Build](https://khwajalabs.com).

## Stack
- C
- Make
- ARM Cortex-M3
- arm-none-eabi-gcc
- QEMU
- Bare metal
