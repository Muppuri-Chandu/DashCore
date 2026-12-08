#ifndef FUEL_DEFINES_H
#define FUEL_DEFINES_H

#include "adc_defines.h"

/* Fuel Sensor Calibration */

#define FUEL_EMPTY_ADC       100L
#define FUEL_FULL_ADC        900L

/* ADC Sampling */

#define FUEL_SAMPLES         ADC_SAMPLES

/* Sensor Fault Detection */

#define FUEL_ADC_MIN         80UL
#define FUEL_ADC_MAX         920UL

/* Fuel Percentage Limits */

#define FUEL_MIN_PERCENT     0
#define FUEL_MAX_PERCENT     100

/* Digital Low Pass Filter */

#define FUEL_FILTER_SCALE    256L
#define FUEL_FILTER_DIV      4L

/* Low Fuel Warning Thresholds */

#define LOW_FUEL_ON          15
#define LOW_FUEL_OFF         18

#endif
