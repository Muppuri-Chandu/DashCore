#include "node2.h"
#include "node2_defines.h"
#include "fuel.h"
#include "can.h"

/* Send Node2 Fuel Measurement CAN Message */

u8 Send_Fuel(u8 fuel, u8 sensorFault)
{
    CAN_Frame frame = {0};

    frame.id = FUEL_CAN_ID;
    frame.dlc = FUEL_DLC;

    /* Pack Fuel Measurement and Validity */

    if(sensorFault || fuel > 100)
    {
        frame.data[0] = FUEL_ERROR;
        frame.data[1] = SENSOR_FAULT;
    }
    else
    {
        frame.data[0] = fuel;
        frame.data[1] = MEASUREMENT_VALID;
    }

    return CAN_Tx(frame);
}

/* Send Node2 Low Fuel Warning CAN Message */

u8 Send_LowFuel(u8 lowFuelWarning)
{
    CAN_Frame frame = {0};

    frame.id = LOW_FUEL_CAN_ID;
    frame.dlc = LOW_FUEL_DLC;

    if(lowFuelWarning)
        frame.data[0] = 1;

    else
        frame.data[0] = 0;

    return CAN_Tx(frame);
}

/* Send Node2 Heartbeat CAN Message */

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

