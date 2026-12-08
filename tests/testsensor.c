#include <assert.h>
#include <stdio.h>
#include "types.h"
#include "can.h"
static u32 adc;static CAN_Frame tx;
u32 Read_ADC(void){return adc;}u8 CAN_Tx(CAN_Frame f){tx=f;return 0;}u8 CAN_Error_Status(void){return 0;}
#ifdef TEMP
#include "lm35.h"
#include "node1.h"
int main(void){adc=100;assert(Read_LM35()==323);adc=0;assert(Read_LM35()==LM35_ERROR);adc=1024;assert(Read_LM35()==LM35_ERROR);adc=500;assert(Read_LM35()==LM35_ERROR);assert(!LM35_Overheat(800));assert(LM35_Overheat(801));assert(LM35_Overheat(780));assert(!LM35_Overheat(779));Send_Temperature(855,0);assert(tx.id==0x200&&tx.data[0]==0x57&&tx.data[1]==3&&tx.data[2]==1);puts("temperature conversion, faults, hysteresis, payload PASS");}
#else
#include "fuel.h"
#include "node2.h"
int main(void){adc=100;assert(Read_Fuel()==0);adc=0;assert(Read_Fuel()==FUEL_ERROR);adc=500;assert(Read_Fuel()==50);adc=1024;assert(Read_Fuel()==FUEL_ERROR);adc=900;assert(Read_Fuel()==100);adc=921;assert(Read_Fuel()==FUEL_ERROR);assert(!Fuel_LowWarning(15));assert(Fuel_LowWarning(14));assert(Fuel_LowWarning(18));assert(!Fuel_LowWarning(19));Send_Fuel(12,0);assert(tx.id==0x210&&tx.data[0]==12&&tx.data[1]==1);puts("fuel endpoints, faults, hysteresis, payload PASS");}
#endif
