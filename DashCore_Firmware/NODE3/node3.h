#ifndef NODE3_H
#define NODE3_H

#include "types.h"
#include "can.h"

/* Temperature Information */

extern s16 temperature;
extern u8 tempValidity;

/* Fuel Information */

extern u8 fuelPercentage;
extern u8 fuelValidity;

/* Supervised Warning Information: shared by GLCD and LED driver. */

extern u8 overheatWarning;
extern u8 lowFuelWarning;

/* Warning stream supervision flags for debugger and diagnostics. */
extern u8 overheatStale;
extern u8 lowFuelStale;
extern u8 overheatWarningReady;
extern u8 lowFuelWarningReady;

/* Node 1 Heartbeat Information */

extern u8 node1Status;
extern u8 node1Counter;

/* Node 2 Heartbeat Information */

extern u8 node2Status;
extern u8 node2Counter;


/* Supervision Timestamps */

extern u32 startupTime;

extern u32 lastNode1HeartbeatTime;
extern u32 lastNode2HeartbeatTime;

extern u32 lastTempTime;
extern u32 lastFuelTime;

extern u32 lastNode1CounterTime;
extern u32 lastNode2CounterTime;

/* Message Reception Flags */

extern u8 node1HeartbeatReceived;
extern u8 node2HeartbeatReceived;

extern u8 tempReceived;
extern u8 fuelReceived;

/* Node Offline Flags */

extern u8 node1Offline;
extern u8 node2Offline;

/* Measurement Stale Flags */

extern u8 tempStale;
extern u8 fuelStale;

/* Heartbeat Counter Fault Flags */

extern u8 node1CounterStuck;
extern u8 node2CounterStuck;

/* Measurement Availability Flags */

extern u8 tempAvailable;
extern u8 fuelAvailable;

/* Sensor Fault Flags */

extern u8 tempSensorFault;
extern u8 fuelSensorFault;

/* Communication Fault Flag */

extern u8 commFault;

/* Startup Grace Flag */

extern u8 startupGrace;

/* Function Prototype */

u8 Decode_CAN_Message(CAN_Frame frame);

/* Supervision Function Prototypes */

void Init_Supervision(void);

void Update_Supervision(u32 currentTime);

/* Heartbeat Transmission */

u8 Send_Heartbeat(u8 canError);

#endif
