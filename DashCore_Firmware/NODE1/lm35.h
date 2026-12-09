/* lm35.h */

#ifndef LM35_H
#define LM35_H

#include "types.h"

#define LM35_ERROR          (-32767-1)

/* Function Declarations */

s16 Read_LM35(void);
u8 LM35_Overheat(s16 temp);

#endif
