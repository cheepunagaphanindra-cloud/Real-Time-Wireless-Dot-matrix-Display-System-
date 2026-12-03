/*-------------------------------------------------------------------
File: dot_matrix.h
Purpose: Declare the dot-matrix initialization, display, scrolling,
         text-editing, and RTC-editing functions.
---------------------------------------------------------------------*/

//-----------------------------------------------------------
// Function: Init_dotmatrix
// Purpose : Declare the dot-matrix initialization function
//-----------------------------------------------------------
void Init_dotmatrix(void);

//-----------------------------------------------------------
// Function: display_str
// Purpose : Declare the function that displays a string;
//           parameters are the string pointer and display duration
//-----------------------------------------------------------
void display_str(u8 *, u32);

//-----------------------------------------------------------
// Function: Displaytime
// Purpose : Declare the function that displays minute and
//           second values with a display duration
//-----------------------------------------------------------
void Displaytime(u32, u32, u32);

//-----------------------------------------------------------
// Function: Displaytemperature
// Purpose : Declare the function that displays a temperature
//           value with a display duration
//-----------------------------------------------------------
void Displaytemperature(u32, u32);

//-----------------------------------------------------------
// Function: fixed_string
// Purpose : Declare the fixed-string display mode
//-----------------------------------------------------------
void fixed_string(void);

//-----------------------------------------------------------
// Function: blinking_string
// Purpose : Declare the blinking-string display mode
//-----------------------------------------------------------
void blinking_string(void);

//-----------------------------------------------------------
// Function: scrolling_string
// Purpose : Declare the scrolling-string display mode
//-----------------------------------------------------------
void scrolling_string(void);

//-----------------------------------------------------------
// Function: scrolling_rtc
// Purpose : Declare the function that scrolls a character string
//-----------------------------------------------------------
void scrolling_rtc(char *);

//-----------------------------------------------------------
// Function: time_edit_mode
// Purpose : Declare the RTC date/time editing menu
//-----------------------------------------------------------
void time_edit_mode(void);

//-----------------------------------------------------------
// Function: text_edit_mode
// Purpose : Declare the display-text editing menu
//-----------------------------------------------------------
void text_edit_mode(void);