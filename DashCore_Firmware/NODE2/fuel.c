#include "fuel.h"
#include "fuel_defines.h"
#include "adc.h"

u8 Read_Fuel(void)
{
    u32 i, adcVal, sum = 0;

    signed long int currentADC;
    signed long int fuel;

    static signed long int filteredADC = 0;
    static u8 filterInitialized = 0;

    /* Validate Calibration */

    if(FUEL_EMPTY_ADC == FUEL_FULL_ADC)
        return FUEL_ERROR;

    /* Read and Validate ADC Samples */

    for(i = 0; i < FUEL_SAMPLES; i++)
    {
        adcVal = Read_ADC();

        if(adcVal < FUEL_ADC_MIN ||
           adcVal > FUEL_ADC_MAX)
        {
            filterInitialized = 0;
            return FUEL_ERROR;
        }

        sum += adcVal;
    }

    /* Calculate Average with Fractional Precision */

    currentADC = (signed long int)
                 ((sum * FUEL_FILTER_SCALE) /
                  FUEL_SAMPLES);

    /* Initialize Digital Filter */

    if(filterInitialized == 0)
    {
        filteredADC = currentADC;
        filterInitialized = 1;
    }

    /* Apply Digital Low Pass Filter */

    else
    {
        filteredADC +=
            (currentADC - filteredADC) /
            FUEL_FILTER_DIV;
    }

    /* Convert ADC Value into Fuel Percentage */

    fuel = ((filteredADC -
             FUEL_EMPTY_ADC * FUEL_FILTER_SCALE) *
             FUEL_MAX_PERCENT) /
           ((FUEL_FULL_ADC - FUEL_EMPTY_ADC) *
             FUEL_FILTER_SCALE);

    /* Limit Fuel Percentage */

    if(fuel < FUEL_MIN_PERCENT)
        fuel = FUEL_MIN_PERCENT;

    else if(fuel > FUEL_MAX_PERCENT)
        fuel = FUEL_MAX_PERCENT;

    return (u8)fuel;
}

u8 Fuel_LowWarning(u8 fuel)
{
    static u8 lowFuelWarning = 0;

    /* Retain Previous Warning During Sensor Fault */

    if(fuel > FUEL_MAX_PERCENT)
        return lowFuelWarning;

    /* Apply Low Fuel Hysteresis */

    if(fuel < LOW_FUEL_ON)
        lowFuelWarning = 1;

    else if(fuel > LOW_FUEL_OFF)
        lowFuelWarning = 0;

    return lowFuelWarning;
}
