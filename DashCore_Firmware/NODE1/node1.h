
/* node1.h */

#ifndef NODE1_H
#define NODE1_H

#include "types.h"

/* Function Declarations */

u8 Send_Temperature(s16 temperature, u8 sensorFault);

u8 Send_Overheat(u8 overheatWarning);

u8 Send_Heartbeat(u8 sensorFault, u8 canError);

#endif
