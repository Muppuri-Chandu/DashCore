#ifndef FUEL_H
#define FUEL_H

#include "types.h"

#define FUEL_ERROR    255

u8 Read_Fuel(void);
u8 Fuel_LowWarning(u8 fuel);

#endif
