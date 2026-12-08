#include <assert.h>
#include <stdio.h>
#include "node3.h"
#include "node3_defines.h"
static u32 now;
u32 Read_Timer0(void){return now;}
u8 CAN_Error_Status(void){return 0;}
u8 CAN_Tx(CAN_Frame f){(void)f;return 0;}
static void send(u32 id,u8 dlc,u8 a,u8 b,u8 c){CAN_Frame f={0};f.id=id;f.dlc=dlc;f.data[0]=a;f.data[1]=b;f.data[2]=c;assert(Decode_CAN_Message(f)==DECODE_OK);}
static void measurements(u8 counter){send(0x200,3,87,3,1);send(0x210,2,12,1,0);send(0x700,2,1,counter,0);send(0x701,2,1,counter,0);}
int main(void){now=0;Init_Supervision();now=100;send(0x100,1,1,0,0);Update_Supervision(now);assert(!overheatWarning&&!commFault);measurements(1);send(0x110,1,1,0,0);Update_Supervision(now);assert(overheatWarning&&lowFuelWarning);puts("startup frame ordering PASS");now=3100;measurements(2);send(0x110,1,1,0,0);Update_Supervision(now);assert(overheatWarning&&!commFault);now=3101;Update_Supervision(now);assert(overheatStale&&!overheatWarning&&lowFuelWarning&&tempAvailable&&commFault);puts("warning timeout boundary and independence PASS");send(0x100,1,1,0,0);Update_Supervision(now);assert(overheatWarning&&!commFault);puts("fresh warning recovery PASS");now=3200;send(0x200,3,0,0,2);Update_Supervision(now);assert(tempSensorFault&&!overheatWarning&&!overheatStale&&!commFault&&lowFuelWarning);measurements(3);Update_Supervision(now);assert(!tempSensorFault&&!overheatWarning&&overheatStale&&commFault);send(0x100,1,0,0,0);Update_Supervision(now);assert(!overheatWarning&&!overheatStale&&!commFault);puts("sensor fault and recovery PASS");now=0;Init_Supervision();now=3001;measurements(1);Update_Supervision(now);assert(overheatStale&&lowFuelStale&&commFault&&tempAvailable&&fuelAvailable);puts("both warning streams missing PASS");return 0;}
