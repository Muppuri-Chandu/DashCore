#ifndef ALERT_H
#define ALERT_H
#include "types.h"
/* Initialize active-LOW LED outputs. */
void Init_Alert(void);
/* Update LEDs using supervised flags and the millisecond timer. */
void Update_Alert(u32 currentTime);
#endif
