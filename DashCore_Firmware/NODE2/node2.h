#ifndef NODE2_H
#define NODE2_H

#include "types.h"

u8 Send_Fuel(u8 fuel, u8 sensorFault);

u8 Send_LowFuel(u8 lowFuelWarning);

u8 Send_Heartbeat(u8 sensorFault, u8 canError);

#endif
