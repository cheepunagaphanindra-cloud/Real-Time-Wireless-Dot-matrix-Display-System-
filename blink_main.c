/*-------------------------------------------------------------------
File: blink_main.c
Purpose: Standalone dot-matrix display example that alternates
         between displaying "ARIF" and "MAHI".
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
// Purpose : Initialize the display hardware and repeatedly
//           alternate between two fixed strings
//-----------------------------------------------------------
int main()
{
    // Initialize the 74HC164 shift-register interface
    Init_SIPO();

    // Initialize the dot-matrix display anodes
    Init_dotmatrix_anodes();

    // Repeat the display sequence continuously
    while (1)
    {
        // Display the string "ARIF" for the requested duration
        display_str("ARIF", 500);

        // Turn off the display rows
        CLEARBYTE(IOCLR0, 0xFF);   // Clear the lower eight output bits

        // Keep the display off briefly before showing the next string
        delay_ms(300);

        // Display the string "MAHI" for the requested duration
        display_str("MAHI", 500);

        // Turn off the display rows
        CLEARBYTE(IOCLR0, 0xFF);

        // Keep the display off briefly before repeating the sequence
        delay_ms(300);
    }
}