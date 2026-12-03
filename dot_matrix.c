/*-------------------------------------------------------------------
File: dot_matrix.c
Purpose: Store dot-matrix character patterns and implement display,
         scrolling, text-editing, and RTC-editing functions.
---------------------------------------------------------------------*/

// Include LPC21xx peripheral register definitions
#include <LPC21xx.H>

// Include formatted input functions such as sscanf()
#include <stdio.h>

// Include register bit-manipulation macros
#include "defines.h"

// Include project-specific type definitions
#include "types.h"

// Include software delay function declarations
#include "delay.h"

// Include the 74HC164 shift-register function declarations
#include "sipo_74hc164.h"

// Include SPI EEPROM function declarations; the original trailing space is retained
#include "spi_eeprom.h "

// Include RTC function declarations
#include "rtc.h"

// Include UART interrupt and input function declarations
#include "uart_interrupt.h"

// Include string functions such as strlen() and strcat()
#include <string.h>

// Include standard library functions; this file does not currently call any from this header
#include <stdlib.h>

// Define the maximum value used by related buffer code; not used in this file
#define MAX 128

// Pointer declared for string handling; not used in this file
u8 *clr;

// Declare UART receive and text-edit variables defined in another source file
extern u8 index_val, new_var, ch, t_flag, r_flag, rec_buff[100], updated_str[100];

// Declare the flag defined in another source file
extern u8 f;

// The following UART variables are declared in another file but are not used here
//extern u8 tx_index;
//extern u8 rx_buf[MAX];
//extern u8 rx_data;
//extern u32 flag;

// Declare RTC values defined in another source file
extern s32 hour, min, sec, date, month, year, day;

// Pointer used to interpret the received UART buffer as a string
char *buffer;

// The fixed-string header is not included in this source file
//#include "fixed_string.h"

// Buffer for the fixed display string read from EEPROM
u8 fbuff[10];

// Buffer for the scrolling display string read from EEPROM
u8 sbuff[50];

// Variable for a string size; not used in this file
u32 size;

// Eight-row bitmap pattern used to display the degree symbol
unsigned char degree[8] =
{
    0xE3, // Row 0 of the degree symbol
    0xDD, // Row 1 of the degree symbol
    0xDD, // Row 2 of the degree symbol
    0xE3, // Row 3 of the degree symbol
    0xFF, // Row 4 is blank
    0xFF, // Row 5 is blank
    0xFF, // Row 6 is blank
    0xFF  // Row 7 is blank
};

// Dot-matrix row-control signals are connected to P0.16 through P0.23
#define ROWS 16

//-----------------------------------------------------------
// Character font table
// Purpose: Store eight row patterns for each character,
//          from space through '~'
//-----------------------------------------------------------
unsigned char font[96][8] = {
    {0xff ,0xff ,0xff ,0xff ,0xff ,0xff ,0xff ,0xff}, // space
    {0xe7 ,0xc3 ,0xc3 ,0xe7 ,0xe7 ,0xff ,0xe7 ,0xff }, // '!'
    {0x99 ,0x99 ,0x99 ,0xff ,0xff ,0xff ,0xff ,0xff }, // '"'
    {0xc9 ,0xc9 ,0x80 ,0xc9 ,0x80 ,0xc9 ,0xc9 ,0xff }, // '#'
    {0xf7 ,0xc1 ,0xf5 ,0xc1 ,0xd7 ,0xc1 ,0xf7 ,0xff }, // '$'
    {0xff ,0x9c ,0xcc ,0xe7 ,0xf3 ,0x99 ,0x9c ,0xff }, // '%'
    {0xe3 ,0xc9 ,0xe3 ,0x91 ,0xc4 ,0xcc ,0x91 ,0xff }, // '&'
    {0xe7 ,0xe7 ,0xf3 ,0xff ,0xff ,0xff ,0xff ,0xff }, // '''
    {0xcf ,0xe7 ,0xf3 ,0xf3 ,0xf3 ,0xe7 ,0xcf ,0xff }, // '('
    {0xf3 ,0xe7 ,0xcf ,0xcf ,0xcf ,0xe7 ,0xf3 ,0xff }, // ')'
    {0xff ,0x99 ,0xc3 ,0x80 ,0xc3 ,0x99 ,0xff ,0xff }, // '*'
    {0xff ,0xe7 ,0xe7 ,0x81 ,0xe7 ,0xe7 ,0xff ,0xff }, // '+'
    {0xff ,0xff ,0xff ,0xff ,0xe7 ,0xe7 ,0xf3 ,0xff }, // ','
    {0xff ,0xff ,0xff ,0x80 ,0xff ,0xff ,0xff ,0xff }, // '-'
    {0xff ,0xff ,0xff ,0xff ,0xff ,0xf3 ,0xf3 ,0xff }, // '.'
    {0x9f ,0xcf ,0xe7 ,0xf3 ,0xf9 ,0xfc ,0xfe ,0xff }, // '/'
    {0xc1 ,0x9c ,0x8c ,0x84 ,0x90 ,0x98 ,0xc1 ,0xff }, // '0'
    {0xe7 ,0xe3 ,0xe7 ,0xe7 ,0xe7 ,0xe7 ,0x81 ,0xff }, // '1'
    {0xc3 ,0x99 ,0x9f ,0xc7 ,0xf3 ,0x99 ,0x81 ,0xff }, // '2'
    {0xc3 ,0x99 ,0x9f ,0xc7 ,0x9f ,0x99 ,0xc3 ,0xff }, // '3'
    {0xc7 ,0xc3 ,0xc9 ,0xcc ,0x80 ,0xcf ,0x87 ,0xff }, // '4'
    {0x81 ,0xf9 ,0xc1 ,0x9f ,0x9f ,0x99 ,0xc3 ,0xff }, // '5'
    {0xc7 ,0xf3 ,0xf9 ,0xc1 ,0x99 ,0x99 ,0xc3 ,0xff }, // '6'
    {0x81 ,0x99 ,0x9f ,0xcf ,0xe7 ,0xe7 ,0xe7 ,0xff }, // '7'
    {0xc3 ,0x99 ,0x99 ,0xc3 ,0x99 ,0x99 ,0xc3 ,0xff }, // '8'
    {0xc3 ,0x99 ,0x99 ,0x83 ,0x9f ,0xcf ,0xe3 ,0xff }, // '9'
    {0xff ,0xf3 ,0xf3 ,0xff ,0xff ,0xf3 ,0xf3 ,0xff }, // ':'
    {0xf3 ,0xf3 ,0xff ,0xff ,0xf3 ,0xf3 ,0xf9 ,0xff }, // ';'
    {0xe7 ,0xf3 ,0xf9 ,0xfc ,0xf9 ,0xf3 ,0xe7 ,0xff }, // '<'
    {0xff ,0xff ,0x80 ,0xff ,0xff ,0x80 ,0xff ,0xff }, // '='
    {0xf9 ,0xf3 ,0xe7 ,0xcf ,0xe7 ,0xf3 ,0xf9 ,0xff }, // '>'
    {0xe1 ,0xcc ,0xcf ,0xe7 ,0xf3 ,0xff ,0xf3 ,0xff }, // '?'
    {0xc1 ,0x9c ,0x84 ,0x84 ,0x84 ,0xfc ,0xe1 ,0xff }, // '@'
    {0xe7 ,0xc3 ,0x99 ,0x99 ,0x81 ,0x99 ,0x99 ,0xff }, // 'A'
    {0xc0 ,0x99 ,0x99 ,0xc1 ,0x99 ,0x99 ,0xc0 ,0xff }, // 'B'
    {0xc3 ,0x99 ,0xfc ,0xfc ,0xfc ,0x99 ,0xc3 ,0xff }, // 'C'
    {0xe0 ,0xc9 ,0x99 ,0x99 ,0x99 ,0xc9 ,0xe0 ,0xff }, // 'D'
    {0x80 ,0xb9 ,0xe9 ,0xe1 ,0xe9 ,0xb9 ,0x80 ,0xff }, // 'E'
    {0x80 ,0xb9 ,0xe9 ,0xe1 ,0xe9 ,0xf9 ,0xf0 ,0xff }, // 'F'
    {0xc3 ,0x99 ,0xfc ,0xfc ,0x8c ,0x99 ,0x81 ,0xff }, // 'G'
    {0x99 ,0x99 ,0x99 ,0x81 ,0x99 ,0x99 ,0x99 ,0xff }, // 'H'
    {0xc3 ,0xe7 ,0xe7 ,0xe7 ,0xe7 ,0xe7 ,0xc3 ,0xff }, // 'I'
    {0x87 ,0xcf ,0xcf ,0xcf ,0xcc ,0xcc ,0xe1 ,0xff }, // 'J'
    {0x98 ,0x99 ,0xc9 ,0xe1 ,0xc9 ,0x99 ,0x98 ,0xff }, // 'K'
    {0xf0 ,0xf9 ,0xf9 ,0xf9 ,0xb9 ,0x99 ,0x80 ,0xff }, // 'L'
    {0x9c ,0x88 ,0x80 ,0x80 ,0x94 ,0x9c ,0x9c ,0xff }, // 'M'
    {0x9c ,0x98 ,0x90 ,0x84 ,0x8c ,0x9c ,0x9c ,0xff }, // 'N'
    {0xe3 ,0xc9 ,0x9c ,0x9c ,0x9c ,0xc9 ,0xe3 ,0xff }, // 'O'
    {0xc0 ,0x99 ,0x99 ,0xc1 ,0xf9 ,0xf9 ,0xf0 ,0xff }, // 'P'
    {0xc3 ,0x99 ,0x99 ,0x99 ,0x89 ,0xc3 ,0x8f ,0xff }, // 'Q'
    {0xc0 ,0x99 ,0x99 ,0xc1 ,0x89 ,0x99 ,0x98 ,0xff }, // 'R'
    {0xc3 ,0x99 ,0xf1 ,0xe3 ,0x8f ,0x99 ,0xc3 ,0xff }, // 'S'
    {0x81 ,0xa5 ,0xe7 ,0xe7 ,0xe7 ,0xe7 ,0xc3 ,0xff }, // 'T'
    {0x99 ,0x99 ,0x99 ,0x99 ,0x99 ,0x99 ,0xc3 ,0xff }, // 'U'
    {0x99 ,0x99 ,0x99 ,0x99 ,0x99 ,0xc3 ,0xe7 ,0xff }, // 'V'
    {0x9c ,0x9c ,0x9c ,0x94 ,0x80 ,0x88 ,0x9c ,0xff }, // 'W'
    {0x9c ,0xc9 ,0xe3 ,0xf7 ,0xe3 ,0xc9 ,0x9c ,0xff }, // 'X'
    {0x99 ,0x99 ,0x99 ,0xc3 ,0xe7 ,0xe7 ,0xc3 ,0xff }, // 'Y'
    {0x80 ,0x9c ,0xce ,0xe7 ,0xb3 ,0x99 ,0x80 ,0xff }, // 'Z'
    {0xe1 ,0xf9 ,0xf9 ,0xf9 ,0xf9 ,0xf9 ,0xe1 ,0xff }, // '['
    {0xfc ,0xf9 ,0xf3 ,0xe7 ,0xcf ,0x9f ,0xbf ,0xff }, // '\'
    {0xe1 ,0xe7 ,0xe7 ,0xe7 ,0xe7 ,0xe7 ,0xe1 ,0xff }, // ']'
    {0xf7 ,0xe3 ,0xc9 ,0x9c ,0xff ,0xff ,0xff ,0xff }, // '^'
    {0xff ,0xff ,0xff ,0xff ,0xff ,0xff ,0xff ,0x80 }, // '_'
    {0xf3 ,0xf3 ,0xe7 ,0xff ,0xff ,0xff ,0xff ,0xff }, // '`'
    {0xff ,0xff ,0xe1 ,0xcf ,0xc1 ,0xcc ,0x91 ,0xff }, // 'a'
    {0xf8 ,0xf9 ,0xf9 ,0xc1 ,0x99 ,0x99 ,0xc4 ,0xff }, // 'b'
    {0xff ,0xff ,0xe1 ,0xcc ,0xfc ,0xcc ,0xe1 ,0xff }, // 'c'
    {0xc7 ,0xcf ,0xcf ,0xc1 ,0xcc ,0xcc ,0x91 ,0xff }, // 'd'
    {0xff ,0xff ,0xe1 ,0xcc ,0xc0 ,0xfc ,0xe1 ,0xff }, // 'e'
    {0xe3 ,0xc9 ,0xf9 ,0xf0 ,0xf9 ,0xf9 ,0xf0 ,0xff }, // 'f'
    {0xff ,0xff ,0xe1 ,0xcc ,0xcc ,0xc0 ,0xcf ,0xe1 }, // 'g'
    {0xf8 ,0xf9 ,0xc9 ,0x91 ,0x99 ,0x99 ,0x98 ,0xff }, // 'h'
    {0xf3 ,0xff ,0xf1 ,0xf3 ,0xf3 ,0xf3 ,0xe1 ,0xff }, // 'i'
    {0xcf ,0xff ,0xcf ,0xcf ,0xcf ,0xcc ,0xcc ,0xe1 }, // 'j'
    {0xf8 ,0xf9 ,0x99 ,0xc9 ,0xe1 ,0xc9 ,0x98 ,0xff }, // 'k'
    {0xf1 ,0xf3 ,0xf3 ,0xf3 ,0xf3 ,0xf3 ,0xe1 ,0xff }, // 'l'
    {0xff ,0xff ,0xc9 ,0x80 ,0x80 ,0x94 ,0x9c ,0xff }, // 'm'
    {0xff ,0xff ,0xe0 ,0xcc ,0xcc ,0xcc ,0xcc ,0xff }, // 'n'
    {0xff ,0xff ,0xe1 ,0xcc ,0xcc ,0xcc ,0xe1 ,0xff }, // 'o'
    {0xff ,0xff ,0xc1 ,0x99 ,0x99 ,0xc1 ,0xf9 ,0xf1 }, // 'p'
    {0xff ,0xff ,0x91 ,0xcc ,0xcc ,0xc1 ,0xcf ,0x87 }, // 'q'
    {0xff ,0xff ,0xc4 ,0x91 ,0x99 ,0xf9 ,0xf0 ,0xff }, // 'r'
    {0xff ,0xff ,0xc1 ,0xfc ,0xe1 ,0xcf ,0xe0 ,0xff }, // 's'
    {0xf7 ,0xf3 ,0xc1 ,0xf3 ,0xf3 ,0xd3 ,0xe7 ,0xff }, // 't'
    {0xff ,0xff ,0xcc ,0xcc ,0xcc ,0xcc ,0x91 ,0xff }, // 'u'
    {0xff ,0xff ,0xcc ,0xcc ,0xcc ,0xe1 ,0xf3 ,0xff }, // 'v'
    {0xff ,0xff ,0x9c ,0x94 ,0x80 ,0x80 ,0xc9 ,0xff }, // 'w'
    {0xff ,0xff ,0x9c ,0xc9 ,0xe3 ,0xc9 ,0x9c ,0xff }, // 'x'
    {0xff ,0xff ,0xcc ,0xcc ,0xcc ,0xc0 ,0xcf ,0xe7 }, // 'y'
    {0xff ,0xff ,0xc0 ,0xe6 ,0xf3 ,0xd9 ,0xc0 ,0xff }, // 'z'
    {0xc7 ,0xf3 ,0xf3 ,0xf8 ,0xf3 ,0xf3 ,0xc7 ,0xff }, // '{'
    {0xe7 ,0xe7 ,0xe7 ,0xff ,0xe7 ,0xe7 ,0xe7 ,0xff }, // '|'
    {0xf8 ,0xf3 ,0xf3 ,0xc7 ,0xf3 ,0xf3 ,0xf8 ,0xff }, // '}'
    {0x91 ,0xc4 ,0xff ,0xff ,0xff ,0xff ,0xff ,0xff }, // '~'
};

//-----------------------------------------------------------
// Function: Init_dotmatrix
// Purpose : Configure the dot-matrix row-control pins as outputs
//-----------------------------------------------------------
void Init_dotmatrix()
{
    // Set eight GPIO direction bits beginning at ROWS as outputs
    WRITEBYTE(IODIR0, ROWS, 0xFF);
}

//-----------------------------------------------------------
// Function: display_str
// Purpose : Display four characters across four dot-matrix modules
//-----------------------------------------------------------
void display_str(u8 *str, u32 delay)
{
    // Row index used to scan the eight rows of each character
    u8 i;

    // Counter used to repeat the display refresh
    u32 dly;

    // Repeat the complete display scan for the requested duration
    for (dly = 0; dly < delay; dly++)
    {
        // Scan all eight rows of the character patterns
        for (i = 0; i < 8; i++)
        {
            // Turn off all row outputs before updating the display data
            WRITEBYTE(IOPIN0, ROWS, 0x00);

            // Send the current row of character 1 to display module 1
            SIPO_74HC164_1(font[str[0] - 32][i]);

            // Send the current row of character 2 to display module 2
            SIPO_74HC164_2(font[str[1] - 32][i]);

            // Send the current row of character 3 to display module 3
            SIPO_74HC164_3(font[str[2] - 32][i]);

            // Send the current row of character 4 to display module 4
            SIPO_74HC164_4(font[str[3] - 32][i]);

            // Enable the row currently being displayed
            WRITEBYTE(IOPIN0, ROWS, (1 << i));

            // Keep the selected row active briefly
            delay_ms(1);

            // Return early if another part of the program requests exit
            if (r_flag == 1)
            {
                // The original index reset is disabled
                //index_val = 0;

                // Stop displaying this string and return to the caller
                return;
            }
        }

        // An alternative flag check after scanning all rows is disabled
        /*
        if (r_flag == 1)
        {
            index_val = 0;
            r_flag = 0;
            break;
        }
        */
    }
}

//-----------------------------------------------------------
// Function: scrolling_rtc
// Purpose : Scroll a string across the four dot-matrix modules
//-----------------------------------------------------------
void scrolling_rtc(char *str)
{
    // i selects the first character; j scans rows; k controls display duration
    u8 i, j, k;

    // Move the four-character display window through the string
    for (i = 0; str[i + 3] != 0; i++)
    {
        // Repeat each four-character window to make it visible
        for (k = 0; k < 50; k++)
        {
            // Scan all eight rows of the current four-character window
            for (j = 0; j < 8; j++)
            {
                // Turn off all rows before sending new character data
                WRITEBYTE(IOPIN0, ROWS, 0x00);

                // Send the current row of the first character to module 1
                SIPO_74HC164_1(font[str[i] - 32][j]);

                // Send the current row of the second character to module 2
                SIPO_74HC164_2(font[str[i + 1] - 32][j]);

                // Send the current row of the third character to module 3
                SIPO_74HC164_3(font[str[i + 2] - 32][j]);

                // Send the current row of the fourth character to module 4
                SIPO_74HC164_4(font[str[i + 3] - 32][j]);

                // Enable the row currently being displayed
                WRITEBYTE(IOPIN0, ROWS, (1 << j));

                // Keep the selected row active briefly
                delay_ms(1);

                // Return early if another part of the program requests exit
                if (r_flag == 1)
                {
                    // Stop scrolling and return to the caller
                    return;
                }
            }
        }
    }
}

//-----------------------------------------------------------
// Function: Displaytime
// Purpose : Display the minute and second values on four modules
//-----------------------------------------------------------
void Displaytime(u32 minute, u32 second, u32 delay)
{
    // Row index used to scan the display
    u8 i;

    // Counter used to repeat the display refresh
    u32 dly;

    // Refresh the display for the requested duration
    for (dly = 0; dly < delay; dly++)
    {
        // Scan all eight rows
        for (i = 0; i < 8; i++)
        {
            // Turn off all rows before updating the display data
            WRITEBYTE(IOPIN0, ROWS, 0x00);

            // Display the tens digit of the minutes on module 1
            SIPO_74HC164_1(font[(minute / 10) + '0' - 32][i]);

            // Display the ones digit of the minutes on module 2
            SIPO_74HC164_2(font[(minute % 10) + '0' - 32][i]);

            // Display the tens digit of the seconds on module 3
            SIPO_74HC164_3(font[(second / 10) + '0' - 32][i]);

            // Display the ones digit of the seconds on module 4
            SIPO_74HC164_4(font[(second % 10) + '0' - 32][i]);

            // Enable the row currently being displayed
            WRITEBYTE(IOPIN0, ROWS, (1 << i));

            // Keep the selected row active briefly
            delay_ms(1);
        }
    }
}

//-----------------------------------------------------------
// Function: Displaytemperature
// Purpose : Display a two-digit temperature, degree symbol,
//           and the letter C
//-----------------------------------------------------------
void Displaytemperature(u32 temp, u32 delay)
{
    // Row index used to scan the display
    u8 i;

    // Counter used to repeat the display refresh
    u32 dly;

    // Refresh the temperature display for the requested duration
    for (dly = 0; dly < delay; dly++)
    {
        // Scan all eight rows
        for (i = 0; i < 8; i++)
        {
            // Turn off all rows before updating the display data
            WRITEBYTE(IOPIN0, ROWS, 0x00);

            // Display the tens digit of the temperature on module 1
            SIPO_74HC164_1(font[((temp / 10) + '0') - 32][i]);

            // Display the ones digit of the temperature on module 2
            SIPO_74HC164_2(font[((temp % 10) + '0') - 32][i]);

            // Display the degree-symbol row on module 3
            SIPO_74HC164_3(degree[i]);

            // Display the letter C on module 4
            SIPO_74HC164_4(font['C' - 32][i]);

            // Enable the row currently being displayed
            WRITEBYTE(IOPIN0, ROWS, (1 << i));

            // Return early if another part of the program requests exit
            if (r_flag == 1)
            {
                // The original index reset is disabled
                //index_val = 0;

                // The original flag reset is disabled
                //r_flag = 0;

                // Stop displaying the temperature and return
                return;
            }

            // Keep the selected row active briefly
            delay_ms(1);
        }
    }
}

//-----------------------------------------------------------
// Function: fixed_string
// Purpose : Read and display the fixed string stored in EEPROM
//-----------------------------------------------------------
void fixed_string()
{
    // Read four characters from EEPROM address 0x0002 into fbuff
    PageRead_25LC512(0x0002, fbuff, 4);

    // Add a string terminator after the four characters
    fbuff[4] = '\0';

    // Display the stored string for the requested refresh duration
    display_str(fbuff, 500);

    // Check whether another part of the program requested exit
    if (r_flag == 1)
    {
        // The original index reset is disabled
        //index_val = 0;

        // Clear the exit request flag
        r_flag = 0;

        // Clear the global input/event flag
        f = 0;

        // Return to the calling function
        return;
    }

    // Example display call retained as a comment
    // display_str("arif", 500);
}

//-----------------------------------------------------------
// Function: blinking_string
// Purpose : Alternate between the stored string and a blank display
//-----------------------------------------------------------
void blinking_string()
{
    // Read four characters from EEPROM address 0x0002 into fbuff
    PageRead_25LC512(0x0002, fbuff, 4);

    // Add a string terminator after the four characters
    fbuff[4] = '\0';

    // Display the stored string for a short duration
    display_str(fbuff, 100);

    // Display four spaces to create the blank part of the blink
    display_str("    ", 100);

    // Example UART output is retained as a comment
    //UART0_Str("ARIF");

    // Example string display call is retained as a comment
    //display_str("ARIF", 100);

    // Example blank display call is retained as a comment
    //display_str("    ", 100);

    // Check whether another part of the program requested exit
    if (r_flag == 1)
    {
        // The original index reset is disabled
        //index_val = 0;

        // Clear the exit request flag
        r_flag = 0;

        // Clear the global input/event flag
        f = 0;

        // Return to the calling function
        return;
    }
}

//-----------------------------------------------------------
// Function: scrolling_string
// Purpose : Read a string from EEPROM and display it in
//           successive four-character windows
//-----------------------------------------------------------
void scrolling_string()
{
    // An example local string is retained as a comment
    //u8 str[20] = "VECTOR INDIA   ";

    // Treat the scrolling buffer as a character string
    char *m = (char *)sbuff;

    // Index used to select successive starting positions
    u8 i;

    // Variable used to hold the received string length
    int len;

    // Read up to 30 bytes from EEPROM address 0x0008 into sbuff
    PageRead_25LC512(0x0008, sbuff, 30);

    // Find the length of the string stored in the buffer
    len = strlen(m);

    // Remove the final character from the string by replacing it with '\0'
    sbuff[len - 1] = '\0';

    // Add three spaces to the end of the string for scrolling padding
    strcat(m, "   ");

    // Display successive four-character windows through the original string
    for (i = 0; i < len - 1; i++)
    {
        // Display four characters beginning at the current buffer position
        display_str(&(sbuff[i]), 100);

        // An alternative local-string display call is retained as a comment
        //display_str(&(str[i]), 100);

        // Check whether another part of the program requested exit
        if (r_flag == 1)
        {
            // The original index reset is disabled
            //index_val = 0;

            // Clear the exit request flag
            r_flag = 0;

            // Clear the global input/event flag
            f = 0;

            // Return to the calling function
            return;
        }
    }
}

// Menu shown when the user enters text-edit mode
u8 menu2[] =
"\r\n------ TEXT EDIT MODE MENU ------\r\n"
"F. FIXED STRING\r\n"
"S. STRING WITH SCROLLING\r\n";

// Prompt displayed when requesting a fixed string
u8 str1[] = "\r\nEnter The Fixed String\r\n";

// Prompt displayed when requesting a scrolling string
u8 str2[] = "\r\nEnter The Scrolling String\r\n";

//-----------------------------------------------------------
// Function: text_edit_mode
// Purpose : Ask whether to edit fixed or scrolling text,
//           then save the received text to EEPROM
//-----------------------------------------------------------
void text_edit_mode()
{
    // Example display call is retained as a comment
    //display_str("    ", 100);

    // Example UART transmit-index reset is retained as a comment
    //tx_index = 0;

    // Example direct UART register write is retained as a comment
    //U0THR = menu2[tx_index++];

    // Send the text-edit menu over UART
    UART0_Str(menu2);

    // Example wait for a separate flag is retained as a comment
    //while(flag != 1);

    // Example transmit-index reset is retained as a comment
    //tx_index = 0;

    // Example flag reset is retained as a comment
    //flag = 0;

    // Reset the receive-buffer index before waiting for input
    index_val = 0;

    // Wait until the UART receive handler sets r_flag
    while (r_flag == 0);

    // Clear the receive-complete flag after input arrives
    r_flag = 0;

    // Allow a short delay before processing the received choice
    delay_ms(20);

    // Example index reset is retained as a comment
    //index_val = 0;

    // Select the text-edit operation using the first received character
    switch (rec_buff[0])
    {
        // Accept uppercase F for fixed-string editing
        case 'F':

        // Accept lowercase f for fixed-string editing
        case 'f':

            // Example direct UART register write is retained as a comment
            //U0THR = str1[tx_index++];

            // Prompt the user to enter the fixed string
            UART0_Str(str1);

            // Reset the receive-buffer index before receiving the string
            index_val = 0;

            // Wait until the UART receive handler sets r_flag
            while (r_flag == 0);

            // Clear the receive-complete flag after input arrives
            r_flag = 0;

            // Clear the global input/event flag
            f = 0;

            // Allow a short delay before writing the received text
            delay_ms(20);

            // Example index reset is retained as a comment
            //index_val = 0;

            // Example UART output is retained as a comment
            //UART0_Tx('F');

            // Write the received fixed string to EEPROM starting at 0x0002
            PageWrite_25LC512(0x0002, rec_buff);

            // Reset the receive-buffer index
            index_val = 0;

            // Finish processing the fixed-string case
            break;

        // Accept uppercase S for scrolling-string editing
        case 'S':

        // Accept lowercase s for scrolling-string editing
        case 's':

            // Example index reset is retained as a comment
            //index_val = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = str2[tx_index++];

            // Prompt the user to enter the scrolling string
            UART0_Str(str2);

            // Reset the receive-buffer index before receiving the string
            index_val = 0;

            // Wait until the UART receive handler sets r_flag
            while (r_flag == 0);

            // Clear the receive-complete flag after input arrives
            r_flag = 0;

            // Clear the global input/event flag
            f = 0;

            // Allow a short delay before clearing and writing EEPROM data
            delay_ms(20);

            // Example UART output is retained as a comment
            //UART0_Tx('S');

            // Example pointer declaration is retained as a comment
            //u8 *clr;

            // Example dynamic allocation is retained as a comment
            //clr = (u8*)calloc(30, 1);

            // Example EEPROM page write is retained as a comment
            //PageWrite_25LC512(0x0008, clr);

            // Clear 30 bytes beginning at EEPROM address 0x0008
            ClrStr(0X0008, 30);

            // Write three spaces beginning at EEPROM address 0x0008
            PageWrite_25LC512(0x0008, "   ");

            // Write the received scrolling text beginning at address 0x000B
            PageWrite_25LC512(0x000B, rec_buff);

            // Reset the receive-buffer index
            index_val = 0;

            // Finish processing the scrolling-string case
            break;
    }
}

// Menu shown when the user enters RTC editing mode
u8 menu_rtc[] = "\r\n***RTC EDITING MODE***\r\n"
"D.Edit Date\r\n"
"T.Edit Time\r\n";

// Prompt for date input; expected format includes day and date/month/year
u8 str3[] = "\r\nEnter The Date\r\nday date/month/year(Ex:5 15/05/2026) \r\n";

// Prompt for time input in hour:minute:second format
u8 str4[] = "\r\nEnter The Time\r\nhour:min:sec(Ex:04:20:40)\r\n";

// Message displayed when input does not match the expected format
u8 format[] = "\r\nInvalid Format\r\n";

// Message displayed when the day-of-week value is invalid
u8 day_str[] = "\r\nIncorrect Day\r\n";

// Message displayed when the month value is invalid
u8 month_str[] = "\r\nIncorrect Month\r\n";

// Message displayed when the date-of-month value is invalid
u8 date_str[] = "\r\nIncorrect Date\r\n";

// Message displayed when the year value is invalid
u8 year_str[] = "\r\nIncorrect Year\r\n";

// Message displayed when the hour value is invalid
u8 hour_str[] = "\r\nIncorrect Hour\r\n";

// Message displayed when the minute value is invalid
u8 min_str[] = "\r\nIncorrect Minute\r\n";

// Message displayed when the second value is invalid
u8 sec_str[] = "\r\nIncorrect second\r\n";

//-----------------------------------------------------------
// Function: edittime
// Purpose : Request, validate, and set the RTC time
//-----------------------------------------------------------
void edittime()
{
    // Variables for the entered hour, minute, and second
    int h, m, s;

    // Repeat the prompt until a valid time is entered
    while (1)
    {
        // Label used to repeat the time prompt after invalid input
        INPUT:

        // Example receive-index reset is retained as a comment
        //index_val = 0;

        // Example direct UART register write is retained as a comment
        //U0THR = str4[tx_index++];

        // Prompt the user to enter the time
        UART0_Str(str4);

        // Reset the receive-buffer index before accepting input
        index_val = 0;

        // Wait until the UART receive handler sets r_flag
        while (r_flag != 1);

        // Example receive-index reset is retained as a comment
        //index_val = 0;

        // Clear the receive-complete flag after input arrives
        r_flag = 0;

        // Clear the global input/event flag
        f = 0;

        // Treat the received bytes as a C string for sscanf()
        buffer = (char *)rec_buff;

        // Parse the entered time and require three numeric fields
        if (sscanf(buffer, "%d:%d:%d", &h, &m, &s) != 3)
        {
            // Example receive-index reset is retained as a comment
            //index_val = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = format[tx_index++];

            // Tell the user that the input format is invalid
            UART0_Str(format);

            // Return to the time prompt
            goto INPUT;
        }

        // Check that the hour is between 0 and 23
        if (!(h >= 0 && h <= 23))
        {
            // Example receive-index reset is retained as a comment
            //index_val = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = hour_str[tx_index++];

            // Tell the user that the hour value is invalid
            UART0_Str(hour_str);

            // Return to the time prompt
            goto INPUT;
        }

        // Check that the minute is between 0 and 59
        if (!(m >= 0 && m <= 59))
        {
            // Example transmit-index reset is retained as a comment
            //tx_index = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = min_str[tx_index++];

            // Tell the user that the minute value is invalid
            UART0_Str(min_str);

            // Return to the time prompt
            goto INPUT;
        }

        // Check that the second is between 0 and 59
        if (!(s >= 0 && s <= 59))
        {
            // Example transmit-index reset is retained as a comment
            //tx_index = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = sec_str[tx_index++];

            // Tell the user that the second value is invalid
            UART0_Str(sec_str);

            // Return to the time prompt
            goto INPUT;
        }

        // Set the RTC time after all three values pass validation
        SetRTCTimeInfo(h, m, s);

        // Exit the input loop after successfully setting the time
        break;
    }
}

//-----------------------------------------------------------
// Function: editdate
// Purpose : Request, validate, and set the RTC date and day
//-----------------------------------------------------------
void editdate()
{
    // Variables for day-of-week, date, month, year, and month length
    int d, dt, m, y, max_days;

    // Repeat the prompt until a valid date is entered
    while (1)
    {
        // Label used to repeat the date prompt after invalid input
        INPUT:

        // Example receive-index reset is retained as a comment
        //index_val = 0;

        // Example direct UART register write is retained as a comment
        //U0THR = str3[tx_index++];

        // Prompt the user to enter the day and date
        UART0_Str(str3);

        // Treat the received bytes as a C string for sscanf()
        buffer = (char *)rec_buff;

        // Reset the receive-buffer index before accepting input
        index_val = 0;

        // Wait until the UART receive handler sets r_flag
        while (r_flag != 1);

        // Example receive-index reset is retained as a comment
        //index_val = 0;

        // Clear the receive-complete flag after input arrives
        r_flag = 0;

        // Clear the global input/event flag
        f = 0;

        // Parse day-of-week and date/month/year; require four numeric fields
        if (sscanf(buffer, "%d %d/%d/%d", &d, &dt, &m, &y) != 4)
        {
            // Example receive-index reset is retained as a comment
            //index_val = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = format[tx_index++];

            // Tell the user that the input format is invalid
            UART0_Str(format);

            // Return to the date prompt
            goto INPUT;
        }

        // Check that the day-of-week value is between 1 and 7
        if (!(d >= 1 && d <= 7))
        {
            // Example receive-index reset is retained as a comment
            //index_val = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = day_str[tx_index++];

            // Tell the user that the day-of-week value is invalid
            UART0_Str(day_str);

            // Return to the date prompt
            goto INPUT;
        }

        // Check that the month value is between 1 and 12
        if (!(m >= 1 && m <= 12))
        {
            // Example transmit-index reset is retained as a comment
            //tx_index = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = month_str[tx_index++];

            // Tell the user that the month value is invalid
            UART0_Str(month_str);

            // Return to the date prompt
            goto INPUT;
        }

        // Calculate the number of days in February
        if (m == 2)
        {
            // Apply the Gregorian leap-year rule
            if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))
            {
                // February has 29 days in a leap year
                max_days = 29;
            }
            else
            {
                // February has 28 days in a non-leap year
                max_days = 28;
            }
        }

        // Set 30 days for April, June, September, and November
        else if (m == 4 || m == 6 || m == 9 || m == 11)
        {
            // These months have 30 days
            max_days = 30;
        }

        // Set 31 days for the remaining months
        else
        {
            // These months have 31 days
            max_days = 31;
        }

        // Check that the date-of-month is valid for the selected month
        if (!(dt >= 1 && dt <= max_days))
        {
            // Example transmit-index reset is retained as a comment
            //tx_index = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = date_str[tx_index++];

            // Tell the user that the date-of-month value is invalid
            UART0_Str(date_str);

            // Return to the date prompt
            goto INPUT;
        }

        // Check that the year is between 0 and 2030
        if (!(y >= 0 && y <= 2030))
        {
            // Example transmit-index reset is retained as a comment
            //tx_index = 0;

            // Example direct UART register write is retained as a comment
            //U0THR = year_str[tx_index++];

            // Tell the user that the year value is invalid
            UART0_Str(year_str);

            // Return to the date prompt
            goto INPUT;
        }

        // Set the RTC date, month, and year after validation
        SetRTCDateInfo(dt, m, y);

        // Set the RTC day-of-week value
        SetRTCDay(d);

        // Exit the input loop after successfully setting the date
        break;
    }
}

//-----------------------------------------------------------
// Function: time_edit_mode
// Purpose : Display the RTC edit menu and call the selected
//           date or time editing function
//-----------------------------------------------------------
void time_edit_mode()
{
    // Clear the display by showing four blank characters
    display_str("    ", 100);

    // Reset the receive-buffer index before showing the menu
    index_val = 0;

    // Example direct UART register write is retained as a comment
    //U0THR = menu_rtc[tx_index++];

    // Send the RTC editing menu over UART
    UART0_Str(menu_rtc);

    // Reset the receive-buffer index before accepting the menu choice
    index_val = 0;

    // Wait until the UART receive handler sets r_flag
    while (r_flag != 1);

    // Clear the receive-complete flag after input arrives
    r_flag = 0;

    // Select date or time editing based on the first received character
    switch (rec_buff[0])
    {
        // Accept uppercase D to edit the date
        case 'D':

        // Accept lowercase d to edit the date
        case 'd':

            // Prompt for and update the RTC date and day
            editdate();

            // Report that the date update completed
            UART0_Str("Date Updated successful\r\n");

            // Example receive-index reset is retained as a comment
            //index_val = 0;

            // Finish processing the date-edit case
            break;

        // Accept uppercase T to edit the time
        case 'T':

        // Accept lowercase t to edit the time
        case 't':

            // Prompt for and update the RTC time
            edittime();

            // Report that the time update completed
            UART0_Str("Time Updated successful\r\n");

            // Example receive-index reset is retained as a comment
            //index_val = 0;

            // Finish processing the time-edit case
            break;
    }
}