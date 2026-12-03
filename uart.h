/*-------------------------------------------------------------------
File: uart.h
Purpose: Declare UART0 initialization, transmit, receive,
         formatting, menu, and interrupt functions.
---------------------------------------------------------------------*/

// Declare the function that starts sending the UART menu
void UART_SendMenu(void);

// Declare the UART0 initialization function
void UART0_Init(void);

// Declare the function that transmits one character
void UART0_TxChar(char ch);

// Declare the function that transmits a null-terminated string
void UART0_TxString(char *p);

// Declare the function that waits for and receives one character
char UART0_RxChar(void);

// Declare the function that receives a string into the supplied buffer
char *UART0_RxString(char *buf);

// Declare the function that transmits an unsigned integer
void UART0_Int(unsigned int);

// Declare the function that transmits a floating-point value
void UART0_Float(float);

// Declare the UART0 interrupt service routine using the compiler's IRQ attribute
void UART0_ISR(void) __irq;