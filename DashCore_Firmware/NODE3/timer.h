
/* timer.h */

#ifndef TIMER_H
#define TIMER_H

#include "types.h"

/* Function Declarations */

void Init_Timer0(void);

u32 Read_Timer0(void);

u8 Timer0_Elapsed(u32 startTime, u32 interval);

#endif
