/*-------------------------------------------------------------------
File: project_main.c
Purpose: Main integrated application. Initializes the display and
         peripherals, reads the stored mode, handles UART menu input,
         and dispatches display, RTC, temperature, and edit functions.
---------------------------------------------------------------------*/

// Include LPC21xx peripheral register definitions
#include <LPC21xx.h>

// Include string functions such as memset()
#include <string.h>

// Include shift-register and display function declarations
#include "fixed_string.h"

// Include UART interrupt and receive-buffer declarations
#include "uart_interrupt.h"

// Include SPI function declarations
#include "spi.h"

// Include GPIO/register helper macros
#include "defines.h"

// Include project-specific type definitions
#include "types.h"

// Include ADC function declarations
#include "adc.h"

// Include dot-matrix display function declarations
#include "dot_matrix.h"

// Include ADC channel definitions
#include "adc_defines.h"

// SPI header included again in the original source; retained
#include "spi.h"

// Include SPI EEPROM function declarations
#include "spi_eeprom.h"

// Include RTC function declarations
#include "rtc.h"

// Store the current display mode read from EEPROM or UART input
u8 t;

// Declare the input/event flag defined in another source file
extern u8 f;

// Declare the UART transmit index defined in another source file
extern u8 tx_index;

// Declare the UART receive buffer defined in another source file
extern u8 rx_buf[128];

// Flag used by this file; initialized to zero
u8 msg_flag = 0;

// Counter used to ensure the P0.10 prompt is sent only once
u8 cnt = 0;

// Declare UART receive and text-edit variables defined in another source file
extern u8 index_val, new_var, ch, t_flag, r_flag, rec_buff[100], updated_str[100];

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize peripherals and continuously handle
//           UART menu input and the selected operating mode
//-----------------------------------------------------------
int main()
{
    // Initialize the 74HC164 shift-register interface
    Init_SIPO();

    // Initialize SPI0 for EEPROM communication
    Init_SPI0();

    // Initialize the dot-matrix display
    Init_dotmatrix();

    // Initialize UART0 for serial communication
    UART0_init();

    // Initialize the real-time clock
    RTC_Init();

    // Initialize ADC channel 1 for the temperature sensor
    Init_ADC(CH1);

    // Configure P0.10 as an input
    IODIR0 &= ~(1 << 10);

    // Clear the P0.10 output latch
    IOCLR0 = 1 << 10;

    // Run the application continuously
    while (1)
    {
        // Check whether the UART handler has set the input/event flag
        if (f == 1)
        {
            // Clear the input/event flag
            f = 0;

            // Check that the first received character is the menu trigger
            if (rec_buff[0] != '!')
            {
                // Report that the received character is invalid
                UART0_Str("\r\nInvalid Character\r\n");

                // Prompt the user to enter '!' to display the menu
                UART0_Str("\r\nEnter ! to Display menu and to change the mode\r\n");
            }
        }

        // Check whether P0.10 is high and its prompt has not been sent yet
        if ((IOPIN0 & (1 << 10)) && cnt == 0)
        {
            // Prompt the user to enter '!' to display the menu
            UART0_Str("\r\nEnter ! to Display menu and to change the mode\r\n");

            // Mark that this prompt has already been sent
            cnt = 1;
        }

        // Read the selected display mode from EEPROM address 0x0001
        t = ByteRead_25LC512(0x0001);

        // Reset the UART receive-buffer index
        index_val = 0;

        // Check whether the user entered the menu trigger character
        if (rec_buff[0] == '!')
        {
            // Clear the receive-complete flag before showing the menu
            r_flag = 0;

            // Clear the input/event flag
            f = 0;

            // Clear the receive buffer before receiving a menu choice
            memset(rec_buff, '\0', 100);

            // Send the menu over UART
            UART_SendMenu();

            // Clear the lower eight output bits
            CLEARBYTE(IOCLR0, 0xFF);

            // Reset the UART receive-buffer index
            index_val = 0;

            // Wait until the UART handler reports a received choice
            while (r_flag != 1);

            // Clear the receive-complete flag after receiving the choice
            r_flag = 0;

            // Clear the input/event flag
            f = 0;

            // Save choices 1 through 6 as the selected display mode
            if (rec_buff[0] >= '1' && rec_buff[0] <= '6')
            {
                // Store the selected mode at EEPROM address 0x0001
                ByteWrite_25LC512(0x0001, rec_buff[0]);

                // Prompt the user that '!' opens the menu again
                UART0_Str("\r\nEnter ! to Display menu and to change the mode\r\n");
            }

            // Use the received character for the mode switch below
            t = rec_buff[0];

            // Clear the message flag
            msg_flag = 0;

            // Reset the UART receive-buffer index
            index_val = 0;
        }

        // Run the function that matches the selected mode
        switch (t)
        {
            // Mode 1: display the fixed string
            case '1':
                fixed_string();
                break;

            // Mode 2: display the blinking string
            case '2':
                blinking_string();
                break;

            // Mode 3: display the scrolling string
            case '3':
                scrolling_string();
                break;

            // Mode 4: display minutes and seconds
            case '4':
                display_m_s();
                break;

            // Mode 5: display RTC information
            case '5':
                display_rtc();
                break;

            // Mode 6: display the LM35 temperature
            case '6':
                lm35();
                break;

            // Mode 7: enter text-edit mode
            case '7':
                text_edit_mode();

                // Report that text editing completed
                UART0_Str("Text Edited successful\r\n");

                // Prompt the user to enter '!' to display the menu again
                UART0_Str("\r\nEnter ! to Display menu and to change the mode\r\n");
                break;

            // Mode 8: enter RTC date/time edit mode
            case '8':
                time_edit_mode();

                // Optional success message is retained as a comment
                //UART0_Str("Time edit successful\r\n");

                // Prompt the user to enter '!' to display the menu again
                UART0_Str("\r\nEnter ! to Display menu and to change the mode\r\n");

                // Reset the UART receive-buffer index
                index_val = 0;
                break;

            // Mode 9: no action is currently implemented
            case '9':
                break;
        }
    }
}