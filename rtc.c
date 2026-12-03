/*-------------------------------------------------------------------
File: rtc.c
Purpose: Initialize and access the LPC21xx real-time clock, set and
         read time/date values, display minutes and seconds, and
         scroll formatted RTC information on the dot-matrix display.
---------------------------------------------------------------------*/

// Include LPC21xx peripheral register definitions
#include <LPC21xx.H>

// Include formatted output functions such as sprintf()
#include <stdio.h>

// Include RTC clock and prescaler definitions
#include "rtc_defines.h"

// Include project-specific type definitions
#include "types.h"

// Include LCD function declarations used by the commented-out examples
#include "lcd.h"

// Include RTC function declarations
#include "rtc.h"

// Include UART function declarations
#include "uart.h"

// Include software delay function declarations
#include "delay.h"

// Include dot-matrix display function declarations
#include "dot_matrix.h"

// Include UART receive-flag declarations
#include "uart_interrupt.h"

// Refer to flags defined in another source file
extern u8 r_flag, f;

// Global buffer for formatted RTC text
char timestr[100];

// Global variables that hold the current RTC values
s32 hour, min, sec, date, month, year, day;

// Names used to convert the RTC day number into text
char *days[] = {"SUNDAY", "MONDAY", "TUEDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY"};

// Array of weekday names; this duplicates the names in days[]
char week[][10] = {"SUNDAY", "MONDAY", "TUEDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY"};

/*
Initialize the Real-Time Clock (RTC)
This function disables the RTC, sets the prescaler values,
and then enables the RTC.
*/
//-----------------------------------------------------------
// Function: RTC_Init
// Purpose : Reset and enable the RTC
//-----------------------------------------------------------
void RTC_Init(void)
{
    // Disable and reset the RTC before configuring it
    CCR = RTC_RESET;

    // Use the LPC2148-specific RTC setup when this macro is defined
#ifdef _LPC2148

    // Enable the RTC and select its clock source
    CCR = RTC_ENABLE | RTC_CLKSRC;

#else

    // Configure the integer part of the RTC prescaler
    PREINT = PREINT_VAL;

    // Configure the fractional part of the RTC prescaler
    PREFRAC = PREFRAC_VAL;

    // Enable the RTC
    CCR = RTC_ENABLE;

    // End the LPC2148-specific conditional branch
#endif
}

//-----------------------------------------------------------
// Function: setrtc
// Purpose : Set the RTC to a fixed example time and date
//-----------------------------------------------------------
void setrtc(void)
{
    // Set the time to 12:14:00
    SetRTCTimeInfo(12, 14, 00);

    // Set the date to 30 October 2025
    SetRTCDateInfo(30, 10, 2025);

    // Set the day-of-week value to 4
    SetRTCDay(4);
}

/*
Get the current RTC time
hour Pointer to store the current hour
minute Pointer to store the current minute
second Pointer to store the current second
*/
//-----------------------------------------------------------
// Function: GetRTCTimeInfo
// Purpose : Read the current RTC hour, minute, and second
//-----------------------------------------------------------
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    // Copy the RTC hour register into the caller's variable
    *hour = HOUR;

    // Copy the RTC minute register into the caller's variable
    *minute = MIN;

    // Copy the RTC second register into the caller's variable
    *second = SEC;
}

/*
Display the RTC time on LCD
hour value (0 23)
minute value (0 59)
second value (0 59) separated by ':'
*/

// The LCD time-display implementation is disabled
//void DisplayRTCTime(u32 hour, u32 minute, u32 second)
//{
//    // Move the LCD cursor to the first row
//    CmdLCD(0x80);
//
//    // Display the tens digit of the hour
//    CharLCD((hour / 10) + 48);
//
//    // Display the ones digit of the hour
//    CharLCD((hour % 10) + 48);
//
//    // Display the separator between hours and minutes
//    CharLCD(':');
//
//    // Display the tens digit of the minute
//    CharLCD((minute / 10) + 48);
//
//    // Display the ones digit of the minute
//    CharLCD((minute % 10) + 48);
//
//    // Display the separator between minutes and seconds
//    CharLCD(':');
//
//    // Display the tens digit of the second
//    CharLCD((second / 10) + 48);
//
//    // Display the ones digit of the second
//    CharLCD((second % 10) + 48);
//}

/*
Get the current RTC date
date Pointer to store the current date
month Pointer to store the current month
year Pointer to store the current year
*/
//-----------------------------------------------------------
// Function: GetRTCDateInfo
// Purpose : Read the current RTC date, month, and year
//-----------------------------------------------------------
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    // Copy the RTC day-of-month register into the caller's variable
    *date = DOM;

    // Copy the RTC month register into the caller's variable
    *month = MONTH;

    // Copy the RTC year register into the caller's variable
    *year = YEAR;
}

/*
Display the RTC date on LCD
Day of month (1 31)
Month (1 12)
Year (four digits) and separated by '/'
*/

// The LCD date-display implementation is disabled
//void DisplayRTCDate(u32 date, u32 month, u32 year)
//{
//    // Move the LCD cursor to the second row
//    CmdLCD(0xC0);
//
//    // Display the tens digit of the date
//    CharLCD((date / 10) + 48);
//
//    // Display the ones digit of the date
//    CharLCD((date % 10) + 48);
//
//    // Display the separator between date and month
//    CharLCD('/');
//
//    // Display the tens digit of the month
//    CharLCD((month / 10) + 48);
//
//    // Display the ones digit of the month
//    CharLCD((month % 10) + 48);
//
//    // Display the separator between month and year
//    CharLCD('/');
//
//    // The year display call is retained as a comment
//    //U32LCD(year);
//}

/*
Set the RTC time
Hour to set (0 23)
Minute to set (0 59)
Second to set (0 59)
*/
//-----------------------------------------------------------
// Function: SetRTCTimeInfo
// Purpose : Write the supplied hour, minute, and second to RTC
//-----------------------------------------------------------
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    // Write the hour value to the RTC hour register
    HOUR = hour;

    // Write the minute value to the RTC minute register
    MIN = minute;

    // Write the second value to the RTC second register
    SEC = second;
}

/*
Set the RTC date
day of month to set (1 31)
month to set (1 12)
year to set (four digits)
*/
//-----------------------------------------------------------
// Function: SetRTCDateInfo
// Purpose : Write the supplied date, month, and year to RTC
//-----------------------------------------------------------
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    // Write the day-of-month value to the RTC register
    DOM = date;

    // Write the month value to the RTC register
    MONTH = month;

    // Write the year value to the RTC register
    YEAR = year;
}

/*
Get the current day of the week
day Pointer to store Day of Week (0=Sunday, ..., 6=Saturday)
*/
//-----------------------------------------------------------
// Function: GetRTCDay
// Purpose : Read the RTC day-of-week value
//-----------------------------------------------------------
void GetRTCDay(s32 *day)
{
    // Copy the RTC day-of-week register into the caller's variable
    *day = DOW;
}

/*
Display the current day of the week on LCD
dow (Day of Week) (0=Sunday, ..., 6=Saturday)
*/

// The LCD day-display implementation is disabled
//void DisplayRTCDay(u32 dow)
//{
//    // Set the LCD cursor position for the day name
//    CmdLCD(0x8A);
//
//    // Display the weekday name from the week array
//    StrLCD(week[dow]);
//}

/*
Set the day of the week in RTC
Day of Week to set (0=Sunday, ..., 6=Saturday)
*/
//-----------------------------------------------------------
// Function: SetRTCDay
// Purpose : Write the supplied day-of-week value to RTC
//-----------------------------------------------------------
void SetRTCDay(u32 day)
{
    // Write the day-of-week value to the RTC register
    DOW = day;
}

//-----------------------------------------------------------
// Function: display_m_s
// Purpose : Read RTC values and display the minute and second
//-----------------------------------------------------------
void display_m_s()
{
    // Read the current hour, minute, and second from the RTC
    GetRTCTimeInfo(&hour, &min, &sec);

    // Optional LCD time display is currently disabled
    //DisplayRTCTime(hour, min, sec);

    // Optional RTC date read is currently disabled
    //GetRTCDateInfo(&date, &month, &year);

    // Optional LCD date display is currently disabled
    //DisplayRTCDate(date, month, year);

    // Read the current day-of-week value
    GetRTCDay(&day);

    // Optional LCD day display is currently disabled
    //DisplayRTCDay(day);

    // Display the minute and second values on the dot-matrix display
    Displaytime(min, sec, 130);
}

//-----------------------------------------------------------
// Function: display_rtc
// Purpose : Format RTC time, date, and weekday, then scroll
//           the resulting text across the dot-matrix display
//-----------------------------------------------------------
void display_rtc()
{
    // Local buffer for the formatted RTC text; it shadows the global timestr
    char timestr[100];

    // Example pointer declaration is currently disabled
    //u8 *p;

    // Read the current hour, minute, and second from the RTC
    GetRTCTimeInfo(&hour, &min, &sec);

    // Optional LCD time display is currently disabled
    //DisplayRTCTime(hour, min, sec);

    // Read the current date, month, and year from the RTC
    GetRTCDateInfo(&date, &month, &year);

    // Optional LCD date display is currently disabled
    //DisplayRTCDate(date, month, year);

    // Read the current day-of-week value
    GetRTCDay(&day);

    // Optional LCD day display is currently disabled
    //DisplayRTCDay(day);

    // Optional direct minute/second display is currently disabled
    //Displaytime(min, sec);

    // Format time, date, and weekday into the local character buffer
    sprintf(timestr,
        "   TIME:%02d:%02d:%02d DATE:%02d/%02d/%02d DAY:%s    ",
        hour, min, sec, date, month, year, days[day]);

    // The following pointer conversion is currently disabled
    //p = (u8 *)timestr;

    // The following length initialization is currently disabled
    //len = 0;

    // The following string-length loop is currently disabled
    //while (*p)
    //{
    //    len++;
    //}

    // Optional UART output is currently disabled
    ////UART0_TxString(timestr);

    // Optional one-second delay is currently disabled
    //delay_s(1);

    // Optional manual scrolling loop is currently disabled
    //for (i = 0; i < len - 3; i++)
    //{
    //    display_str(&timestr[i], 100);
    //}

    // Scroll the formatted RTC text across the display
    scrolling_rtc(timestr);

    // Check whether another part of the program requested exit
    if (r_flag == 1)
    {
        // The original receive-index reset is disabled
        //index_val = 0;

        // Clear the exit request flag
        r_flag = 0;

        // Return to the calling function
        return;
    }
}