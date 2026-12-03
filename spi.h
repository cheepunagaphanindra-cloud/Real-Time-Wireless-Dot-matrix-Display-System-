/*-------------------------------------------------------------------
File: spi.h
Purpose: Declare the SPI0 initialization function and byte-transfer
         function.
---------------------------------------------------------------------*/

// Original source-file label retained
/* spi.h */

// Prevent this header from being included more than once
#ifndef __SPI_H__
#define __SPI_H__

// Include project-specific types used by the SPI function declarations
#include "types.h"

//-----------------------------------------------------------
// Function: Init_SPI0
// Purpose : Declare the SPI0 initialization function
//-----------------------------------------------------------
void Init_SPI0(void);

//-----------------------------------------------------------
// Function: SPI0
// Purpose : Declare the function that transfers one byte
//           and returns the received byte
//-----------------------------------------------------------
u8 SPI0(u8);

// End the multiple-inclusion guard
#endif