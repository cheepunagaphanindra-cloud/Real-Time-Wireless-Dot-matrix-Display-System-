/*-------------------------------------------------------------------
File: sipo_74hc164.c
Purpose: Configure GPIO pins and shift eight-bit values to four
         74HC164 serial-in, parallel-out shift registers.
---------------------------------------------------------------------*/

// Include LPC21xx peripheral register definitions
#include <LPC21xx.H>

// Include bit-manipulation helper macros
#include "defines.h"

// Include project-specific type definitions
#include "types.h"

// Include delay function declarations
#include "delay.h"

//-----------------------------------------------------------
// Shift-register signal pin definitions
// Purpose: Assign one data and one clock pin to each register
//-----------------------------------------------------------

// Data input pin for shift register 1
#define SIN_1 16

// Clock pin for shift register 1
#define CP_1  17

// Data input pin for shift register 2
#define SIN_2 18

// Clock pin for shift register 2
#define CP_2  19

// Data input pin for shift register 3
#define SIN_3 20

// Clock pin for shift register 3
#define CP_3  21

// Data input pin for shift register 4
#define SIN_4 22

// Clock pin for shift register 4
#define CP_4  23

//-----------------------------------------------------------
// Function: Init_SIPO
// Purpose : Configure all shift-register data and clock pins
//           as GPIO outputs
//-----------------------------------------------------------
void Init_SIPO()
{
    // Configure the first shift-register data pin as an output
    SETBIT(IODIR1, SIN_1);

    // Configure the first shift-register clock pin as an output
    SETBIT(IODIR1, CP_1);

    // Configure the second shift-register data pin as an output
    SETBIT(IODIR1, SIN_2);

    // Configure the second shift-register clock pin as an output
    SETBIT(IODIR1, CP_2);

    // Configure the third shift-register data pin as an output
    SETBIT(IODIR1, SIN_3);

    // Configure the third shift-register clock pin as an output
    SETBIT(IODIR1, CP_3);

    // Configure the fourth shift-register data pin as an output
    SETBIT(IODIR1, SIN_4);

    // Configure the fourth shift-register clock pin as an output
    SETBIT(IODIR1, CP_4);
}

//-----------------------------------------------------------
// Function: SIPO_74HC164_1
// Purpose : Shift one byte, most-significant bit first,
//           into shift register 1
//-----------------------------------------------------------
void SIPO_74HC164_1(u8 ch)
{
    // Index used to send the eight bits
    u8 i;

    // Send all eight bits of the byte
    for (i = 0; i < 8; i++)
    {
        // Put the next most-significant-first data bit on SIN_1
        WRITEBIT(IOPIN1, SIN_1, ((ch >> (7 - i)) & 1));

        // Drive the shift-register clock low
        IOCLR1 = 1 << CP_1;

        // Hold the clock low briefly
        delay_us(1);

        // Drive the shift-register clock high to shift in the bit
        IOSET1 = 1 << CP_1;

        // Hold the clock high briefly
        delay_us(1);
    }
}

//-----------------------------------------------------------
// Function: SIPO_74HC164_2
// Purpose : Shift one byte, most-significant bit first,
//           into shift register 2
//-----------------------------------------------------------
void SIPO_74HC164_2(u8 ch)
{
    // Index used to send the eight bits
    u8 i;

    // Send all eight bits of the byte
    for (i = 0; i < 8; i++)
    {
        // Put the next most-significant-first data bit on SIN_2
        WRITEBIT(IOPIN1, SIN_2, ((ch >> (7 - i)) & 1));

        // Drive the shift-register clock low
        IOCLR1 = 1 << CP_2;

        // Hold the clock low briefly
        delay_us(1);

        // Drive the shift-register clock high to shift in the bit
        IOSET1 = 1 << CP_2;

        // Hold the clock high briefly
        delay_us(1);
    }
}

//-----------------------------------------------------------
// Function: SIPO_74HC164_3
// Purpose : Shift one byte, most-significant bit first,
//           into shift register 3
//-----------------------------------------------------------
void SIPO_74HC164_3(u8 ch)
{
    // Index used to send the eight bits
    u8 i;

    // Send all eight bits of the byte
    for (i = 0; i < 8; i++)
    {
        // Put the next most-significant-first data bit on SIN_3
        WRITEBIT(IOPIN1, SIN_3, ((ch >> (7 - i)) & 1));

        // Drive the shift-register clock low
        IOCLR1 = 1 << CP_3;

        // Hold the clock low briefly
        delay_us(1);

        // Drive the shift-register clock high to shift in the bit
        IOSET1 = 1 << CP_3;

        // Hold the clock high briefly
        delay_us(1);
    }
}

//-----------------------------------------------------------
// Function: SIPO_74HC164_4
// Purpose : Shift one byte, most-significant bit first,
//           into shift register 4
//-----------------------------------------------------------
void SIPO_74HC164_4(u8 ch)
{
    // Index used to send the eight bits
    u8 i;

    // Send all eight bits of the byte
    for (i = 0; i < 8; i++)
    {
        // Put the next most-significant-first data bit on SIN_4
        WRITEBIT(IOPIN1, SIN_4, ((ch >> (7 - i)) & 1));

        // Drive the shift-register clock low
        IOCLR1 = 1 << CP_4;

        // Hold the clock low briefly
        delay_us(1);

        // Drive the shift-register clock high to shift in the bit
        IOSET1 = 1 << CP_4;

        // Hold the clock high briefly
        delay_us(1);
    }
}