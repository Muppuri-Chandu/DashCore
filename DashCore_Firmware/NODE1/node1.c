
/* node1.c */

#include "node1.h"
#include "node1_defines.h"
#include "can.h"
#include "lm35.h"


/* Send Temperature CAN Message */

u8 Send_Temperature(s16 temperature, u8 sensorFault)
{
    CAN_Frame frame = {0};
    u16 tempData;

    frame.id = TEMP_CAN_ID;
    frame.dlc = TEMP_DLC;

    /* Convert Signed Temperature to Raw 16-bit Data */

    tempData = (u16)temperature;

    /* Pack Temperature in Little-Endian Format */

    frame.data[0] = (u8)(tempData & 0xFFU);
    frame.data[1] = (u8)(tempData >> 8);

    /* Set Temperature Validity Flags */

    if(sensorFault || temperature == LM35_ERROR)
        frame.data[2] = SENSOR_FAULT;
    else
        frame.data[2] = MEASUREMENT_VALID;

    return CAN_Tx(frame);
}


/* Send Overheat Warning CAN Message */

u8 Send_Overheat(u8 overheatWarning)
{
    CAN_Frame frame = {0};

    frame.id = OVERHEAT_CAN_ID;
    frame.dlc = OVERHEAT_DLC;

    if(overheatWarning)
        frame.data[0] = OVERHEAT_ACTIVE;
    else
        frame.data[0] = OVERHEAT_CLEAR;

    return CAN_Tx(frame);
}


/* Send Node1 Heartbeat CAN Message */

u8 Send_Heartbeat(u8 sensorFault, u8 canError)
{
    CAN_Frame frame = {0};

    static u8 rollingCounter = 0;

    frame.id = HEARTBEAT_CAN_ID;
    frame.dlc = HEARTBEAT_DLC;

    /* Application Operational Status */

    frame.data[0] = APP_OPERATIONAL;

    /* Update Sensor Fault Status */

    if(sensorFault)
        frame.data[0] |= STATUS_SENSOR_FAULT;

    /* Update CAN Error Status */

    if(canError || CAN_Error_Status())
        frame.data[0] |= STATUS_CAN_ERROR;

    /* Pack Heartbeat Rolling Counter */
    frame.data[1] = rollingCounter;
		
    rollingCounter++;
    return CAN_Tx(frame);
}
