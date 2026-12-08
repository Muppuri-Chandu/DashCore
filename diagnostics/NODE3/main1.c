
#include "main.h"

#define TEST_STAGE_PERIOD    4000UL
#define TOTAL_TEST_STAGES    12U

volatile u8 testStage = 0;
volatile u32 currentTime;

u32 lastTestTime;
u32 lastDashboardTime;

void Set_TestStage(u8 stage);

int main(void)
{
    Init_Timer0();

    Init_GLCD();

    Init_Dashboard();

    Set_TestStage(testStage);

    currentTime = Read_Timer0();

    lastTestTime = currentTime;
    lastDashboardTime = currentTime;

    while(1)
    {
        currentTime = Read_Timer0();

        if((currentTime - lastTestTime)
                         >= TEST_STAGE_PERIOD)
        {
            lastTestTime = currentTime;

            testStage++;

            if(testStage >= TOTAL_TEST_STAGES)
            {
                testStage = 0;
            }

            Set_TestStage(testStage);
        }

        if((currentTime - lastDashboardTime)
                         >= DASHBOARD_PERIOD)
        {
            lastDashboardTime = currentTime;

            Dashboard_Update(currentTime);
        }
    }
}

void Set_TestStage(u8 stage)
{
    /* Default normal operating condition */

    startupGrace = 0;
    commFault = 0;

    node1Offline = 0;
    node2Offline = 0;

    node1CounterStuck = 0;
    node2CounterStuck = 0;

    node1HeartbeatReceived = 1;
    node2HeartbeatReceived = 1;

    node1Status = APP_OPERATIONAL;
    node2Status = APP_OPERATIONAL;

    tempSensorFault = 0;
    fuelSensorFault = 0;

    tempAvailable = 1;
    fuelAvailable = 1;

    overheatWarning = 0;
    lowFuelWarning = 0;

    temperature = 365;
    fuelPercentage = 75;

    /* Stage 0: Startup condition */

    if(stage == 0)
    {
        startupGrace = 1;

        node1HeartbeatReceived = 0;
        node2HeartbeatReceived = 0;

        tempAvailable = 0;
        fuelAvailable = 0;
    }

    /* Stage 1: Normal condition */

    else if(stage == 1)
    {
        temperature = 365;
        fuelPercentage = 75;
    }

    /* Stage 2: High temperature */

    else if(stage == 2)
    {
        temperature = 855;
        overheatWarning = 1;
    }

    /* Stage 3: Low fuel */

    else if(stage == 3)
    {
        fuelPercentage = 12;
        lowFuelWarning = 1;
    }

    /* Stage 4: Both warnings */

    else if(stage == 4)
    {
        temperature = 855;
        fuelPercentage = 12;

        overheatWarning = 1;
        lowFuelWarning = 1;
    }

    /* Stage 5: Node1 offline */

    else if(stage == 5)
    {
        node1Offline = 1;
        tempAvailable = 0;
        commFault = 1;
    }

    /* Stage 6: Node2 offline */

    else if(stage == 6)
    {
        node2Offline = 1;
        fuelAvailable = 0;
        commFault = 1;
    }

    /* Stage 7: Temperature sensor fault */

    else if(stage == 7)
    {
        tempSensorFault = 1;
        tempAvailable = 0;
    }

    /* Stage 8: Fuel sensor fault */

    else if(stage == 8)
    {
        fuelSensorFault = 1;
        fuelAvailable = 0;
    }

    /* Stage 9: Maximum readings */

    else if(stage == 9)
    {
        temperature = 1500;
        fuelPercentage = 100;
        overheatWarning = 1;
    }

    /* Stage 10: Minimum readings */

    else if(stage == 10)
    {
        temperature = 0;
        fuelPercentage = 0;
        lowFuelWarning = 1;
    }

    /* Stage 11: Normal recovery */

    else if(stage == 11)
    {
        temperature = 450;
        fuelPercentage = 50;
    }
}

