/*-------------------------------------------------------------------
File: fixed_string.h
Purpose: Declare the shift-register initialization and
         dot-matrix string display functions.
---------------------------------------------------------------------*/

// Prevent this header from being included more than once
#ifndef DOTMATRIX_DRIVER_H
#define DOTMATRIX_DRIVER_H

// Include project-specific types used by the function declarations
#include "types.h"

//-----------------------------------------------------------
// Function: Init_SIPO
// Purpose : Declare the 74HC164 shift-register initialization function
//-----------------------------------------------------------
void Init_SIPO(void);

//-----------------------------------------------------------
// Function: Init_dotmatrix
// Purpose : Declare the dot-matrix initialization function
//-----------------------------------------------------------
void Init_dotmatrix(void);

//-----------------------------------------------------------
// Function: display_str
// Purpose : Declare the string display function; parameters
//           are a string pointer and a duration value
//-----------------------------------------------------------
void display_str(u8 *, u32);

//-----------------------------------------------------------
// Function: scroll_string
// Purpose : Declare the string scrolling function
//-----------------------------------------------------------
void scroll_string(u8 *);

// End the multiple-inclusion guard
#endif