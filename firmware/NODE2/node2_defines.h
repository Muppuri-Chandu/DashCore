#ifndef NODE2_DEFINES_H
#define NODE2_DEFINES_H

/* Node2 CAN Message Identifiers */

#define LOW_FUEL_CAN_ID       0x110UL
#define FUEL_CAN_ID           0x210UL
#define HEARTBEAT_CAN_ID      0x701UL

/* CAN Data Length Codes */

#define LOW_FUEL_DLC          1
#define FUEL_DLC              2
#define HEARTBEAT_DLC         2

/* Measurement Validity Flags */

#define MEASUREMENT_VALID     (1<<0)
#define SENSOR_FAULT          (1<<1)

/* Heartbeat Status Flags */

#define APP_OPERATIONAL       (1<<0)
#define STATUS_SENSOR_FAULT   (1<<1)
#define STATUS_CAN_ERROR      (1<<2)

/* Node2 Timing Requirements (ms) */

#define FUEL_SAMPLE_PERIOD    500UL
#define FUEL_TX_PERIOD        500UL
#define LOW_FUEL_TX_PERIOD    1000UL
#define HEARTBEAT_PERIOD      1000UL

#endif
