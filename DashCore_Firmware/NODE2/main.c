#include "main.h"

/* Fuel Measurement Variables */

volatile u8 fuelPercentage;
volatile u8 sensorFault;
volatile u8 lowFuelWarning;

u8 previousLowFuelWarning;

/* CAN Transmission Status Variables */

volatile u8 fuelTxStatus;
volatile u8 lowFuelTxStatus;
volatile u8 heartbeatTxStatus;
volatile u8 canError;

/* Application Timing Variables */

volatile u32 currentTime;

u32 lastFuelTime;
u32 lastLowFuelTime;
u32 lastHeartbeatTime;


/* Main Application */

int main(void)
{
    /* Initialize Peripherals */

    Init_ADC(CH1);
    Init_Timer0();
    Init_CAN();

    /* Initialize Application Variables */

    fuelPercentage = FUEL_ERROR;
    sensorFault = 1;

    lowFuelWarning = 0;
    previousLowFuelWarning = 0;

    fuelTxStatus = CAN_OK;
    lowFuelTxStatus = CAN_OK;
    heartbeatTxStatus = CAN_OK;

    canError = 0;

    /* Initialize Timing References */

    currentTime = Read_Timer0();

    lastFuelTime = currentTime;
    lastLowFuelTime = currentTime;
    lastHeartbeatTime = currentTime;

    while(1)
    {
        /* Service CAN recovery even between periodic transmissions. */
        CAN_Service();
        /* Read Current System Time */

        currentTime = Read_Timer0();


        /* Fuel Sampling and Transmission */

        if((currentTime - lastFuelTime)
                            >= FUEL_SAMPLE_PERIOD)
        {
            lastFuelTime = currentTime;

            /* Read Fuel Percentage */

            fuelPercentage = Read_Fuel();

            /* Validate Fuel Measurement */

            if(fuelPercentage == FUEL_ERROR ||
               fuelPercentage > 100)
            {
                sensorFault = 1;
            }
            else
            {
                sensorFault = 0;

                /* Update Low Fuel Warning */

                lowFuelWarning =
                    Fuel_LowWarning(fuelPercentage);
            }

            /* Transmit Fuel Measurement */

            fuelTxStatus =
                Send_Fuel(fuelPercentage,
                          sensorFault);

            if(fuelTxStatus != CAN_OK)
                canError = 1;
        }


        /* Low Fuel Warning Transmission */

        if((lowFuelWarning != previousLowFuelWarning)
           ||
           ((currentTime - lastLowFuelTime)
                            >= LOW_FUEL_TX_PERIOD))
        {
            lastLowFuelTime = currentTime;

            lowFuelTxStatus =
                Send_LowFuel(lowFuelWarning);

            previousLowFuelWarning =
                lowFuelWarning;

            if(lowFuelTxStatus != CAN_OK)
                canError = 1;
        }


        /* Monitor CAN Controller Error Status */

        if(CAN_Error_Status())
            canError = 1;


        /* Heartbeat Transmission */

        if((currentTime - lastHeartbeatTime)
                            >= HEARTBEAT_PERIOD)
        {
            lastHeartbeatTime = currentTime;

            heartbeatTxStatus =
                Send_Heartbeat(sensorFault,
                               canError);

            /* Record Heartbeat Transmission Status */

            if(heartbeatTxStatus != CAN_OK)
                canError = 1;
            else
                canError = CAN_Error_Status();
        }
    }
}
