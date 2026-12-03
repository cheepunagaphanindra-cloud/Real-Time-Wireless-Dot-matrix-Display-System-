/*-------------------------------------------------------------------
File: adcmain.c
Purpose: Standalone ADC example intended to read an analog input
         and print its voltage through UART0.
---------------------------------------------------------------------*/

// Include project-specific numeric types
#include "types.h"

// Include ADC function declarations
#include "adc.h"

// Include ADC channel definitions
#include "adc_defines.h"

// Include UART0 functions used by this example
#include "uart0.h"

// Include delay function declarations
#include "delay.h"

// Store ADC readings used by this example
f32 aR0, aR1;

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize UART and ADC, then repeatedly read
//           and print an ADC value
//-----------------------------------------------------------
int main(void)
{
    // Initialize UART0 for serial communication
    Init_UART0();

    // Initialize the ADC peripheral
    Init_ADC();

    // Repeat the ADC reading and UART output continuously
    while (1)
    {
        // Read ADC channel 1 and store the returned value
        aR0 = Read_ADC(CH1);

        // Send a voltage label to the UART terminal
        UART0_Tx_str("Voltage: ");

        // Send the reading as a floating-point value with three decimal places
        UART0_Tx_float(aR0, 3);

        // Send a newline to separate this reading from the next
        UART0_Tx_str("\r\n");

        // The following block is disabled; it shows an alternative
        // method for printing an ADC reading as a temperature
        /*
        aR1 = Read_ADC(CH1);
        UART0_Tx_str("Temp: ");
        UART0_Tx_int(aR1 * 100);
        UART0_Tx_str("\r\n");
        */

        // Wait one second before taking the next reading
        delay_ms(1000);
    }
}