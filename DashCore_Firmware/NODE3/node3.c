#include "node3.h"
#include "node3_defines.h"
#include "timer.h"

/* Temperature Information */

s16 temperature = TEMP_ERROR;
u8 tempValidity = 0;

/* Fuel Information */

u8 fuelPercentage = FUEL_ERROR;
u8 fuelValidity = 0;

/* Warning Information */

u8 overheatWarning = WARNING_OFF;
u8 lowFuelWarning = WARNING_OFF;

/* Raw CAN warnings are private; public warnings are supervised. */
static u8 rawOverheatWarning;
static u8 rawLowFuelWarning;
static u32 lastOverheatTime;
static u32 lastLowFuelTime;
static u8 overheatReceived;
static u8 lowFuelReceived;

/* Missing or expired warning streams (independent of measurements). */
u8 overheatStale;
u8 lowFuelStale;
u8 overheatWarningReady;
u8 lowFuelWarningReady;

/* Node 1 Heartbeat Information */

u8 node1Status = 0;
u8 node1Counter = 0;

/* Node 2 Heartbeat Information */

u8 node2Status = 0;
u8 node2Counter = 0;

/* Supervision Timestamps */

u32 startupTime;

u32 lastNode1HeartbeatTime;
u32 lastNode2HeartbeatTime;

u32 lastTempTime;
u32 lastFuelTime;

u32 lastNode1CounterTime;
u32 lastNode2CounterTime;

/* Message Reception Flags */

u8 node1HeartbeatReceived;
u8 node2HeartbeatReceived;

u8 tempReceived;
u8 fuelReceived;

/* Node Offline Flags */

u8 node1Offline;
u8 node2Offline;

/* Measurement Stale Flags */

u8 tempStale;
u8 fuelStale;

/* Heartbeat Counter Fault Flags */

u8 node1CounterStuck;
u8 node2CounterStuck;

/* Measurement Availability Flags */

u8 tempAvailable;
u8 fuelAvailable;

/* Sensor Fault Flags */

u8 tempSensorFault;
u8 fuelSensorFault;

/* Communication Fault Flag */

u8 commFault;

/* Startup Grace Flag */

u8 startupGrace;

void Init_Supervision(void)
{
    startupTime = Read_Timer0();

    lastNode1HeartbeatTime = startupTime;
    lastNode2HeartbeatTime = startupTime;

    lastTempTime = startupTime;
    lastFuelTime = startupTime;

    lastNode1CounterTime = startupTime;
    lastNode2CounterTime = startupTime;

    node1HeartbeatReceived = 0;
    node2HeartbeatReceived = 0;

    tempReceived = 0;
    fuelReceived = 0;

    node1Offline = 0;
    node2Offline = 0;

    tempStale = 0;
    fuelStale = 0;

    node1CounterStuck = 0;
    node2CounterStuck = 0;

    tempAvailable = 0;
    fuelAvailable = 0;

    tempSensorFault = 0;
    fuelSensorFault = 0;

    commFault = 0;

    startupGrace = 1;
    overheatWarningReady = 0;
    lowFuelWarningReady = 0;
    overheatStale = 0;
    lowFuelStale = 0;
    overheatReceived = 0;
    lowFuelReceived = 0;
    overheatWarning = WARNING_OFF;
    lowFuelWarning = WARNING_OFF;
}


u8 Decode_CAN_Message(CAN_Frame frame)
{
    s16 temp;
    u8 flags;
    u32 currentTime;

    currentTime = Read_Timer0();

    /* Temperature Measurement */

    if(frame.id == TEMP_CAN_ID)
    {
        if(frame.dlc != TEMP_DLC)
            return DECODE_INVALID;

        flags = frame.data[2];

        if(flags & ~VALIDITY_MASK)
            return DECODE_INVALID;

        temp = (s16)(((u16)frame.data[1] << 8) |
                           frame.data[0]);

        if(flags == MEASUREMENT_VALID)
        {
            if(temp < TEMP_MIN ||
               temp > TEMP_MAX)
            {
                return DECODE_INVALID;
            }

            temperature = temp;
        }
        else if(flags == SENSOR_FAULT)
        {
            temperature = TEMP_ERROR;
        }
        else
        {
            return DECODE_INVALID;
        }

        tempValidity = flags;

        lastTempTime = currentTime;
        tempReceived = 1;
    }

    /* Fuel Measurement */

    else if(frame.id == FUEL_CAN_ID)
    {
        if(frame.dlc != FUEL_DLC)
            return DECODE_INVALID;

        flags = frame.data[1];

        if(flags & ~VALIDITY_MASK)
            return DECODE_INVALID;

        if(flags == MEASUREMENT_VALID)
        {
            if(frame.data[0] > FUEL_MAX)
                return DECODE_INVALID;

            fuelPercentage = frame.data[0];
        }
        else if(flags == SENSOR_FAULT)
        {
            fuelPercentage = FUEL_ERROR;
        }
        else
        {
            return DECODE_INVALID;
        }

        fuelValidity = flags;

        lastFuelTime = currentTime;
        fuelReceived = 1;
    }

    /* Overheat Warning */

    else if(frame.id == OVERHEAT_CAN_ID)
    {
        if(frame.dlc != OVERHEAT_DLC)
            return DECODE_INVALID;

        if(frame.data[0] > WARNING_ON)
            return DECODE_INVALID;

        rawOverheatWarning = frame.data[0];
        lastOverheatTime = currentTime;
        overheatReceived = 1;
    }

    /* Low Fuel Warning */

    else if(frame.id == LOW_FUEL_CAN_ID)
    {
        if(frame.dlc != LOW_FUEL_DLC)
            return DECODE_INVALID;

        if(frame.data[0] > WARNING_ON)
            return DECODE_INVALID;

        rawLowFuelWarning = frame.data[0];
        lastLowFuelTime = currentTime;
        lowFuelReceived = 1;
    }

    /* Node 1 Heartbeat */

    else if(frame.id == NODE1_HEARTBEAT_ID)
    {
        if(frame.dlc != HEARTBEAT_DLC)
            return DECODE_INVALID;

        if(frame.data[0] & ~STATUS_MASK)
            return DECODE_INVALID;

        if(!node1HeartbeatReceived ||
           node1Offline ||
           node1Counter != frame.data[1])
        {
            lastNode1CounterTime = currentTime;
        }

        node1Status = frame.data[0];
        node1Counter = frame.data[1];

        lastNode1HeartbeatTime = currentTime;

        node1HeartbeatReceived = 1;
    }

    /* Node 2 Heartbeat */

    else if(frame.id == NODE2_HEARTBEAT_ID)
    {
        if(frame.dlc != HEARTBEAT_DLC)
            return DECODE_INVALID;

        if(frame.data[0] & ~STATUS_MASK)
            return DECODE_INVALID;

        if(!node2HeartbeatReceived ||
           node2Offline ||
           node2Counter != frame.data[1])
        {
            lastNode2CounterTime = currentTime;
        }

        node2Status = frame.data[0];
        node2Counter = frame.data[1];

        lastNode2HeartbeatTime = currentTime;

        node2HeartbeatReceived = 1;
    }

    /* Unknown CAN Identifier */

    else
    {
        return DECODE_UNKNOWN_ID;
    }

    return DECODE_OK;
}

void Update_Supervision(u32 currentTime)
{
    /* Remember availability before recalculating this iteration. */
    u8 previousTempAvailable = tempAvailable;
    u8 previousFuelAvailable = fuelAvailable;

    /* Startup Grace Period */

    if(startupGrace)
    {
        if((currentTime - startupTime) >
           STARTUP_GRACE_PERIOD)
        {
            startupGrace = 0;
        }
    }

    /* Node 1 Heartbeat Supervision */

    node1Offline = 0;

    if(!startupGrace)
    {
        if(!node1HeartbeatReceived ||
           ((currentTime -
             lastNode1HeartbeatTime) >
             HEARTBEAT_TIMEOUT))
        {
            node1Offline = 1;
        }
    }

    /* Node 2 Heartbeat Supervision */

    node2Offline = 0;

    if(!startupGrace)
    {
        if(!node2HeartbeatReceived ||
           ((currentTime -
             lastNode2HeartbeatTime) >
             HEARTBEAT_TIMEOUT))
        {
            node2Offline = 1;
        }
    }

    /* Temperature Measurement Supervision */

    tempStale = 0;

    if(!startupGrace)
    {
        if(!tempReceived ||
           ((currentTime - lastTempTime) >
             MEASUREMENT_TIMEOUT))
        {
            tempStale = 1;
        }
    }

    /* Fuel Measurement Supervision */

    fuelStale = 0;

    if(!startupGrace)
    {
        if(!fuelReceived ||
           ((currentTime - lastFuelTime) >
             MEASUREMENT_TIMEOUT))
        {
            fuelStale = 1;
        }
    }

    /* Node 1 Counter Supervision */

    node1CounterStuck = 0;

    if(node1HeartbeatReceived &&
       !node1Offline)
    {
        if((currentTime -
            lastNode1CounterTime) >
            COUNTER_TIMEOUT)
        {
            node1CounterStuck = 1;
        }
    }

    /* Node 2 Counter Supervision */

    node2CounterStuck = 0;

    if(node2HeartbeatReceived &&
       !node2Offline)
    {
        if((currentTime -
            lastNode2CounterTime) >
            COUNTER_TIMEOUT)
        {
            node2CounterStuck = 1;
        }
    }

    /* Invalidate Measurements From Offline Nodes */

    if(node1Offline)
        tempReceived = 0;

    if(node2Offline)
        fuelReceived = 0;

    /* Report sensor faults only from a communicating, operational node.
       An offline node cannot provide trustworthy sensor diagnostics. */

    tempSensorFault = 0;
    fuelSensorFault = 0;

    if(node1HeartbeatReceived && !node1Offline &&
       !node1CounterStuck && !tempStale &&
       (node1Status & APP_OPERATIONAL) &&
       !(node1Status & STATUS_CAN_ERROR) &&
       ((tempReceived && tempValidity == SENSOR_FAULT) ||
        (node1Status & STATUS_SENSOR_FAULT)))
        tempSensorFault = 1;

    if(node2HeartbeatReceived && !node2Offline &&
       !node2CounterStuck && !fuelStale &&
       (node2Status & APP_OPERATIONAL) &&
       !(node2Status & STATUS_CAN_ERROR) &&
       ((fuelReceived && fuelValidity == SENSOR_FAULT) ||
        (node2Status & STATUS_SENSOR_FAULT)))
        fuelSensorFault = 1;

    /* Temperature Availability */

    tempAvailable = 0;

    if(tempReceived &&
       node1HeartbeatReceived &&
       !node1Offline &&
       !tempStale &&
       !node1CounterStuck &&
       !tempSensorFault &&
       (tempValidity == MEASUREMENT_VALID) &&
       (node1Status & APP_OPERATIONAL) &&
       !(node1Status & STATUS_CAN_ERROR))
    {
        tempAvailable = 1;
    }

    /* Fuel Availability */

    fuelAvailable = 0;

    if(fuelReceived &&
       node2HeartbeatReceived &&
       !node2Offline &&
       !fuelStale &&
       !node2CounterStuck &&
       !fuelSensorFault &&
       (fuelValidity == MEASUREMENT_VALID) &&
       (node2Status & APP_OPERATIONAL) &&
       !(node2Status & STATUS_CAN_ERROR))
    {
        fuelAvailable = 1;
    }

    /* Invalidate cached warnings on loss of a previously usable source,
       or an explicit source fault. During startup, allow warning frames
       to arrive before the first heartbeat or measurement. */
    if(node1Offline || tempStale || node1CounterStuck || tempSensorFault ||
       (previousTempAvailable && !tempAvailable) ||
       (node1HeartbeatReceived && (!(node1Status & APP_OPERATIONAL) ||
                                  (node1Status & STATUS_CAN_ERROR))))
        overheatReceived = 0;

    if(node2Offline || fuelStale || node2CounterStuck || fuelSensorFault ||
       (previousFuelAvailable && !fuelAvailable) ||
       (node2HeartbeatReceived && (!(node2Status & APP_OPERATIONAL) ||
                                  (node2Status & STATUS_CAN_ERROR))))
        lowFuelReceived = 0;

    /* Expired frames must never become active again after timer wrap. */
    if(overheatReceived && (currentTime - lastOverheatTime) > WARNING_TIMEOUT)
        overheatReceived = 0;
    if(lowFuelReceived && (currentTime - lastLowFuelTime) > WARNING_TIMEOUT)
        lowFuelReceived = 0;

    /* A usable measurement requires a fresh warning stream too.
       A sensor fault alone is not classified as a communication fault.
       Missing warning data does not hide a valid numerical measurement. */
    overheatWarningReady = tempAvailable && overheatReceived;
    lowFuelWarningReady = fuelAvailable && lowFuelReceived;
    overheatStale = (!startupGrace && tempAvailable && !overheatReceived);
    lowFuelStale = (!startupGrace && fuelAvailable && !lowFuelReceived);

    /* Shared, supervised flags consumed by both the GLCD and LEDs. */
    overheatWarning = WARNING_OFF;
    lowFuelWarning = WARNING_OFF;

    if(tempAvailable && overheatReceived)
        overheatWarning = rawOverheatWarning;
    if(fuelAvailable && lowFuelReceived)
        lowFuelWarning = rawLowFuelWarning;

    /* Overall Communication Fault */

    commFault = 0;

    if(node1Offline ||
       node2Offline ||
       tempStale ||
       fuelStale ||
       node1CounterStuck ||
       node2CounterStuck ||
       overheatStale ||
       lowFuelStale ||
       CAN_Error_Status())
    {
        commFault = 1;
    }

    /* Remote Node Status Supervision */

    if(node1HeartbeatReceived &&
       !node1Offline)
    {
        if(!(node1Status & APP_OPERATIONAL) ||
           (node1Status & STATUS_CAN_ERROR))
        {
            commFault = 1;
        }
    }

    if(node2HeartbeatReceived &&
       !node2Offline)
    {
        if(!(node2Status & APP_OPERATIONAL) ||
           (node2Status & STATUS_CAN_ERROR))
        {
            commFault = 1;
        }
    }
}

/* Node 3 Heartbeat Transmission */

u8 Send_Heartbeat(u8 canError)
{
    CAN_Frame frame = {0};

    static u8 rollingCounter = 0;

    /* Configure Heartbeat Frame */

    frame.id = NODE3_HEARTBEAT_ID;

    frame.dlc = HEARTBEAT_DLC;

    /* Application Operational Status */

    frame.data[0] = APP_OPERATIONAL;

    /* CAN Error Status */

    if(canError)
    {
        frame.data[0] |= STATUS_CAN_ERROR;
    }

    /* Rolling Counter */

    frame.data[1] = rollingCounter;

    rollingCounter++;

    /* Transmit Heartbeat */

    return CAN_Tx(frame);
}
