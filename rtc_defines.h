/*-------------------------------------------------------------------
File: rtc_defines.h
Purpose: Define oscillator and peripheral clock values, RTC
         prescaler calculations, and RTC control-register bits.
---------------------------------------------------------------------*/

// Prevent this header from being included more than once
#ifndef RTC_DEFINES_H
#define RTC_DEFINES_H

//-----------------------------------------------------------
// System clock and peripheral clock macros
//-----------------------------------------------------------

// Main oscillator frequency set to 12 MHz
#define FOSC 12000000

// CPU clock frequency, calculated as five times the oscillator frequency
#define CCLK (5 * FOSC)

// Peripheral clock frequency, calculated as one quarter of the CPU clock
#define PCLK (CCLK / 4)

//-----------------------------------------------------------
// RTC prescaler macros
//-----------------------------------------------------------

// Calculate the integer prescaler value for a 32.768 kHz RTC clock
#define PREINT_VAL ((PCLK / 32768) - 1)

// Calculate the fractional prescaler value for a 32.768 kHz RTC clock
#define PREFRAC_VAL (PCLK - (PREINT_VAL + 1) * 32768)

//-----------------------------------------------------------
// Bit masks for the RTC Clock Control Register (CCR)
//-----------------------------------------------------------

// Bit 0 enables the RTC
#define RTC_ENABLE (1 << 0)

// Bit 1 resets the RTC
#define RTC_RESET  (1 << 1)

// Bit 4 selects the RTC clock source
#define RTC_CLKSRC (1 << 4)

// LPC2148-specific RTC setup option; currently disabled
//#define _LPC2148

// End the multiple-inclusion guard
#endif