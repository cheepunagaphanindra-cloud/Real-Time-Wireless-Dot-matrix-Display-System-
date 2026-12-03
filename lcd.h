/*-------------------------------------------------------------------
File: lcd.h
Purpose: Declare the LCD initialization, command, data, text,
         numeric, and custom-character functions.
---------------------------------------------------------------------*/

// Include project-specific types used by the function declarations
#include "types.h"

//-----------------------------------------------------------
// Function: InitLCD
// Purpose : Declare the LCD initialization function
//-----------------------------------------------------------
void InitLCD(void);

//-----------------------------------------------------------
// Function: CmdLCD
// Purpose : Declare the function that sends a command byte
//-----------------------------------------------------------
void CmdLCD(u8);

//-----------------------------------------------------------
// Function: CharLCD
// Purpose : Declare the function that sends a character/data byte
//-----------------------------------------------------------
void CharLCD(u8);

//-----------------------------------------------------------
// Function: DispLCD
// Purpose : Declare the function that writes a byte to the LCD bus
//-----------------------------------------------------------
void DispLCD(u8);

//-----------------------------------------------------------
// Function: StrLCD
// Purpose : Declare the function that displays a null-terminated string
//-----------------------------------------------------------
void StrLCD(u8 *);

//-----------------------------------------------------------
// Function: IntLCD
// Purpose : Declare the function that displays a signed integer
//-----------------------------------------------------------
void IntLCD(s32);

//-----------------------------------------------------------
// Function: FltLCD
// Purpose : Declare the floating-point display function
//-----------------------------------------------------------
void FltLCD(f32);

//-----------------------------------------------------------
// Function: StoreCustCharFont
// Purpose : Declare the custom-character data function
//-----------------------------------------------------------
void StoreCustCharFont(void);