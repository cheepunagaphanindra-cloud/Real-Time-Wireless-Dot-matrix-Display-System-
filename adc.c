/*-------------------------------------------------------------------
File: adc.c
Purpose: Configure the LPC21xx ADC, read analog input values, convert
         readings to voltage, and display temperature from an LM35.
---------------------------------------------------------------------*/

// Header file for LPC21xx peripheral register definitions
#include <LPC21xx.h>

// Project-specific type definitions
#include "types.h"

// Common register and bit-operation macros
#include "defines.h"

// ADC clock, channel, and register-bit definitions
#include "adc_defines.h"

// Delay function declarations
#include "delay.h"

// Dot-matrix display function declarations
#include "dot_matrix.h"

// ADC function value; this macro is not used elsewhere in this file
#define ADC_FUNC 0x01

// Flag defined in another source file and used to leave temperature mode
extern u8 r_flag;

// ADC channel pin-selection masks for P0.27 through P0.30
u32 adcChSel[4] = {
    AIN0_PIN_0_27, // ADC channel 0 on P0.27
    AIN1_PIN_0_28, // ADC channel 1 on P0.28
    AIN2_PIN_0_29, // ADC channel 2 on P0.29
    AIN3_PIN_0_30  // ADC channel 3 on P0.30
};

//-----------------------------------------------------------
// Function: Init_ADC
// Purpose : Configure the selected ADC pin and power up ADC
//-----------------------------------------------------------
void Init_ADC(u32 chNo)
{
    // Clear the pin-function bits for the selected ADC channel
    PINSEL1 &= ~(adcChSel[chNo]);

    // Select the ADC function for the requested pin
    PINSEL1 |= adcChSel[chNo];

    // Power up the ADC and configure its clock divider
    ADCR |= (1 << PDN_BIT) | (CLKDIV << CLKDIV_BITS);
}

//-----------------------------------------------------------
// Function: Read_ADC
// Purpose : Read an ADC channel and calculate its voltage
//-----------------------------------------------------------
void Read_ADC(u32 chNo, f32 *eAR, u32 *adcDVal)
{
    // Clear any previous ADC channel selection
    ADCR &= 0xFFFFFF00;

    // Select the requested channel and start its conversion
    ADCR |= ((1 << ADC_CONV_START_BIT) | (1 << chNo));

    // Wait briefly for the ADC conversion to progress
    delay_us(3);

    // Wait until the ADC indicates that conversion is complete
    while (((ADDR >> DONE_BIT) & 1) == 0);

    // Clear the conversion-start bit after the conversion
    ADCR &= ~(1 << ADC_CONV_START_BIT);

    // Extract the 10-bit conversion result from the ADC data register
    *adcDVal = ((ADDR >> DIGITAL_DATA_BITS) & 1023);

    // Convert the digital result to voltage using a 3.3 V reference
    *eAR = (*adcDVal) * (3.3 / 1023);
}

//-----------------------------------------------------------
// Function: lm35
// Purpose : Read the LM35 sensor and display its temperature
//-----------------------------------------------------------
void lm35(void)
{
    // Variable for the voltage calculated from the ADC reading
    f32 eAR;

    // Variable for the raw 10-bit ADC reading
    u32 adcDVal;

    // Read ADC channel 1, which is expected to be connected to the LM35
    Read_ADC(CH1, &eAR, &adcDVal);

    // Convert voltage to temperature using the LM35 scale of 10 mV per °C
    Displaytemperature(eAR * 100, 500);

    // Check whether another part of the program requested exit from this mode
    if (r_flag == 1)
    {
        // Clear the request flag before returning
        r_flag = 0;

        // Return to the calling function
        return;
    }

    // Optional one-second delay between readings; currently disabled
    // delay_ms(1000);
}