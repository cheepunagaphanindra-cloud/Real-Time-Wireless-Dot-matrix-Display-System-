/*-------------------------------------------------------------------
File: adc_defines.h
Purpose: Define the ADC clock values, register bit positions,
         channel pin masks, and ADC channel numbers.
---------------------------------------------------------------------*/

// Main oscillator frequency set to 12 MHz
#define FOSC 12000000

// CPU clock frequency, calculated as five times the oscillator frequency
#define CCLK (FOSC * 5)

// Peripheral clock frequency, calculated as one quarter of the CPU clock
#define PCLK (CCLK / 4)

// Intended ADC clock frequency set to 3 MHz
#define ADCCLK 3000000

// ADC clock divider value calculated from PCLK and the intended ADC clock
#define CLKDIV ((PCLK / ADCCLK) - 1)

//-----------------------------------------------------------
// Bit positions in the ADCR register
//-----------------------------------------------------------

// Starting bit position of the ADC clock-divider field
#define CLKDIV_BITS        8

// Bit position that powers up the ADC when set
#define PDN_BIT            21

// Bit position used to start an ADC conversion
#define ADC_CONV_START_BIT 24

//-----------------------------------------------------------
// Bit positions in the ADDR register
//-----------------------------------------------------------

// Starting bit position of the ADC digital result field
#define DIGITAL_DATA_BITS 6

// Bit position of the conversion-done flag
#define DONE_BIT          31

//-----------------------------------------------------------
// Pin-selection masks for ADC channels on Port 0
//-----------------------------------------------------------

// PINSEL1 mask for ADC channel 0 on pin P0.27
#define AIN0_PIN_0_27 0x00400000

// PINSEL1 mask for ADC channel 1 on pin P0.28
#define AIN1_PIN_0_28 0x01000000

// PINSEL1 mask for ADC channel 2 on pin P0.29
#define AIN2_PIN_0_29 0x04000000

// PINSEL1 mask for ADC channel 3 on pin P0.30
#define AIN3_PIN_0_30 0x10000000

//-----------------------------------------------------------
// ADC channel numbers
//-----------------------------------------------------------

// ADC channel 0
#define CH0 0

// ADC channel 1
#define CH1 1

// ADC channel 2
#define CH2 2

// ADC channel 3
#define CH3 3

// Add more channel definitions here when required