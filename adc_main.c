/*-------------------------------------------------------------------
File: adc_main.c
Purpose: Standalone ADC and temperature demonstration. Reads ADC
         channel 1, displays the calculated temperature, and sends
         the temperature value through UART0.
---------------------------------------------------------------------*/

// Include project-specific numeric types
#include "types.h"

// Include ADC function declarations
#include "adc.h"

// Include ADC channel definitions
#include "adc_defines.h"

// Include UART function declarations
#include "uart.h"

// Include delay function declarations
#include "delay.h"

// Include dot-matrix display function declarations
#include "dot_matrix.h"

// Store the voltage calculated from the ADC reading
f32 eAR;

// Store the raw digital value returned by the ADC
u32 adcDVal;

// Declare the function that initializes the SIPO shift-register interface
void Init_SIPO(void);

//-----------------------------------------------------------
// Function: main
// Purpose : Initialize peripherals and repeatedly display
//           and transmit the temperature reading
//-----------------------------------------------------------
int main(void)
{
    // Initialize UART0 for serial communication
    UART0_Init();

    // Configure ADC channel 1
    Init_ADC(CH1);

    // Initialize the serial-in, parallel-out shift-register interface
    Init_SIPO();

    // SPI initialization is optional in this example and is currently disabled
    // Init_SPI0();

    // Initialize the dot-matrix display
    Init_dotmatrix();

    // Repeat ADC reading and temperature output continuously
    while (1)
    {
        // Older example code for reading and printing an ADC voltage;
        // this code is currently disabled
        /*
        aR0 = Read_ADC(CH1);
        UART0_TxString("Voltage: ");
        UART0_Int(aR0);
        UART0_TxString("\r\n");
        */

        // Read ADC channel 1 and store its voltage and raw digital value
        Read_ADC(CH1, &eAR, &adcDVal);

        // Convert the LM35 voltage to temperature and show it on the display
        Displaytemperature(eAR * 100, 500);

        // Send a temperature label to the UART terminal
        UART0_TxString("Temp: ");

        // Send the calculated temperature value to the UART terminal
        UART0_Int(eAR * 100);

        // Send a newline so the next reading appears on a new line
        UART0_TxString("\r\n");

        // Wait one second before reading and displaying the next value
        delay_ms(1000);
    }
}