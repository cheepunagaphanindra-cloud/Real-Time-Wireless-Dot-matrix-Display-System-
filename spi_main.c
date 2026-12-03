/*-------------------------------------------------------------------
File: spi_main.c
Purpose: Standalone SPI EEPROM test. Writes and reads EEPROM data,
         reports values over UART, displays text on the LCD, and
         lights an LED based on a stored byte.
---------------------------------------------------------------------*/

// Include LPC21xx peripheral register definitions
#include <LPC21xx.h>

// Include project-specific type definitions
#include "types.h"

// Include delay function declarations
#include "delay.h"

// Include SPI initialization and transfer declarations
#include "spi.h"

// Include SPI EEPROM function declarations
#include "spi_eeprom.h"

// Include SPI EEPROM instruction definitions
#include "spi_eeprom_defines.h"

// Include LCD function declarations
#include "lcd.h"

// Include UART function declarations
#include "uart.h"

// GPIO bit for the blue LED
#define BLED 16

// GPIO bit for the green LED
#define GLED 17

// Variable for the byte read from EEPROM
u8 t;

// Buffer for the fixed string read from EEPROM
u8 fbuff[10];

// Buffer for the longer string read from EEPROM
u8 sbuff[50];

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize peripherals, test EEPROM read/write,
//           and show the results on UART, LCD, and LEDs
//-----------------------------------------------------------
int main(void)
{
    // Configure the green and blue LED pins as outputs
    IODIR1 |= ((1 << GLED) | (1 << BLED));

    // Turn off both LEDs initially
    IOCLR1 |= ((1 << GLED) | (1 << BLED));

    // Initialize SPI0 for EEPROM communication
    Init_SPI0();

    // Initialize the LCD
    InitLCD();

    // Initialize UART0 for serial output
    UART0_Init();

    // Write the character '1' to EEPROM address 0x0001
    ByteWrite_25LC512(0x0001, '1');

    // Wait for the EEPROM write cycle to complete
    delay_ms(10);

    // Read the byte back from EEPROM address 0x0001
    t = ByteRead_25LC512(0x0001);

    // Send the value read from EEPROM over UART
    UART0_TxChar(t);

    // Check whether the stored byte is the character '1'
    if (t == '1')
    {
        // Turn on the blue LED when the byte is '1'
        IOSET1 = 1 << BLED;
    }
    else
    {
        // Turn on the green LED when the byte is not '1'
        IOSET1 = 1 << GLED;
    }

    // Move the LCD cursor to the first row, first column
    CmdLCD(0x80);

    // Send the character 'A' over UART
    UART0_TxChar('A');

    // Display the character 'A' on the LCD
    CharLCD('A');

    // Move the LCD cursor to the first row, second column
    CmdLCD(0x81);

    // Display the EEPROM value on the LCD
    CharLCD(t);

    // Send the EEPROM value over UART
    UART0_TxChar(t);

    // Write the null-terminated string "ARIF" starting at EEPROM address 0x0002
    PageWrite_25LC512(0x0002, "ARIF");

    // Read four bytes from EEPROM address 0x0002 into fbuff
    PageRead_25LC512(0x0002, fbuff, 4);

    // Add a null terminator after the four characters
    fbuff[4] = '\0';

    // Move the LCD cursor to the second row
    CmdLCD(0xC0);

    // Display the EEPROM string on the LCD
    StrLCD(fbuff);

    // Send the EEPROM string over UART
    UART0_TxString(fbuff);

    // Write the null-terminated sample message starting at EEPROM address 0x0008
    PageWrite_25LC512(0x0008, "   V25HE4 BATCH IS BEST BATCH");

    // Read 29 bytes from EEPROM address 0x0008 into sbuff
    PageRead_25LC512(0x0008, sbuff, 29);

    // Add a null terminator at index 26 to end the displayed string
    sbuff[26] = '\0';

    // Move the LCD cursor to the second row
    CmdLCD(0xC0);

    // Display the longer EEPROM string on the LCD
    StrLCD(sbuff);

    // Keep the program running after completing the EEPROM test
    while (1);
}