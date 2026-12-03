/*-------------------------------------------------------------------
File: spi_eemprom.c
Purpose: Implement command, byte-read/write, page-read/write, and
         string-clear operations for the 25LC512 SPI EEPROM.
---------------------------------------------------------------------*/

// Original source-file label retained
/* spi_eemprom.c */

// Include LPC21xx peripheral register definitions
#include <LPC21xx.h>

// Include project-specific type definitions
#include "types.h"

// Include SPI pin, mode, and status definitions
#include "spi_defines.h"

// Include SPI initialization and transfer declarations
#include "spi.h"

// Include 25LC512 EEPROM command definitions
#include "spi_eeprom_defines.h"

// Include 25LC512 EEPROM function declarations
#include "spi_eeprom.h"

// Include software delay function declarations
#include "delay.h"

//-----------------------------------------------------------
// Function: Cmd_25LC512
// Purpose : Send a command to the 25LC512 EEPROM
//-----------------------------------------------------------
void Cmd_25LC512(u8 cmd)
{
    // Pull chip select low to begin an EEPROM transaction
    IOCLR0 = CS;

    // Send the command byte, such as WREN or WRDI
    SPI0(cmd); // issue WREN/WRDI

    // Pull chip select high to end the EEPROM transaction
    IOSET0 = CS;
}

//-----------------------------------------------------------
// Function: ByteWrite_25LC512
// Purpose : Write one byte to the specified EEPROM address
//-----------------------------------------------------------
void ByteWrite_25LC512(u16 addr, u8 dat)
{
    // Enable the EEPROM write latch before writing
    Cmd_25LC512(WREN); // activate write enable latch

    // Pull chip select low to begin the write transaction
    IOCLR0 = CS;

    // Send the EEPROM WRITE instruction
    SPI0(WRITE); // issue WRITE instruction

    // Send the most-significant byte of the 16-bit address
    SPI0(addr >> 8); // MSB of 16-bit address location

    // Send the least-significant byte of the address
    SPI0(addr); // LSB of 16-bit address location

    // Send the data byte to be stored at the address
    SPI0(dat); // data for that address location

    // Pull chip select high to finish the write transaction
    IOSET0 = CS;

    // Wait for the EEPROM's internal write cycle to complete
    delay_ms(10);

    // Disable the EEPROM write latch after writing
    Cmd_25LC512(WRDI); // disable/deactivate write enable latch
}

//-----------------------------------------------------------
// Function: ByteRead_25LC512
// Purpose : Read one byte from the specified EEPROM address
//-----------------------------------------------------------
u8 ByteRead_25LC512(u16 addr)
{
    // Variable to store the received EEPROM byte
    u8 dat;

    // Pull chip select low to begin the read transaction
    IOCLR0 = CS;

    // Send the EEPROM READ instruction
    SPI0(READ); // issue READ instruction

    // Send the most-significant byte of the 16-bit address
    SPI0(addr >> 8); // MSB of 16-bit address location to be read

    // Send the least-significant byte of the address
    SPI0(addr); // LSB of 16-bit address location to be read

    // Send a dummy byte while receiving the stored EEPROM data
    dat = SPI0(0x00); // sending dummy data and reading from location

    // Pull chip select high to finish the read transaction
    IOSET0 = CS;

    // Return the byte read from EEPROM
    return dat;
}

//-----------------------------------------------------------
// Function: PageRead_25LC512
// Purpose : Read multiple bytes beginning at an EEPROM address
//-----------------------------------------------------------
void PageRead_25LC512(u16 pageStartAddr, u8 *ptr128Bytes, u8 len)
{
    // Index used to copy the requested number of bytes
    u16 i;

    // Pull chip select low to begin the read transaction
    IOCLR0 = CS;

    // Send the EEPROM READ instruction
    SPI0(READ); // Issue READ instruction

    // Send the most-significant byte of the starting address
    SPI0(pageStartAddr >> 8); // MSB of address

    // Send the least-significant byte of the starting address
    SPI0(pageStartAddr); // LSB of address

    // Read len bytes from consecutive EEPROM addresses
    for (i = 0; i < len; i++)
    {
        // Send a dummy byte and store the received EEPROM byte
        ptr128Bytes[i] = SPI0(0x00); // Send dummy byte and read data
    }

    // Pull chip select high to finish the read transaction
    IOSET0 = CS;
}

//-----------------------------------------------------------
// Function: PageWrite_25LC512
// Purpose : Write a null-terminated buffer starting at an
//           EEPROM address
//-----------------------------------------------------------
void PageWrite_25LC512(u16 pageStartAddr, u8 *ptr128Bytes)
{
    // Enable the EEPROM write latch before writing
    Cmd_25LC512(WREN); // activate write enable latch

    // Pull chip select low to begin the write transaction
    IOCLR0 = CS;

    // Send the EEPROM WRITE instruction
    SPI0(WRITE); // issue WRITE instruction

    // Send the most-significant byte of the starting address
    SPI0(pageStartAddr >> 8); // MSB of 16-bit start-of-page address

    // Send the least-significant byte of the starting address
    SPI0(pageStartAddr); // LSB of 16-bit start-of-page address

    // Send bytes until a null terminator is reached
    while (*ptr128Bytes)
    {
        // Send the current buffer byte, then advance the pointer
        SPI0(*ptr128Bytes++);
    }

    // Pull chip select high to finish the write transaction
    IOSET0 = CS;

    // Wait for the EEPROM's internal write cycle to complete
    delay_ms(10);

    // Disable the EEPROM write latch after writing
    Cmd_25LC512(WRDI); // disable/deactivate write enable latch
}

//-----------------------------------------------------------
// Function: ClrStr
// Purpose : Write zero bytes over a specified EEPROM range
//-----------------------------------------------------------
void ClrStr(u16 pageStartAddr, u32 len)
{
    // Index used to write the requested number of zero bytes
    int i;

    // Enable the EEPROM write latch before writing
    Cmd_25LC512(WREN); // activate write enable latch

    // Pull chip select low to begin the write transaction
    IOCLR0 = CS;

    // Send the EEPROM WRITE instruction
    SPI0(WRITE); // issue WRITE instruction

    // Send the most-significant byte of the starting address
    SPI0(pageStartAddr >> 8); // MSB of 16-bit start-of-page address

    // Send the least-significant byte of the starting address
    SPI0(pageStartAddr); // LSB of 16-bit start-of-page address

    // Write zero bytes for the requested length
    for (i = 0; i < len; i++)
    {
        // Send one zero byte to the EEPROM
        SPI0(0X00);
    }

    // Pull chip select high to finish the write transaction
    IOSET0 = CS;

    // Wait for the EEPROM's internal write cycle to complete
    delay_ms(10);

    // Disable the EEPROM write latch after writing
    Cmd_25LC512(WRDI); // disable/deactivate write enable latch
}