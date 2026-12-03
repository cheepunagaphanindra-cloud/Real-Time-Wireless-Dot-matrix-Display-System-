/*-------------------------------------------------------------------
File: uart_interrupt.h
Purpose: Define UART0 clock, baud-rate, pin, interrupt, and register
         settings, and declare the UART interrupt functions.
---------------------------------------------------------------------*/

// Main oscillator frequency set to 12 MHz
#define FOSC 12000000

// CPU clock used for the UART baud-rate calculation
#define CCLK1 (5 * FOSC)

// Peripheral clock used by UART0
#define PCLK1 (CCLK1 / 4)

// UART communication speed set to 9600 baud
#define BAUD 9600

// Calculate the UART baud-rate divisor from PCLK and BAUD
#define DIVISOR (PCLK1 / (16 * BAUD))

// VIC interrupt channel number assigned to UART0
#define UART0_CHNO 6

//-----------------------------------------------------------
// UART0 pin-function settings
//-----------------------------------------------------------

// Function-selection value for UART0 TXD0 on P0.0
#define TXD0_EN (1 << 0)

// Function-selection value for UART0 RXD0 on P0.1
#define RXD0_EN (1 << 2)

//-----------------------------------------------------------
// UART line-control and status-register bit definitions
//-----------------------------------------------------------

// UART word-length setting for 8-bit data
#define _8BIT 3

// Select the 8-bit word-length setting
#define WORD_LEN_SEL _8BIT

// Line Control Register bit that enables divisor-register access
#define DLAB_BIT 7

// Line Status Register bit that indicates received data is available
#define DR_BIT 0

// Line Status Register bit that indicates the transmit register is empty
#define THRE_BIT 5

// Line Status Register bit that indicates the transmitter is empty
#define TEMT_BIT 6

//-----------------------------------------------------------
// UART interrupt-enable settings
//-----------------------------------------------------------

// Enable the received-data-available interrupt
#define RBR_INTERRUPT_EN (1 << 0)

// Enable the transmit-holding-register-empty interrupt
#define THRE_INTERRUPT_EN (1 << 1)

//-----------------------------------------------------------
// UART function declarations
//-----------------------------------------------------------

// Declare the UART0 initialization function
void UART0_init(void);

// Declare the function that transmits one character
void UART0_Tx(unsigned char);

// Declare the function that transmits a null-terminated string
void UART0_Str(unsigned char *);

// Declare the function that sends the UART menu
void UART_SendMenu(void);