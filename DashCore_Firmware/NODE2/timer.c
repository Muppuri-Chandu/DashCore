
/* timer.c */

#include <LPC21xx.h>
#include "timer.h"
#include "timer_defines.h"


/* Timer0 Initialization */

void Init_Timer0(void)
{
    /* Enable Timer0 Peripheral */

    PCONP |= (1UL<<PC_TIMER0_BIT);

    /* Reset Timer Counter and Prescale Counter */

    T0TCR = (1UL<<TIMER_RESET_BIT);


    /* Configure 1 ms Timer Tick */

    T0PR = TIMER_PRESCALE;

    /* Disable Match Control */

    T0MCR = 0;

    /* Disable Capture Control */

    T0CCR = 0;

    /* Disable External Match Actions */

    T0EMR = 0;

    /* Clear Pending Interrupt Flags */

    T0IR = TIMER_IR_CLEAR;

    /* Release Reset and Start Timer */

    T0TCR = (1UL<<TIMER_ENABLE_BIT);
}


/* Read Current Timer Count in Milliseconds */

u32 Read_Timer0(void)
{
    return T0TC;
}


/* Check Whether Required Interval Has Elapsed */

u8 Timer0_Elapsed(u32 startTime, u32 interval)
{
    if((Read_Timer0()-startTime) >= interval)
        return 1;

    return 0;
}
