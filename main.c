/*
 * Project: Lab 5 - Functions and Parameters
 * Platform: Wokwi STM32 Nucleo
 * Description: Bare-Metal C implementation of Area Calculation
 * with Input Validation.
 */

#include "stm32c0xx.h"

// --- 1. THE FUNCTION (The Core Assignment) ---
// Requirement: Calculate area only if length & width are >= 3 and <= 20.
// Otherwise, return 0.
unsigned long Calc_Area(unsigned long length, unsigned long width) {
    unsigned long result;

    // Check strict constraints
    if (length < 3 || length > 20) {
        return 0; // Invalid Length
    }
    if (width < 3 || width > 20) {
        return 0; // Invalid Width
    }

    // If we get here, inputs are valid
    result = length * width;
    return result;
}

// --- Helper: Simple Delay ---
void delay_ms(volatile uint32_t count) {
    while (count--) { }
}

// --- Main Program (The Test Bench) ---
int main(void) {
    // 1. Hardware Setup (Enable GPIOA for LEDs)
    RCC->IOPENR |= (1 << 0); 
    // Set PA5 (Red) and PA7 (Green) to Output (01)
    GPIOA->MODER &= ~((3 << 10) | (3 << 14)); 
    GPIOA->MODER |=  ((1 << 10) | (1 << 14)); 

    // Variables for Testing
    unsigned long test_length;
    unsigned long test_width;
    unsigned long area;

    while (1) {
        // --- TEST CASE 1: Valid Inputs (5 x 5) ---
        // Expected: Area = 25, Green LED should blink
        test_length = 5;
        test_width = 5;
        
        area = Calc_Area(test_length, test_width);

        if (area == 25) {
            // PASS: Blink Green
            GPIOA->ODR |= (1 << 7);  // Green ON
            delay_ms(1000000);
            GPIOA->ODR &= ~(1 << 7); // Green OFF
        } else {
            // FAIL: Blink Red (Error)
            GPIOA->ODR |= (1 << 5);  // Red ON
            delay_ms(1000000);
            GPIOA->ODR &= ~(1 << 5); // Red OFF
        }

        delay_ms(1000000); // Pause between tests

        // --- TEST CASE 2: Invalid Input (1 x 5) ---
        // Expected: Area = 0, Red LED should blink (indicating "Invalid Input" logic worked)
        test_length = 1; // Too small!
        test_width = 5;

        area = Calc_Area(test_length, test_width);

        if (area == 0) {
            // PASS: Logic correctly caught the error! Blink Red to show "Invalid Input detected"
            GPIOA->ODR |= (1 << 5);  // Red ON
            delay_ms(500000);        // Fast blink
            GPIOA->ODR &= ~(1 << 5); // Red OFF
            delay_ms(500000);
            GPIOA->ODR |= (1 << 5); 
            delay_ms(500000);
            GPIOA->ODR &= ~(1 << 5); 
        } else {
            // FAIL: It calculated an area for bad input! Blink Green (Error)
            GPIOA->ODR |= (1 << 7);
            delay_ms(1000000);
            GPIOA->ODR &= ~(1 << 7);
        }

        delay_ms(2000000); // Wait before repeating
    }
}