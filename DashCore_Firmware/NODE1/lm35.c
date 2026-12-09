
/* lm35.c */

#include "lm35.h"
#include "lm35_defines.h"
#include "adc.h"

static u8 overheat = 0;


/* Read LM35 Temperature */

s16 Read_LM35(void)
{
    u32 i, adcVal, sum = 0;
    s16 temp;

    /* Read multiple ADC samples */

    for(i = 0; i < LM35_SAMPLES; i++)
    {
        adcVal = Read_ADC();

        /* Detect ADC error and saturation */

        if(adcVal == 0 || adcVal >= ADC_MAX_VALUE)
            return LM35_ERROR;

        sum += adcVal;
    }

    /* Average and convert to Temperature x 10 */

    temp = (s16)((sum * LM35_VREF_MV +
                 (LM35_SAMPLES * ADC_MAX_VALUE)/2) /
                 (LM35_SAMPLES * ADC_MAX_VALUE));

    /* Validate temperature */

    if(temp < LM35_MIN_TEMP || temp > LM35_MAX_TEMP)
        return LM35_ERROR;

    return temp;
}


/* Overheat Warning with Hysteresis */

u8 LM35_Overheat(s16 temp)
{
    if(temp == LM35_ERROR)
        return overheat;

    if(temp > LM35_OVERHEAT_ON)
        overheat = 1;

    else if(temp < LM35_OVERHEAT_OFF)
        overheat = 0;

    return overheat;
}
