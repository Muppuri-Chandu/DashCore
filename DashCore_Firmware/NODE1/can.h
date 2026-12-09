
/* can.h */

#ifndef CAN_H
#define CAN_H

#include "types.h"

/* CAN Function Return Status */

#define CAN_OK              0
#define CAN_ERROR           1
#define CAN_TX_TIMEOUT      2
#define CAN_BUSOFF_ERROR    3

/* Standard CAN Data Frame */

typedef struct CAN_Frame
{
    u32 id;
    u8 dlc;
    u8 data[8];

} CAN_Frame;

/* Function Declarations */

void Init_CAN(void);
u8 CAN_Tx(CAN_Frame frame);
u8 CAN_Error_Status(void);

/* Debugger-visible diagnostic snapshots and cumulative counts. */
extern volatile u32 canGlobalStatus;
extern volatile u32 canBusOffCount;
extern volatile u32 canRecoveryCount;
extern volatile u32 canTxTimeoutCount;
extern volatile u8 canTxErrorCount;
extern volatile u8 canRxErrorCount;
extern volatile u8 canBusOff;
extern volatile u8 canErrorState;
extern volatile u8 canRecoveryState;

/* Poll once per main-loop iteration; never blocks. */
void CAN_Service(void);

#endif
