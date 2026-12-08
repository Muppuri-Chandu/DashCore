#include "main.h"

#include <stdio.h>

volatile u16 adcVal;
volatile u32 mv;
volatile s16 t;

char str[20];

int main(void)
{
    Init_ADC(1);
    Init_GLCD();

    GLCD_Clear();
    GLCD_String(0,0,"LM35 TEST");

    while(1)
    {
        adcVal = Read_ADC();

        mv = (adcVal * 3300UL) / 1023UL;
        t = (s16)mv;

        sprintf(str,"ADC: %4u",(u32)adcVal);
        GLCD_String(0,2,str);

        sprintf(str,"MV: %4lu",mv);
        GLCD_String(0,4,str);

        sprintf(str,"TEMP: %3d.%d C",t/10,t%10);
        GLCD_String(0,6,str);

        delay_ms(1000);
    }
}
