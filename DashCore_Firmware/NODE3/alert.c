#include <LPC21xx.h>
#include "types.h"
#include "PinFunSet.h"
#include "alert_defines.h"
#include "alert.h"
#include "node3.h"

void Init_Alert(void)
{
    u32 i;

    /* Select GPIO function for all eight consecutive LED pins. */
    for(i = OVERHEAT_LED; i <= ALIVE_LED; i++)
        PinFunSet(ALERT_PORT, i, ALERT_PIN_FUNC);

    /* Active LOW: preload HIGH before enabling outputs. */
    IO0SET = ALERT_MASK;
    IO0DIR |= ALERT_MASK;
}

void Update_Alert(u32 currentTime)
{
    u32 active = 0;

    /* Build an independent bit mask from supervised warning flags.
       Multiple LEDs may be active simultaneously. */
    if(overheatWarning)
        active |= (1UL << OVERHEAT_LED);

    if(lowFuelWarning)
        active |= (1UL << LOW_FUEL_LED);

    /* Offline flags represent heartbeat loss, not sensor failure. */
    if(node1Offline)
        active |= (1UL << NODE1_OFFLINE_LED);

    if(node2Offline)
        active |= (1UL << NODE2_OFFLINE_LED);

    /* Sensor faults are qualified by node supervision. */
    if(tempSensorFault)
        active |= (1UL << TEMP_SENSOR_LED);

    if(fuelSensorFault)
        active |= (1UL << FUEL_SENSOR_LED);

    if(commFault)
        active |= (1UL << COMM_FAULT_LED);

    /* Non-blocking alive indication: 500 ms ON, 500 ms OFF. */
    if((currentTime / ALIVE_HALF_PERIOD) % 2 == 0)
        active |= (1UL << ALIVE_LED);

    /* Set inactive outputs HIGH and active outputs LOW.
       Do not modify GPIO pins outside the LED mask. */
    IO0SET = ALERT_MASK & ~active;
    IO0CLR = active;
}
