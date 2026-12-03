/*-------------------------------------------------------------------
File: delay.c
Purpose: Provide software busy-wait delay functions for microseconds,
         milliseconds, and seconds.
---------------------------------------------------------------------*/

// Include the project type definition for u32
#include "types.h"

//-----------------------------------------------------------
// Function: delay_us
// Purpose : Create an approximate delay in microseconds
//-----------------------------------------------------------
void delay_us(u32 tdly)
{
    // Scale the requested duration into loop iterations
    tdly *= 12;

    // Count down until the loop counter reaches zero
    while (tdly--);
}

//-----------------------------------------------------------
// Function: delay_ms
// Purpose : Create an approximate delay in milliseconds
//-----------------------------------------------------------
void delay_ms(u32 tdly)
{
    // Scale the requested duration into loop iterations
    tdly *= 12000;

    // Count down until the loop counter reaches zero
    while (tdly--);
}

//-----------------------------------------------------------
// Function: delay_s
// Purpose : Create an approximate delay in seconds
//-----------------------------------------------------------
void delay_s(u32 tdly)
{
    // Scale the requested duration into loop iterations
    tdly *= 12000000;

    // Count down until the loop counter reaches zero
    while (tdly--);
}