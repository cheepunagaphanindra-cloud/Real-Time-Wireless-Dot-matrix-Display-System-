/*-------------------------------------------------------------------
File: uart.c
Purpose: Configure UART0, provide transmit and receive functions,
         handle UART interrupts, and format integer and float output.
---------------------------------------------------------------------*/

// Include LPC21xx UART and pin-control register definitions
#include <LPC21xx.H>

// Include UART function declarations
#include "uart.h"

// Include project-specific type definitions
#include "types.h"

// Set the UART receive-buffer capacity
#define MAX 128

// Buffer allocated for received UART characters
u8 rx_buf[MAX];

// Index used when filling the receive buffer
u8 rx_index = 0;

// Flag intended to indicate that a complete receive operation finished
u8 rx_done = 0;

// Variable for a received character
u8 rx_data = 0;

// Index used by the optional menu-transmit code
u8 tx_index = 0;

// General-purpose flag used by the optional receive code
u32 flag = 0;

// Refer to the size variable defined in another source file
extern u32 size;

// A second rx_data declaration is retained as a comment
// u8 rx_data;

// The following menu definition is retained as disabled code
//char menu[] =
//"\r\n------ DOT MATRIX MENU ------\r\n"
//"1. FIXED STRING\r\n"
//"2. FIXED STRING WITH BLINKING\r\n"
//"3. STRING WITH SCROLLING\r\n"
//"4. TIME DISPLAY\r\n"
//"5. RTC DISPLAY WITH SCROLLING\r\n"
//"6. TEMPERATURE DISPLAY\r\n"
//"7. TEXT EDIT MODE\r\n"
//"8. TIME EDIT MODE\r\n"
//"9. EXIT\r\n"
//"Enter Choice:\r\n";

//-----------------------------------------------------------
// Function: UART0_Init
// Purpose : Configure UART0 pins, baud rate, interrupts,
//           and its VIC interrupt vector
//-----------------------------------------------------------
void UART0_Init(void)
{
    // Select UART0 TXD0 on P0.0 and RXD0 on P0.1
    PINSEL0 |= 0x00000005; // P0.0 TXD0, P0.1 RXD0

    // Enable access to the baud-rate divisor and select 8-bit data
    U0LCR = 0x83; // 8-bit, 1 stop bit, enable divisor

    // Set the low byte of the baud-rate divisor for approximately 9600 baud
    U0DLL = 97; // 9600 baud when PCLK is 15 MHz

    // Set the high byte of the baud-rate divisor to zero
    U0DLM = 0;

    // Disable divisor access and configure 8-bit data format
    U0LCR = 0x03;

    // Enable UART receive and transmit-holding-register interrupts
    U0IER = 0x03; // Enable RX and TX interrupts

    // Set the UART0 interrupt service routine as VIC vector slot 0
    VICVectAddr0 = (unsigned)UART0_ISR;

    // Enable vector slot 0 and select UART0 interrupt source number 6
    VICVectCntl0 = 0x20 | 6;

    // Enable UART0 interrupt source number 6 in the VIC
    VICIntEnable = 1 << 6;
}

// Optional menu-sending function retained as disabled code
//void UART_SendMenu()
//{
//    // Reset the menu position to its first character
//    // tx_index = 0;
//
//    // Send the first menu character directly to UART
//    // U0THR = menu[tx_index++];
//
//    // Send the complete menu using the string function
//    UART0_Str(menu);
//}

//-----------------------------------------------------------
// Function: UART0_ISR
// Purpose : Handle UART0 receive and transmit interrupts
//-----------------------------------------------------------
void UART0_ISR(void) __irq
{
    // Store the UART interrupt identification register value
    u32 status = U0IIR;

    // Check whether the interrupt reports received data
    // RX interrupt
    if ((status & 0x06) == 0x04)
    {
        // Read the received character from the UART receive buffer
        char ch = U0RBR;

        // Assigning the received character to rx_data is currently disabled
        //        rx_data = ch;

        // Setting the general-purpose receive flag is currently disabled
        //        flag = 1;
        //

        // The following code for detecting Enter is retained as disabled code
        //        if (ch == '\r')   // ENTER pressed
        //        {
        //            rx_buf[rx_index] = '\0';
        //            rx_index = 0;
        //            rx_done = 1;
        //        }
        //        else
        //        {
        //            rx_buf[rx_index++] = ch;
        //        }
    }

    // Check whether the transmit-holding register is empty
    // TX interrupt (THRE empty)
    if ((status & 0x02) == 0x02)
    {
        // Optional menu-character transmission is currently disabled
        //        if (menu[tx_index] != '\0')
        //        {
        //            U0THR = menu[tx_index++];
        //        }
        //        else
        //        {
        //            tx_index = 0;
        //            U0IER &= ~(1 << 1);   // Disable TX interrupt
        //        }
    }

    // Acknowledge completion of the interrupt to the VIC
    VICVectAddr = 0;
}

//-----------------------------------------------------------
// Function: UART0_TxChar
// Purpose : Transmit one character through UART0
//-----------------------------------------------------------
void UART0_TxChar(char ch)
{
    // Load the character into the UART0 transmit-holding register
    U0THR = ch;

    // Wait until the transmitter holding register is empty
    while (!(U0LSR & (1 << 5))); // wait until transmission is complete
}

//-----------------------------------------------------------
// Function: UART0_TxString
// Purpose : Transmit a null-terminated string through UART0
//-----------------------------------------------------------
void UART0_TxString(char *p)
{
    // Continue transmitting until the string terminator is reached
    while (*p)
    {
        // Send the current character and advance to the next one
        UART0_TxChar(*p++);
    }
}

//-----------------------------------------------------------
// Function: UART0_RxChar
// Purpose : Wait for and return one character from UART0
//-----------------------------------------------------------
char UART0_RxChar()
{
    // Wait until the UART line-status register reports received data
    while (!(U0LSR & 0x01)); // wait until data is received

    // Read and return the received character
    return U0RBR;
}

//-----------------------------------------------------------
// Function: UART0_RxString
// Purpose : Receive characters until Enter is pressed,
//           terminate the buffer, and return its address
//-----------------------------------------------------------
char *UART0_RxString(char *buf)
{
    // Index used to store received characters in the caller's buffer
    int i = 0;

    // Temporary variable for each received character
    char ch;

    // Keep receiving characters until a carriage return is received
    while (1)
    {
        // Receive one character from UART0
        ch = UART0_RxChar();

        // Stop receiving when Enter is pressed
        if (ch == '\r') // ENTER pressed
            break;

        // Store the received character and advance the buffer index
        buf[i++] = ch;
    }

    // Add a null terminator so the received data forms a C string
    buf[i] = '\0'; // string termination

    // Return the address of the received string
    return buf;
}

//-----------------------------------------------------------
// Function: UART0_Int
// Purpose : Convert an unsigned integer to decimal digits
//           and transmit them through UART0
//-----------------------------------------------------------
void UART0_Int(unsigned int n)
{
    // Buffer used to store the converted digits in reverse order
    unsigned char a[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    // Index used to store and retrieve digits
    int i = 0;

    // Handle zero separately because the digit-extraction loop would skip it
    if (n == 0)
    {
        // Transmit the character '0'
        UART0_TxChar('0');

        // Return after sending zero
        return;
    }
    else
    {
        // Extract decimal digits until the number becomes zero
        while (n > 0)
        {
            // Convert the last digit to its ASCII character and store it
            a[i++] = (n % 10) + 48;

            // Remove the digit that was just converted
            n = n / 10;
        }

        // Move the index back to the last stored digit
        --i;

        // Transmit the digits in reverse storage order
        for (; i >= 0; i--)
        {
            // Send the current digit character
            UART0_TxChar(a[i]);
        }
    }
}

//-----------------------------------------------------------
// Function: UART0_Float
// Purpose : Transmit the integer part and two fractional
//           digits of a floating-point value
//-----------------------------------------------------------
void UART0_Float(float f)
{
    // Variable used to hold the integer portion
    int x;

    // Temporary variable used to calculate the fractional portion
    float temp;

    // Convert the floating-point value to its integer portion
    x = f;

    // Transmit the integer portion
    UART0_Int(x);

    // Transmit the decimal point
    UART0_TxChar('.');

    // Scale the fractional portion to two decimal digits
    temp = (f - x) * 100;

    // Convert the scaled fractional portion to an integer
    x = temp;

    // Transmit the fractional digits as an integer
    UART0_Int(x);
}

/*
Optional text-edit example retained as disabled code.
It shows UART prompts, waiting for a receive flag, and checking rx_data.
void Text_edit()
{
    // Send the fixed-string menu option
     UART0_TxString("1.FIXED STRING\r\n");

    // Send the scrolling-string menu option
     UART0_TxString("2.STRING WITH SCROLLING\r\n");

    // Wait until the receive flag is set
     while(flag != 1);

    // Clear the receive flag
         flag = 0;

    // Reset the transmit index
         tx_index = 0;

    // Check whether the received selection equals 1
         if(rx_data == 1)
         {
             // Wait until a complete string has been received
                     while(rx_done != 1)

             // Clear the receive-complete flag
                     rx_done = 0;
         }
*/