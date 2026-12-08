
/* timer_defines.h */

#ifndef TIMER_DEFINES_H
#define TIMER_DEFINES_H

#include "clock.h"

/* Timer0 Power Control */

#define PC_TIMER0_BIT       1

/* Timer Control Register */

#define TIMER_ENABLE_BIT    0
#define TIMER_RESET_BIT     1


/* Timer Tick Configuration */

#define TIMER_TICK_FREQ     1000UL

#define TIMER_PRESCALE      ((PCLK/TIMER_TICK_FREQ)-1UL)

/* Clear Timer Interrupt Flags */

#define TIMER_IR_CLEAR      0xFFUL

#endif
