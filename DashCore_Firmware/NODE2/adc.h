/* adc.h */

#ifndef ADC_H
#define ADC_H

#include "types.h"

#define ADC_ERROR 1024UL

void Init_ADC(u32 chNo);
u32 Read_ADC(void);
u32 Read_ADC_Avg(u32 samples);

#endif
