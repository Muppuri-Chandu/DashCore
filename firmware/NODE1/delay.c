/* delay.c */

#include "clock.h"
#include "delay.h"

#define LOOP_CYCLES  10UL

#define US_COUNT (CCLK/(1000000UL * LOOP_CYCLES))
#define MS_COUNT (CCLK/(1000UL * LOOP_CYCLES))
#define S_COUNT  (CCLK/LOOP_CYCLES)

void delay_us(u32 tdly)
{
    volatile u32 count;

    count = tdly * US_COUNT;

    while(count--);
}

void delay_ms(u32 tdly)
{
    volatile u32 count;

    count = tdly * MS_COUNT;

    while(count--);
}

void delay_s(u32 tdly)
{
    volatile u32 count;

    while(tdly--)
    {
        count = S_COUNT;

        while(count--);
    }
}
