/*-------------------------------------------------------------------
File: spi_eeprom_defines.h
Purpose: Define the SPI instruction codes used to communicate
         with the 25LC512 EEPROM.
---------------------------------------------------------------------*/

// Original source-file label retained
/* spi_eeprom_defines.h */

// Prevent this header from being included more than once
#ifndef __SPI_EEPROM_DEFINES_H__
#define __SPI_EEPROM_DEFINES_H__

//-----------------------------------------------------------
// 25LC512 EEPROM instruction codes
//-----------------------------------------------------------

// EEPROM READ instruction
#define READ  0x03

// EEPROM WRITE instruction
#define WRITE 0x02

// EEPROM Write Disable instruction
#define WRDI  0x04

// EEPROM Write Enable instruction
#define WREN  0x06

// End the multiple-inclusion guard
#endif