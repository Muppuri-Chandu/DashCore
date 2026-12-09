/* lm35_defines.h */

#ifndef LM35_DEFINES_H
#define LM35_DEFINES_H

#include "adc_defines.h"

/* LM35 Configuration */

#define LM35_VREF_MV        3300UL
#define LM35_SAMPLES        ADC_SAMPLES

/* Temperature Limits (Temperature x 10) */

#define LM35_MIN_TEMP       0
#define LM35_MAX_TEMP       1500

/* Overheat Warning Thresholds */

#define LM35_OVERHEAT_ON    800
#define LM35_OVERHEAT_OFF   780

#endif
