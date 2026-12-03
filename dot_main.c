/*-------------------------------------------------------------------
File: dot_main.c
Purpose: Standalone scrolling-text demonstration for the dot-matrix
         display, with optional display tests enabled by DEBUG.
---------------------------------------------------------------------*/

// Include LPC21xx register definitions
#include <LPC21xx.H>

// Optional dot-matrix driver header; currently disabled
//#include "dotmatrix_driver.h"

// Include 74HC164 shift-register function declarations and module identifiers
#include "sipo_74hc164.h"

// Include project-specific type definitions
#include "types.h"

// Declare the function that initializes the SIPO interface
void Init_SIPO(void);

// Declare the function that configures the dot-matrix row pins
void Init_dotmatrix_anodes(void);

// Declare the function that displays one character on a selected module
void display_char(u8 ch, u32 delay, u8);

// The original commented-out example call is retained
//display_str(user_str+i,);

// Declare the function that displays four characters from a string
void display_str(u8 *str, u32 delay);

// Debug macro definition; currently disabled
//#define DBUG

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize the display and scroll a message
//           across the dot-matrix modules
//-----------------------------------------------------------
int main()
{
    // Index used to select successive positions in the scrolling message
    u8 i;

    // Message to be displayed; spaces provide padding around the text
    u8 user_str[] = "   V25HE4 BATCH IS TOOO GOOD BATCH!   ";

    // Initialize the 74HC164 shift-register interface
    Init_SIPO();

    // Configure the dot-matrix row pins as outputs
    Init_dotmatrix_anodes();

    // Repeat the display operation continuously
    while (1)
    {
        // Include these display tests only when DEBUG is defined
        #ifdef DEBUG

        // Display 'A' on display module 1
        display_char('A', 500, DM1);

        // Display 'V' on display module 3
        display_char('V', 500, DM3);

        // Display 'H' on display module 2
        display_char('H', 500, DM2);

        // Display 'Z' on display module 4
        display_char('Z', 500, DM4);

        // Display "HELP" across the modules
        display_str("HELP", 500);

        // Display "LUCK" across the modules
        display_str("LUCK", 500);

        // Display "LOCK" across the modules
        display_str("LOCK", 500);

        // End the optional DEBUG-only display tests
        #endif

        // Move through the message, displaying four characters at a time
        for (i = 0; i < 38 - 3; i++)
        {
            // Display the four-character window starting at position i
            display_str(user_str + i, 10);
        }
    }
}