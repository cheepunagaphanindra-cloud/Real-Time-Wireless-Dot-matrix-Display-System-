/*-------------------------------------------------------------------
File: fixed_main.c
Purpose: Standalone fixed-string display example. Initializes the
         display hardware and repeatedly displays "ARIF".
---------------------------------------------------------------------*/

// Include LPC21xx register definitions
#include <LPC21xx.H>

// Include fixed-string display function declarations
#include "fixed_string.h"

// Include 74HC164 shift-register function declarations
#include "sipo_74hc164.h"

// Debug option; currently disabled
//#define DBUG

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize the display hardware and continuously
//           display a fixed string
//-----------------------------------------------------------
int main()
{
    // Initialize the 74HC164 shift-register interface
    Init_SIPO();

    // Initialize the dot-matrix display
    Init_dotmatrix();

    // Repeat the display operation continuously
    while (1)
    {
        // Display the string "ARIF" for the requested duration
        display_str("IRON", 500);

        // Example call for displaying "MAHI"; currently disabled
        //display_str("MAHI", 500);
    }
}