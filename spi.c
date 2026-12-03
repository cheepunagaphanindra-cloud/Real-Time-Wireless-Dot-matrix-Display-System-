/*-------------------------------------------------------------------
File: spi.c
Purpose: Configure the LPC21xx SPI0 peripheral as a master and
         transfer one byte over the SPI bus.
---------------------------------------------------------------------*/

// Original source-file label retained
/* spi.c */

// Include LPC21xx peripheral register definitions
#include <LPC21xx.h>

// Include project-specific type definitions
#include "types.h"

// Include SPI pin, mode, and status-bit definitions
#include "spi_defines.h"

// Store the SPI status-register value
u8 stat;

//-----------------------------------------------------------
// Function: Init_SPI0
// Purpose : Configure SPI0 pins, clock, mode, and chip select
//-----------------------------------------------------------
void Init_SPI0(void)
{
    // Select SPI pin functions and set the SPI clock divider to 60
    // Original comment identifies these as the SPI pin-function settings
    PINSEL0 = SCK0 | MISO0 | MOSI0; // select SPI pin functionality

    // Set the SPI bit-clock rate divider
    S0SPCCR = 60; // bit clock rate

    // Configure SPI as master, using mode 3 and MSB-first transfer
    S0SPCR = (MSTR | Mode_3); // SPI module in master mode,

    // Original comment describes CPOL = 1, CPHA = 1, and MSB-first transfer
    // CPOL = 1, CPHA = 1, MSB first

    // An alternative chip-select set operation is retained as a comment
    //IOSET0 = CS;

    // Set the chip-select output latch high
    IOPIN0 |= CS;

    // Configure the chip-select pin as an output
    IODIR0 |= CS;
}

//-----------------------------------------------------------
// Function: SPI0
// Purpose : Transfer one byte and return the byte received
//           during the same SPI transaction
//-----------------------------------------------------------
u8 SPI0(u8 data)
{
    // Read the SPI status register
    stat = S0SPSR; // clear SPIF

    // Write the outgoing byte to the SPI data register
    S0SPDR = data; // load SPI transmit register

    // Wait until the SPI peripheral sets the transfer-complete flag
    while ((S0SPSR & SPIF) == 0); // wait for transmission to complete

    // Read and return the received byte from the SPI data register
    return S0SPDR; // read SPI data register and place into buffer
}

// Original source-file ending comment retained
/* end of spi.c */