/*-------------------------------------------------------------------
File: spi_defines.h
Purpose: Define SPI0 pin-function masks, chip-select pin mask,
         SPI control-register settings, and the transfer status flag.
---------------------------------------------------------------------*/

// Original source-file label retained
/* spi_defines.h */

// Prevent this header from being included more than once
#ifndef __SPI_DEFINES_H__
#define __SPI_DEFINES_H__

//-----------------------------------------------------------
// SPI0 pin-function selection masks
//-----------------------------------------------------------

// PINSEL0 mask for SPI0 clock on P0.4
#define SCK0  0x00000100

// PINSEL0 mask for SPI0 MISO on P0.5
#define MISO0 0x00000400

// PINSEL0 mask for SPI0 MOSI on P0.6
#define MOSI0 0x00001000

// GPIO bit mask for chip select on P0.7
#define CS (1 << 7)

//-----------------------------------------------------------
// SPI control-register mode settings
//-----------------------------------------------------------

// SPI mode 0: CPOL = 0 and CPHA = 0
#define Mode_0 0x00

// SPI mode 1: CPOL = 0 and CPHA = 1
#define Mode_1 0x08

// SPI mode 2: CPOL = 1 and CPHA = 0
#define Mode_2 0x10

// SPI mode 3: CPOL = 1 and CPHA = 1
#define Mode_3 0x18

// Control-register bit that configures SPI0 as master
#define MSTR (1 << 5)

// Control-register bit that selects least-significant-bit-first transmission;
// when clear, the default is most-significant-bit-first
#define LSBF (1 << 6)

//-----------------------------------------------------------
// SPI status-register bit
//-----------------------------------------------------------

// Status flag set when an SPI data transfer is complete
#define SPIF (1 << 7)

// End the multiple-inclusion guard
#endif