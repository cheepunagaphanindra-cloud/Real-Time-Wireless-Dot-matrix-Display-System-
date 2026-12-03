/*-------------------------------------------------------------------
File: uart_interrupt.c
Purpose: Configure UART0 interrupts, receive characters into a
         buffer until Enter is pressed, and transmit strings using
         the UART transmit-empty interrupt.
---------------------------------------------------------------------*/

// Include LPC21xx UART and interrupt-controller register definitions
#include <LPC21xx.H>

// Include string functions; this file currently does not call them
#include <string.h>

// Include project-specific type definitions
#include "types.h"

// Include UART interrupt register and configuration definitions
#include "uart_interrupt.h"

// UART receive state, receive buffer, and default editable text
u8 index_val, new_var, ch, t_flag, r_flag, rec_buff[100], updated_str[100] = "GOOD BYE 2025";

// Refer to the counter defined in another source file
extern u32 cnt;

// Flag used by the main application to detect completed UART input
u8 f = 0;

// Include software delay functions; this file currently does not call them
#include "delay.h"

// Declare the menu-sending function
void UART_SendMenu(void);

// Menu text sent to the user over UART
u8 menu[] =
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
// Function: UART_SendMenu
// Purpose : Send the menu string through UART0
//-----------------------------------------------------------
void UART_SendMenu()
{
    // Transmit the menu string using the UART string function
    UART0_Str(menu);
}

//-----------------------------------------------------------
// Function: UART0_interrupt
// Purpose : Receive UART characters, detect Enter, and
//           signal transmit-register-empty interrupts
//-----------------------------------------------------------
void UART0_interrupt(void) __irq
{
    // Read the UART interrupt identification register
    new_var = U0IIR;

    // Check whether the interrupt indicates received data
    if (new_var & 0x04) // RBR interrupt
    {
        // Read the received character from the UART receive buffer
        ch = U0RBR;

        // Store the character if it is not the Enter carriage-return character
        if (ch != 0x0d)
        {
            // Append the character to the receive buffer and advance its index
            rec_buff[index_val++] = ch;
        }
        else
        {
            // Terminate the received text as a C string
            rec_buff[index_val] = '\0';

            // Signal that a complete line has been received
            r_flag = 1;

            // Signal the main application that UART input is ready
            f = 1;
        }
    }

    // Otherwise, check whether the transmit holding register is empty
    else if (new_var & 0x02) // THRE interrupt
    {
        // Signal that the UART transmitter is ready for another character
        t_flag = 1;
    }

    // Acknowledge completion of the interrupt to the VIC
    VICVectAddr = 0;
}

//-----------------------------------------------------------
// Function: UART0_init
// Purpose : Configure UART0 pins, baud rate, and interrupt handling
//-----------------------------------------------------------
void UART0_init()
{
    // Select the UART0 transmit and receive functions on their pins
    PINSEL0 |= (TXD0_EN | RXD0_EN);

    // Configure the UART word length and enable access to baud divisors
    U0LCR = (WORD_LEN_SEL | (1 << DLAB_BIT));

    // Write the low byte of the baud-rate divisor
    U0DLL = DIVISOR;

    // Write the high byte of the baud-rate divisor
    U0DLM = DIVISOR >> 8;

    // Clear DLAB to return the UART register mapping to normal operation
    U0LCR &= ~(1 << DLAB_BIT);

    // Install the UART0 interrupt handler in VIC vector slot 0
    VICVectAddr0 = (unsigned)UART0_interrupt;

    // Enable VIC vector slot 0 and select the UART0 interrupt channel
    VICVectCntl0 = 0x20 | UART0_CHNO;

    // Enable the UART0 interrupt channel in the VIC
    VICIntEnable = 1 << UART0_CHNO;

    // Enable UART receive-data and transmit-holding-register-empty interrupts
    U0IER = RBR_INTERRUPT_EN | THRE_INTERRUPT_EN;
}

//-----------------------------------------------------------
// Function: UART0_Tx
// Purpose : Transmit one character and wait for the UART
//           interrupt handler to signal that it is ready
//-----------------------------------------------------------
void UART0_Tx(unsigned char ch)
{
    // Clear the transmit-ready flag before starting transmission
    t_flag = 0;

    // Write the character to the UART0 transmit-holding register
    U0THR = ch;

    // Wait until the interrupt handler sets the transmit-ready flag
    while (t_flag == 0);
}

//-----------------------------------------------------------
// Function: UART0_Str
// Purpose : Transmit a null-terminated string through UART0
//-----------------------------------------------------------
void UART0_Str(unsigned char *str)
{
    // Continue until the string's null terminator is reached
    while (*str)
    {
        // Transmit the current character and advance to the next one
        UART0_Tx(*str++);
    }
}

/*
Optional display_mode() function retained as disabled code.
It would send a status message for menu choices 1 through 6.
*/
/*void display_mode(u8 ch)
{
    // Select a status message based on the received menu character
    switch (ch)
    {
        // Handle fixed-string mode
        case '1':
            UART0_Str("\r\nFixed String Mode Enabled\n\r");
            break;

        // Handle blinking-string mode
        case '2':
            UART0_Str("\r\nBlinking String Mode Enabled\n\r");
            break;

        // Handle scrolling-string mode
        case '3':
            UART0_Str("\r\nScrolling String Mode Enabled\n\r");
            break;

        // Handle menu choice 4
        case '4':
            UART0_Str("\r\nScrolling String Mode Enabled\n\r");
            break;

        // Handle menu choice 5
        case '5':
            UART0_Str("\r\nScrolling String Mode Enabled\n\r");
            break;

        // Handle menu choice 6
        case '6':
            UART0_Str("\r\nScrolling String Mode Enabled\n\r");
            break;
    }
}*/