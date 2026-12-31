# WhyReset

Crash reports that survive the reset, for Cortex-M firmware.

**Status:** work in progress.

## The problem

A device fails at a customer's home, resets itself and keeps working.
Nobody knows what happened, and the failure cannot be reproduced in the lab.

## What version 1 will do

1. When the firmware crashes, save what is needed to find out what happened.
2. Keep that report across the reset.
3. At boot, if there is a report, send it over the serial port. If there is none, report nothing.
4. Detect when the program hangs.
5. Translate the addresses in the report into source file and line, with a tool on the PC.

Out of scope for version 1: real hardware, an RTOS, sending reports over a network, and storing more than one report.

## Platform and constraints

- Arm Cortex-M3, emulated with QEMU (`mps2-an385` board).
- C++17 and C17, built with CMake and GCC (`arm-none-eabi`).
- MISRA C++:2023 and MISRA C:2025 as a guide, with no claim of compliance.
- No dynamic memory and no C++ exceptions.
- If WhyReset itself fails, the device must still reset.

## Roadmap

- [ ] Boot on QEMU, print over the UART and trigger CPU faults
- [ ] Crash report that survives the reset (v0.1)
- [ ] Hang detection with the watchdog
- [ ] Host tool for file and line, and tests running in CI
