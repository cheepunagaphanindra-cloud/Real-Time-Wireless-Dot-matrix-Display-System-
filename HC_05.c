/*-------------------------------------------------------------------
File: HC_05.c
Purpose: Provide UART0 interrupt handling and menu-controlled
         fixed, blinking, and scrolling dot-matrix examples.
---------------------------------------------------------------------*/

// Include LPC21xx peripheral register definitions
#include <LPC21xx.h>

// Include dot-matrix function declarations and project types
#include "fixed_string.h"

// Include register helper macros
#include "defines.h"

// Include delay function declarations
#include "delay.h"

// Store the latest UART-received character
char rx_data = 0;

// Track the current character position in the menu string
int tx_index = 0;

// Menu text sent to the user over UART
char menu[] =
"\r\n------ DOT MATRIX MENU ------\r\n"
"1. FIXED STRING\r\n"
"2. FIXED STRING WITH BLINKING\r\n"
"3. STRING WITH SCROLLING\r\n"
"4. TIME DISPLAY\r\n"
"5. RTC DISPLAY WITH SCROLLING\r\n"
"6. TEMPERATURE DISPLAY\r\n"
"7. TEXT EDIT MODE\r\n"
"8. TIME EDIT MODE\r\n"
"9. EXIT\r\n"
"Enter Choice:\r\n";

//-----------------------------------------------------------
// Function: UART0_ISR
// Purpose : Handle UART0 receive and transmit interrupts
//-----------------------------------------------------------
void UART0_ISR(void) __irq
{
    // Store the UART interrupt identification register value
    unsigned int iir;

    // Read the interrupt identification register
    iir = U0IIR;

    // Check whether the interrupt is a receive-data interrupt
    // RX interrupt
    if ((iir & 0x04) == 0x04)
    {
        // Read the received character from the UART receive buffer
        rx_data = U0RBR;
    }

    // Check whether the interrupt is a transmit-holding-register-empty interrupt
    // TX interrupt
    if ((iir & 0x02) == 0x02)
    {
        // Send the next menu character if the menu has not ended
        if (menu[tx_index] != '\0')
        {
            // Write the current menu character to UART and advance the index
            U0THR = menu[tx_index++];
        }
    }

    // Acknowledge completion of the interrupt to the VIC
    VICVectAddr = 0;
}

//-----------------------------------------------------------
// Function: fixed_string
// Purpose : Display a fixed sample string on the dot matrix
//-----------------------------------------------------------
void fixed_string()
{
    // Display "ARIF" for the requested duration
    display_str("ARIF", 500);
}

//-----------------------------------------------------------
// Function: blinking_string
// Purpose : Display a sample string, turn off the rows,
//           and wait before returning
//-----------------------------------------------------------
void blinking_string()
{
    // Display "ARIF"
    display_str("ARIF", 500);

    // Turn off the display
    CLEARBYTE(IOCLR0, 0xFF);   // Clear the lower eight output bits (rows off)

    // Keep the display off briefly
    delay_ms(300);
}

//-----------------------------------------------------------
// Function: scrolling_string
// Purpose : Display successive four-character sections
//           of a sample message
//-----------------------------------------------------------
void scrolling_string()
{
    // Declare the character index and the padded message
    u8 i, user_str[] = "   V25HE4 BATCH IS TOOO GOOD BATCH!   ";

    // Move the display window through the message
    for (i = 0; i < 38 - 3; i++)
    {
        // Display four characters beginning at the current index
        display_str(user_str + i, 10);
    }
}

//-----------------------------------------------------------
// Function: UART_SendMenu
// Purpose : Start sending the menu through UART0
//-----------------------------------------------------------
void UART_SendMenu()
{
    // Reset the menu position to its first character
    tx_index = 0;

    // Send the first menu character and advance the position
    U0THR = menu[tx_index++];
}