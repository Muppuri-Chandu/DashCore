
/* adc.c */

#include <LPC21xx.h>
#include "adc.h"
#include "adc_defines.h"
#include "PinFunSet.h"

static const u32 adcChSel[4] =
{
    AIN0_PIN_0_27,
    AIN1_PIN_0_28,
    AIN2_PIN_0_29,
    AIN3_PIN_0_30
};


/* ADC Initialization */

void Init_ADC(u32 chNo)
{
    if(chNo > CH3)
        return;

    /* Configure ADC pin */
    PinFunSet(ADC_PORT,
              adcChSel[chNo],
              ADC_PIN_FUNC);

    /* Select channel, configure clock
       and power up ADC */
    ADCR = (1UL << chNo) |
           (CLKDIV << CLKDIV_BITS) |
           (1UL << PDN_BIT);
}


/* Read single ADC sample */

u32 Read_ADC(void)
{
    u32 adcResult;
    u32 timeout = ADC_TIMEOUT;

    /* Check whether ADC is initialized */
    if(!(ADCR & ADC_CHANNEL_MASK) ||
       !(ADCR & (1UL << PDN_BIT)))
        return ADC_ERROR;

    /* Clear previous START field */
    ADCR &= ~ADC_START_MASK;

    /* Clear previous conversion result */
    adcResult = ADDR;

    /* Start ADC conversion */
    ADCR |= (1UL << ADC_CONV_START_BIT);

    /* Wait for conversion completion */
    while(timeout)
    {
        adcResult = ADDR;

        if(adcResult & (1UL << DONE_BIT))
            break;

        timeout--;
    }

    /* Clear START field */
    ADCR &= ~ADC_START_MASK;

    if(timeout == 0)
        return ADC_ERROR;

    /* Return digital value */
    return ((adcResult >> DIGITAL_DATA_BITS)
             & ADC_MAX_VALUE);
}


/* Read and average multiple samples */

u32 Read_ADC_Avg(u32 samples)
{
    u32 i, adcVal;
    u32 sum = 0;

    if(samples == 0 || samples > 65535UL)
        return ADC_ERROR;

    for(i = 0; i < samples; i++)
    {
        adcVal = Read_ADC();

        if(adcVal == ADC_ERROR)
            return ADC_ERROR;

        sum += adcVal;
    }

    return (sum / samples);
}
