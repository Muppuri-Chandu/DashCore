
/* node1_defines.h */

#ifndef NODE1_DEFINES_H
#define NODE1_DEFINES_H

/* CAN Message Identifiers */

#define OVERHEAT_CAN_ID       0x100UL
#define TEMP_CAN_ID           0x200UL
#define HEARTBEAT_CAN_ID      0x700UL

/* CAN Data Length */

#define OVERHEAT_DLC          1
#define TEMP_DLC              3
#define HEARTBEAT_DLC         2

/* Overheat Warning Status */

#define OVERHEAT_CLEAR        0
#define OVERHEAT_ACTIVE       1

/* Temperature Validity Flags */

#define MEASUREMENT_VALID     (1U<<0)
#define SENSOR_FAULT          (1U<<1)

/* Heartbeat Status Bits */

#define APP_OPERATIONAL       (1U<<0)
#define STATUS_SENSOR_FAULT   (1U<<1)
#define STATUS_CAN_ERROR      (1U<<2)

/* Periodic Timing in Milliseconds */

#define TEMP_SAMPLE_PERIOD    1000UL
#define TEMP_TX_PERIOD        1000UL
#define OVERHEAT_TX_PERIOD    1000UL
#define HEARTBEAT_PERIOD      1000UL

#endif
