/* adc_defines.h */

#ifndef ADC_DEFINES_H
#define ADC_DEFINES_H

#include "clock.h"

/* ADC Pin Configuration */

#define ADC_PORT            0
#define ADC_PIN_FUNC        1

#define AIN0_PIN_0_27       27
#define AIN1_PIN_0_28       28
#define AIN2_PIN_0_29       29
#define AIN3_PIN_0_30       30

/* ADC Channel Selection */

#define CH0                 0
#define CH1                 1
#define CH2                 2
#define CH3                 3

/* ADC Clock Configuration */

#define ADCCLK              3000000UL
#define CLKDIV              ((PCLK/ADCCLK)-1)

/* Defines for ADCR SFR */

#define CLKDIV_BITS         8
#define PDN_BIT             21
#define ADC_CONV_START_BIT  24

#define ADC_CHANNEL_MASK    0xFFUL
#define ADC_START_MASK      (7UL << ADC_CONV_START_BIT)

/* Defines for ADDR SFR */

#define DIGITAL_DATA_BITS   6
#define DONE_BIT            31

/* ADC Measurement Configuration */

#define ADC_MAX_VALUE       1023UL
#define ADC_SAMPLES         10UL
#define ADC_TIMEOUT         100000UL

#endif
