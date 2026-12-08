#include <assert.h>
#include <stdio.h>
#include "node3.h"
#include "node3_defines.h"
#include "alert.h"
#include "alert_defines.h"
static u32 now; static u8 err; static CAN_Frame tx;
volatile unsigned long IO0SET,IO0CLR,IO0DIR;
void PinFunSet(u32 a,u32 b,u32 c){(void)a;(void)b;(void)c;}
u32 Read_Timer0(void){return now;}
u8 CAN_Error_Status(void){return err;}
u8 CAN_Tx(CAN_Frame f){tx=f;return 0;}
static void send(u32 id,u8 dlc,u8 a,u8 b,u8 c){CAN_Frame f={0};f.id=id;f.dlc=dlc;f.data[0]=a;f.data[1]=b;f.data[2]=c;assert(Decode_CAN_Message(f)==0);}
static void node(int n,int state,int counter){if(n==1){send(0x200,3,87,3,state==2?2:1);send(0x100,1,state==1,0,0);send(0x700,2,state==2?3:1,counter,0);}else{send(0x210,2,state==1?12:50,state==2?2:1,0);send(0x110,1,state==1,0,0);send(0x701,2,state==2?3:1,counter,0);}}
int main(void){int a,b;unsigned long expected;for(a=0;a<4;a++)for(b=0;b<4;b++){now=0;Init_Supervision();now=4000;if(a!=3)node(1,a,1);if(b!=3)node(2,b,1);Update_Supervision(now);Update_Alert(now);expected=1UL<<23;if(a==1)expected|=1UL<<16;if(b==1)expected|=1UL<<17;if(a==2)expected|=1UL<<20;if(b==2)expected|=1UL<<21;if(a==3)expected|=(1UL<<18)|(1UL<<22);if(b==3)expected|=(1UL<<19)|(1UL<<22);assert(IO0CLR==expected);assert(IO0SET==(ALERT_MASK&~expected));}puts("16 warning combinations PASS");now=0;Init_Supervision();now=4000;node(1,1,1);node(2,1,1);Update_Supervision(now);assert(overheatWarning&&lowFuelWarning);now=7001;node(2,1,2);Update_Supervision(now);assert(node1Offline&&!overheatWarning&&lowFuelWarning);now=7100;send(0x700,2,1,2,0);send(0x200,3,64,1,1);Update_Supervision(now);assert(!node1Offline&&!overheatWarning&&tempAvailable);puts("offline recovery PASS");now=0;Init_Supervision();now=4000;node(1,1,1);node(2,0,1);Update_Supervision(now);now=7001;send(0x700,2,1,2,0);node(2,0,2);Update_Supervision(now);assert(tempStale&&!overheatWarning&&commFault);puts("stale measurement PASS");now=0;Init_Supervision();now=4000;node(1,1,1);node(2,0,1);Update_Supervision(now);now=7001;node(1,1,1);node(2,0,2);Update_Supervision(now);assert(node1CounterStuck&&!overheatWarning&&commFault);puts("stuck counter PASS");now=0;Init_Supervision();Update_Supervision(now);assert(!commFault&&!node1Offline);puts("startup PASS");Send_Heartbeat(1);assert(tx.id==0x702&&tx.data[0]==5);puts("heartbeat PASS");return 0;}
