#include "main.h"
#include "glcd.h"
#include "delay.h"

#include <stdio.h>

#define FUEL_EMPTY_ADC 100
#define FUEL_FULL_ADC  900

volatile u16 adcVal;
volatile u32 mv;
volatile u8 fuel;

char str[20];

int main(void)
{
    Init_ADC(1);
    Init_GLCD();

    GLCD_Clear();
    GLCD_String(0,0,"FUEL LEVEL TEST");

    while(1)
    {
        adcVal = Read_ADC();

        mv = (adcVal * 3300UL) / 1023UL;

        if(adcVal <= FUEL_EMPTY_ADC)
            fuel = 0;
        else if(adcVal >= FUEL_FULL_ADC)
            fuel = 100;
        else
            fuel = ((adcVal-FUEL_EMPTY_ADC)*100UL) /
                   (FUEL_FULL_ADC-FUEL_EMPTY_ADC);

        sprintf(str,"ADC: %4u",(unsigned int)adcVal);
        GLCD_String(0,2,str);

        sprintf(str,"MV: %4lu",mv);
        GLCD_String(0,4,str);

        sprintf(str,"FUEL: %3u%%",(unsigned int)fuel);
        GLCD_String(0,6,str);

        delay_ms(1000);
    }
}
