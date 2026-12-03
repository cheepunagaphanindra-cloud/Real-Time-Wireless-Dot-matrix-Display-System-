/*-------------------------------------------------------------------
File: delay.h
Purpose: Declare the software delay functions used by the project.
---------------------------------------------------------------------*/

// Include the project type definition used by the delay function parameters
#include "types.h"

//-----------------------------------------------------------
// Function: delay_us
// Purpose : Declare the microsecond delay function
//-----------------------------------------------------------
void delay_us(u32);

//-----------------------------------------------------------
// Function: delay_ms
// Purpose : Declare the millisecond delay function
//-----------------------------------------------------------
void delay_ms(u32);

//-----------------------------------------------------------
// Function: delay_s
// Purpose : Declare the second delay function
//-----------------------------------------------------------
void delay_s(u32);