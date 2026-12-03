/*-------------------------------------------------------------------
File: spi_eeprom.h
Purpose: Declare command, byte, page, and range-clear functions
         for the 25LC512 SPI EEPROM.
---------------------------------------------------------------------*/

// Original source-file label retained
/* spi_eeprom.h */

// Prevent this header from being included more than once
#ifndef __SPI_EEPROM_H__
#define __SPI_EEPROM_H__

// Include project-specific types used in the EEPROM declarations
#include "types.h"

// Declare the function that sends a command to the EEPROM
void Cmd_25LC512(u8 cmd);

// Declare the function that writes one byte to an EEPROM address
void ByteWrite_25LC512(u16 wBuffAddr, u8 dat);

// Declare the function that reads one byte from an EEPROM address
u8 ByteRead_25LC512(u16 rBuffAddr);

// Declare the function that writes a null-terminated buffer to EEPROM
void PageWrite_25LC512(u16 pageStartAddr, u8 *ptr128Bytes);

// Declare the function that reads a requested number of bytes from EEPROM
void PageRead_25LC512(u16 pageStartAddr, u8 *ptr128Bytes, u8);

// Declare the function that writes zero bytes over an EEPROM range
void ClrStr(u16 pageStartAddr, u32 len);

// End the multiple-inclusion guard
#endif