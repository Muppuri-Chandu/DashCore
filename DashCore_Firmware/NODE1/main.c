
/* main.c */

/* DashCore - CAN Based Digital Instrument Cluster */
/* Node1 - Temperature Monitoring Node */

#include "main.h"

/* Temperature and Warning Status */

volatile s16 temperature = LM35_ERROR;

volatile u8 sensorFault = 1;
volatile u8 overheatWarning = 0;
volatile u8 canError = 0;

/* CAN Transmission Status */

volatile u8 tempTxStatus = CAN_OK;
volatile u8 overheatTxStatus = CAN_OK;
volatile u8 heartbeatTxStatus = CAN_OK;

/* Timer Variables */

volatile u32 currentTime;
volatile u32 previousTime;


/* Main Application */

int main(void)
{
    /* Peripheral Initialization */

    Init_ADC(CH1);

    Init_Timer0();
    Init_CAN();

    /* Initialize Periodic Timestamp */

    previousTime = Read_Timer0();

    while(1)
    {
        /* Service CAN recovery even between periodic transmissions. */
        CAN_Service();
        currentTime = Read_Timer0();

        /* Execute Node1 Tasks Every 1000 ms */

        if((currentTime - previousTime) >=
            TEMP_SAMPLE_PERIOD)
        {
            /* Maintain Periodic Schedule */

            previousTime += TEMP_SAMPLE_PERIOD;

            /* Skip Missed Periods if Overrun Occurs */

            if((currentTime - previousTime) >=
                TEMP_SAMPLE_PERIOD)
            {
                previousTime = currentTime;
            }

            /* Read and Average LM35 Temperature */

            temperature = Read_LM35();

            /* Validate Temperature Measurement */

            if(temperature == LM35_ERROR)
                sensorFault = 1;
            else
                sensorFault = 0;

            /* Update Overheat Warning with Hysteresis */

            overheatWarning =
                LM35_Overheat(temperature);

            /* Transmit Temperature Message */

            tempTxStatus =
                Send_Temperature(temperature,
                                 sensorFault);

            /* Transmit Overheat Warning Message */

            overheatTxStatus =
                Send_Overheat(overheatWarning);

            /* Evaluate CAN Error Status */

            if(tempTxStatus != CAN_OK ||
               overheatTxStatus != CAN_OK ||
               heartbeatTxStatus != CAN_OK ||
               CAN_Error_Status())
            {
                canError = 1;
            }
            else
            {
                canError = 0;
            }

            /* Transmit Node1 Heartbeat Message */

            heartbeatTxStatus =
                Send_Heartbeat(sensorFault,
                               canError);

            /* Record Heartbeat Transmission Failure */

            if(heartbeatTxStatus != CAN_OK)
                canError = 1;
        }
    }
}
