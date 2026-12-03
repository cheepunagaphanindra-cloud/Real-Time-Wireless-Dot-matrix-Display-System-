/*-------------------------------------------------------------------
File: lcd.c
Purpose: Implement LCD initialization, command and data writes,
         string and integer output, and custom-character data storage.
---------------------------------------------------------------------*/

// Include LPC21xx register definitions
#include <LPC21xx.h>

// Include delay function declarations
#include "delay.h"

// Include LCD function declarations
#include "lcd.h"

// Include project-specific type definitions
#include "types.h"

// Include register bit-manipulation macros
#include "defines.h"

// LCD data-bus mask; shifted by 8 when configuring and writing the bus
#define LCD_DAT 0xff // Eight LCD data lines

// GPIO pin used for the LCD Register Select signal
#define RS 16 // P0.16

// GPIO pin used for the LCD Read/Write signal
#define RW 17 // P0.17

// GPIO pin used for the LCD Enable signal
#define EN 18 // P0.18

//-----------------------------------------------------------
// Function: InitLCD
// Purpose : Configure the LCD pins and initialize the LCD
//-----------------------------------------------------------
void InitLCD(void)
{
    // Configure P0.8–P0.15 as LCD data outputs and P0.16–P0.18 as control outputs
    IODIR0 |= ((LCD_DAT << 8) | (1 << RS) | (1 << RW) | (1 << EN));

    // Original comment's hexadecimal note is retained
    //0x7ff

    // Wait at least 15 ms for the LCD to power up
    delay_ms(20);

    // Send the first initialization command; 0x30 selects an 8-bit interface
    CmdLCD(0x30);

    // Wait before sending the next initialization command
    delay_ms(10);

    // Send the second 8-bit initialization command
    CmdLCD(0x30);

    // Wait before sending the next initialization command
    delay_ms(1);

    // Send the third 8-bit initialization command
    CmdLCD(0x30);

    // Allow additional time for the LCD to process the command
    delay_ms(1);

    // Configure an 8-bit interface with two display lines and a 5x8 font
    CmdLCD(0x38);

    // Send command 0x10; on common HD44780-compatible LCDs this shifts
    // the cursor/display rather than turning the display off
    CmdLCD(0x10);

    // Clear the display
    CmdLCD(0x01);

    // Set the cursor to move right after each character is written
    CmdLCD(0x06);

    // Turn the display on, show the cursor, and enable cursor blinking
    CmdLCD(0x0f);
}

//-----------------------------------------------------------
// Function: CmdLCD
// Purpose : Send a command byte to the LCD
//-----------------------------------------------------------
void CmdLCD(u8 cmd)
{
    // Set RS low to select the LCD command register
    IOCLR0 = 1 << RS;

    // Transfer the command byte to the LCD
    DispLCD(cmd);
}

//-----------------------------------------------------------
// Function: CharLCD
// Purpose : Send one character or data byte to the LCD
//-----------------------------------------------------------
void CharLCD(u8 dat)
{
    // Set RS high to select the LCD data register
    IOSET0 = 1 << RS;

    // Transfer the data byte to the LCD
    DispLCD(dat);
}

//-----------------------------------------------------------
// Function: DispLCD
// Purpose : Place a byte on the LCD bus and pulse Enable
//-----------------------------------------------------------
void DispLCD(u8 val)
{
    // Set RW low to select a write operation
    IOCLR0 = 1 << RW;

    // Write the byte to the eight-bit bus beginning at P0.8
    WRITEBYTE(IOPIN0, 8, val);

    // Set Enable high to start the LCD write operation
    IOSET0 = 1 << EN;

    // Keep Enable high briefly
    delay_ms(2);

    // Set Enable low to finish the LCD write operation
    IOCLR0 = 1 << EN;

    // Wait for the LCD to process the byte
    delay_ms(5);
}

//-----------------------------------------------------------
// Function: StrLCD
// Purpose : Send a null-terminated string to the LCD
//-----------------------------------------------------------
void StrLCD(u8 *ptr)
{
    // Continue until the string's null terminator is reached
    while (*ptr != '\0')
    {
        // Send the current character, then advance to the next one
        CharLCD(*ptr++);
    }
}

//-----------------------------------------------------------
// Function: IntLCD
// Purpose : Convert a signed integer to decimal characters
//           and display it on the LCD
//-----------------------------------------------------------
void IntLCD(s32 num)
{
    // Buffer for the decimal digits of the number
    u8 a[10];

    // Index used to store and retrieve the digits
    s8 i = 0;

    // The following comment identifies the integer-to-string operation
    //itoa

    // Handle zero as a special case because the digit loop would skip it
    if (num == 0)
    {
        // Display the character '0'
        CharLCD('0');
    }
    else
    {
        // Check whether the number is negative
        if (num < 0)
        {
            // Convert the value to its positive magnitude
            num = -num;

            // Display the negative sign
            CharLCD('-');
        }

        // Extract digits from least significant to most significant
        while (num > 0)
        {
            // Convert the final decimal digit to its ASCII character
            a[i++] = num % 10 + 48;

            // Remove the digit that was just converted
            num = num / 10;
        }

        // Display the saved digits in reverse order to restore normal order
        for (--i; i >= 0; i--)
        {
            // Send the current digit character to the LCD
            CharLCD(a[i]);
        }
    }
}

//-----------------------------------------------------------
// Function: FltLCD
// Purpose : Placeholder for displaying a floating-point value
//-----------------------------------------------------------
void FltLCD(f32 val)
{
    // Function body is empty; val is not currently formatted or displayed
}

//-----------------------------------------------------------
// Function: StoreCustCharFont
// Purpose : Store the eight data bytes for a custom character
//-----------------------------------------------------------
void StoreCustCharFont(void)
{
    // Define the custom-character row data and an index for the loop
    u8 i, LUT[] = {0x00, 0x00, 0x04, 0x0c, 0x1c, 0x1c, 0x1c, 0x00};;

    // Send all eight row-pattern bytes to the LCD as data
    for (i = 0; i < 8; i++)
    {
        // Send the current custom-character byte
        CharLCD(LUT[i]);
    }
}