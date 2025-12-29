# Lab 5: C Functions and Validation Logic

## Overview
This project ports "Lab 5: Functions in C" from the UT Austin Embedded Systems course to the STM32 Nucleo platform. It demonstrates modular programming, parameter passing, and input validation.

## Technical Implementation
* **Function:** `Calc_Area(length, width)` implements the core business logic.
* **Validation:** Inputs must be `3 <= x <= 20`. Returns `0` for invalid inputs.
* **Unit Testing:** Implemented a bare-metal test bench in `main()` that automatically verifies:
    * Valid inputs trigger a Green LED (Success).
    * Invalid inputs trigger a Red LED (Error Rejection).

## Skills Demonstrated
* C Programming (Functions, Parameters, Return Types).
* Conditional Logic (`if/else`, logical `OR`, `AND`).
* Bare-Metal GPIO Output for visual debugging.