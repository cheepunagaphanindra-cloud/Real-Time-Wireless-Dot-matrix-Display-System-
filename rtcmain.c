/*-------------------------------------------------------------------
File: rtcmain.c
Purpose: Standalone RTC demonstration. Initializes the RTC and UART,
         displays minutes and seconds on the dot matrix, and sends
         formatted time, date, and weekday text over UART.
---------------------------------------------------------------------*/

// Include LPC214x peripheral register definitions
#include <lpc214x.h>

// Include formatted output functions such as sprintf()
#include <stdio.h>

// Include RTC function declarations
#include "rtc.h"

// Include LCD function declarations
#include "lcd.h"

// Include UART function declarations
#include "uart.h"

// Include delay function declarations
#include "delay.h"

// Variables used to store the RTC time, date, and weekday
s32 hour, min, sec, date, month, year, day;

// Weekday names used when formatting the RTC output
char *days[] = {"SUNDAY", "MONDAY", "TUEDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY"};

// Buffer used to hold the formatted RTC text
char timestr[60];

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize RTC and UART, then display and
//           transmit RTC information continuously
//-----------------------------------------------------------
int main()
{
    // Initialize the real-time clock
    RTC_Init();

    // Initialize UART0 for serial communication
    UART0_Init();

    // LCD initialization is currently disabled
    //InitLCD();

    // Example direct RTC time setup is retained as a comment
    //SetRTCTimeInfo(12,14,00);

    // Example direct RTC date setup is retained as a comment
    //SetRTCDateInfo(30,10,2025);

    // Example direct RTC weekday setup is retained as a comment
    //SetRTCDay(4);

    // Set the RTC values using the predefined values in setrtc()
    setrtc();

    // Repeat the RTC read, display, and UART output continuously
    while (1)
    {
        // Read the current hour, minute, and second from the RTC
        GetRTCTimeInfo(&hour, &min, &sec);

        // Optional LCD time display is currently disabled
        //DisplayRTCTime(hour, min, sec);

        // Read the current date, month, and year from the RTC
        GetRTCDateInfo(&date, &month, &year);

        // Optional LCD date display is currently disabled
        //DisplayRTCDate(date, month, year);

        // Read the current weekday value from the RTC
        GetRTCDay(&day);

        // Optional LCD weekday display is currently disabled
        //DisplayRTCDay(day);

        // Display the minute and second values on the dot matrix
        Displaytime(min, sec, 140);

        // Format the current time, date, and weekday into the output buffer
        sprintf(timestr,
            "TIME:%02d:%02d:%02d DATE:%02d/%02d/%02d DAY:%s",
            hour, min, sec, date, month, year, days[day]);

        // Send the formatted RTC text over UART0
        UART0_TxString(timestr);

        // Wait one second before the next RTC update
        delay_s(1);

        // Optional scrolling display call is currently disabled
        //scroll_string(timestr);
    }
}