/* Host register mock: not a CAN electrical simulation. */
#include <assert.h>
#include <stdio.h>
#include "can.h"
#include "can_defines.h"
#include "LPC21xx.h"
volatile unsigned long PCONP,C1MOD,C1IER,AFMR,C1BTR,C1GSR,C1SR,C1CMR,C1TFI1,C1TID1,C1TDA1,C1TDB1,C1RFS,C1RID,C1RDA,C1RDB;
static u32 now;
void PinFunSet(u32 p,u32 n,u32 f){(void)p;(void)n;(void)f;}
u32 Read_Timer0(void){return now;}
u8 Timer0_Elapsed(u32 start,u32 interval){return (++now-start)>=interval;}
int main(void){
 CAN_Frame frame={0};
 Init_CAN(); C1GSR=12; C1SR=12; CAN_Service();
 assert(!CAN_Error_Status()); assert(CAN_Tx(frame)==CAN_OK);
 C1GSR=0x7F0340UL; CAN_Service(); assert(canRxErrorCount==127 && canErrorState);
 C1GSR=0x7F000080UL; C1MOD=1; now=100; CAN_Service();
 assert(canBusOffCount==1 && canRecoveryState==CAN_RECOVERY_WAIT);
 assert(CAN_Tx(frame)==CAN_BUSOFF_ERROR);
 now=199; CAN_Service(); assert(C1MOD==1 && canBusOffCount==1);
 now=200; CAN_Service(); assert(C1MOD==0 && canRecoveryState==CAN_RECOVERY_SYNC);
 now=1000; CAN_Service(); assert(CAN_Error_Status() && !canRecoveryCount);
 C1GSR=12; CAN_Service(); assert(canRecoveryCount==1 && !CAN_Error_Status());
 C1SR=0; assert(CAN_Tx(frame)==CAN_TX_TIMEOUT && canTxTimeoutCount==1);
 C1GSR=128; C1MOD=1; CAN_Service(); assert(canBusOffCount==2);
 puts("PASS: normal TX, diagnostics, bus-off, holdoff, sync, recovery, timeout, repeat event");
 return 0;
}
