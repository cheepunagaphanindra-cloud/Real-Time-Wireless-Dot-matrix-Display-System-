/*-------------------------------------------------------------------
File: HC_05_main.c
Purpose: Initialize the dot-matrix display and UART0, then select
         fixed, blinking, or scrolling text modes from received
         UART characters.
---------------------------------------------------------------------*/

// Include LPC21xx peripheral register definitions
#include <LPC21xx.h>

// Include dot-matrix and shift-register function declarations
#include "fixed_string.h"

// Include UART function declarations
#include "uart.h"

// Declare the function that sends the UART menu
void UART_SendMenu(void);

// Declare the fixed-string display function
void fixed_string(void);

// Declare the blinking-string display function
void blinking_string(void);

// Declare the scrolling-string display function
void scrolling_string(void);

// Refer to the received character variable defined in another source file
extern char rx_data;

// Example transmit-index declaration retained as a comment
//extern int tx_index = 0;

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize display and UART hardware, then
//           respond to received menu and mode characters
//-----------------------------------------------------------
int main()
{
    // Initialize the 74HC164 shift-register interface
    Init_SIPO();

    // Initialize the dot-matrix display
    Init_dotmatrix();

    // Initialize UART0 for serial communication
    UART0_Init();

    // Continuously check for received UART characters
    while (1)
    {
        // Send the menu when the user transmits '!'
        if (rx_data == '!')
        {
            // Start sending the UART menu
            UART_SendMenu();

            // Clear the received character after handling it
            rx_data = 0;
        }

        // Select fixed-string mode when the user transmits '1'
        if (rx_data == '1')
        {
            // Display the fixed sample string
            fixed_string();

            // Optional menu resend is currently disabled
            //UART_SendMenu();

            // Clear the received character after handling it
            rx_data = 0;
        }

        // Select blinking-string mode when the user transmits '2'
        if (rx_data == '2')
        {
            // Display the blinking sample string
            blinking_string();

            // Optional menu resend is currently disabled
            //UART_SendMenu();

            // Clear the received character after handling it
            rx_data = 0;
        }

        // Select scrolling-string mode when the user transmits '3'
        if (rx_data == '3')
        {
            // Display the scrolling sample message
            scrolling_string();

            // Optional menu resend is currently disabled
            //UART_SendMenu();

            // Clear the received character after handling it
            rx_data = 0;
        }
    }
}