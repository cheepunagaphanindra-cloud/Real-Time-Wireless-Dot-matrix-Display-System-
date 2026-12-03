/*-------------------------------------------------------------------
File: rtc.h
Purpose: Declare RTC initialization, time/date access, weekday,
         display, and RTC-mode functions.
---------------------------------------------------------------------*/

// Prevent this header from being included more than once
#ifndef RTC_H
#define RTC_H

// Include project-specific time and integer types
#include "types.h"

//-----------------------------------------------------------
// Function: RTC_Init
// Purpose : Declare the RTC initialization function
//-----------------------------------------------------------
void RTC_Init(void);

//-----------------------------------------------------------
// Function: GetRTCTimeInfo
// Purpose : Declare the function that reads hour, minute,
//           and second through output pointers
//-----------------------------------------------------------
void GetRTCTimeInfo(s32 *, s32 *, s32 *);

//-----------------------------------------------------------
// Function: DisplayRTCTime
// Purpose : Declare the RTC time display function
//-----------------------------------------------------------
void DisplayRTCTime(u32, u32, u32);

//-----------------------------------------------------------
// Function: GetRTCDateInfo
// Purpose : Declare the function that reads date, month,
//           and year through output pointers
//-----------------------------------------------------------
void GetRTCDateInfo(s32 *, s32 *, s32 *);

//-----------------------------------------------------------
// Function: DisplayRTCDate
// Purpose : Declare the RTC date display function
//-----------------------------------------------------------
void DisplayRTCDate(u32, u32, u32);

//-----------------------------------------------------------
// Function: SetRTCTimeInfo
// Purpose : Declare the function that writes hour, minute,
//           and second values to the RTC
//-----------------------------------------------------------
void SetRTCTimeInfo(u32, u32, u32);

//-----------------------------------------------------------
// Function: SetRTCDateInfo
// Purpose : Declare the function that writes date, month,
//           and year values to the RTC
//-----------------------------------------------------------
void SetRTCDateInfo(u32, u32, u32);

//-----------------------------------------------------------
// Function: GetRTCDay
// Purpose : Declare the function that reads the weekday
//           through an output pointer
//-----------------------------------------------------------
void GetRTCDay(s32 *);

//-----------------------------------------------------------
// Function: DisplayRTCDay
// Purpose : Declare the weekday display function
//-----------------------------------------------------------
void DisplayRTCDay(u32);

//-----------------------------------------------------------
// Function: SetRTCDay
// Purpose : Declare the function that writes the weekday to RTC
//-----------------------------------------------------------
void SetRTCDay(u32);

//-----------------------------------------------------------
// Function: Displaytime
// Purpose : Declare the dot-matrix function that displays
//           minute and second values
//-----------------------------------------------------------
void Displaytime(u32, u32, u32);

//-----------------------------------------------------------
// Function: setrtc
// Purpose : Declare the example RTC setup function
//-----------------------------------------------------------
void setrtc(void);

// Optional scroll function declaration; currently disabled
//void scroll_string(char *);

//-----------------------------------------------------------
// Function: display_rtc
// Purpose : Declare the RTC information display mode
//-----------------------------------------------------------
void display_rtc(void);

//-----------------------------------------------------------
// Function: display_m_s
// Purpose : Declare the minute/second display mode
//-----------------------------------------------------------
void display_m_s(void);

// End the multiple-inclusion guard
#endif