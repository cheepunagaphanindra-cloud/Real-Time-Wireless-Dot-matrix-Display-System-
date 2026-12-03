/*-------------------------------------------------------------------
File: scrolling_main.c
Purpose: Standalone scrolling-text demonstration. Initializes the
         display hardware and repeatedly moves a message through the
         four-character display window.
---------------------------------------------------------------------*/

// Include LPC21xx register definitions
#include <LPC21xx.H>

// Include dot-matrix driver declarations; this header is not in the listed repository files
#include "dotmatrix_driver.h"

// Include 74HC164 shift-register function declarations
#include "sipo_74hc164.h"

// Debug option; currently disabled
//#define DBUG

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize the display and continuously scroll
//           the sample message
//-----------------------------------------------------------
int main()
{
    // Index used to select each starting position in the message
    u8 i;

    // Message with leading and trailing spaces for scrolling padding
    u8 user_str[] = "   V25HE4 BATCH IS TOOO GOOD BATCH!   ";

    // Initialize the 74HC164 shift-register interface
    Init_SIPO();

    // Initialize the dot-matrix row pins
    Init_dotmatrix_anodes();

    // Repeat the scrolling sequence continuously
    while (1)
    {
        // Move the four-character display window through the message
        for (i = 0; i < 38 - 3; i++)
        {
            // Display four characters beginning at the current position
            display_str(user_str + i, 10);
        }
    }
}