/*-------------------------------------------------------------------
File: sipo_74hc164.h
Purpose: Define display-module identifiers and declare the
         initialization and data-shift functions for the 74HC164 chips.
---------------------------------------------------------------------*/

// Prevent this header from being included more than once
#ifndef SIPO_74HC164_H
#define SIPO_74HC164_H

// Include the type definition used by the shift-register functions
#include "types.h"

//-----------------------------------------------------------
// Dot-matrix module identifiers
//-----------------------------------------------------------

// Identifier for dot-matrix module 1
#define DM1 1

// Identifier for dot-matrix module 2
#define DM2 2

// Identifier for dot-matrix module 3
#define DM3 3

// Identifier for dot-matrix module 4
#define DM4 4

//-----------------------------------------------------------
// Shift-register function declarations
//-----------------------------------------------------------

// Declare the function that configures the SIPO GPIO pins
void Init_SIPO(void);

// Declare the function that sends a byte to shift register 1
void SIPO_74HC164_1(u8);

// Declare the function that sends a byte to shift register 2
void SIPO_74HC164_2(u8);

// Declare the function that sends a byte to shift register 3
void SIPO_74HC164_3(u8);

// Declare the function that sends a byte to shift register 4
void SIPO_74HC164_4(u8);

// End the multiple-inclusion guard
#endif