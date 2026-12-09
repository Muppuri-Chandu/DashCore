#ifndef NODE3_DEFINES_H
#define NODE3_DEFINES_H

/* CAN Message Identifiers */

#define OVERHEAT_CAN_ID       0x100UL
#define LOW_FUEL_CAN_ID       0x110UL

#define TEMP_CAN_ID           0x200UL
#define FUEL_CAN_ID           0x210UL

#define NODE1_HEARTBEAT_ID    0x700UL
#define NODE2_HEARTBEAT_ID    0x701UL
#define NODE3_HEARTBEAT_ID    0x702UL

/* CAN Data Length Codes */

#define OVERHEAT_DLC          1
#define LOW_FUEL_DLC          1
#define TEMP_DLC              3
#define FUEL_DLC              2
#define HEARTBEAT_DLC         2

/* Measurement Validity Flags */

#define MEASUREMENT_VALID     (1U << 0)
#define SENSOR_FAULT          (1U << 1)
#define VALIDITY_MASK         0x03U

/* Heartbeat Status Flags */

#define APP_OPERATIONAL       (1U << 0)
#define STATUS_SENSOR_FAULT   (1U << 1)
#define STATUS_CAN_ERROR      (1U << 2)
#define STATUS_MASK           0x07U

/* Measurement Limits */

#define TEMP_MIN              0
#define TEMP_MAX              1500

#define FUEL_MAX              100

/* Invalid Measurement Values */

#define TEMP_ERROR            (-32767 - 1)
#define FUEL_ERROR            0xFF

/* Warning States */

#define WARNING_OFF           0
#define WARNING_ON            1

/* Message Decoding Status */

#define DECODE_OK             0
#define DECODE_INVALID        1
#define DECODE_UNKNOWN_ID     2

/* Supervision Timing Configuration */

#define HEARTBEAT_TIMEOUT       3000UL
#define MEASUREMENT_TIMEOUT     3000UL
/* Warning frames are refreshed every second by both sensor nodes. */
#define WARNING_TIMEOUT         3000UL
#define COUNTER_TIMEOUT         3000UL
#define STARTUP_GRACE_PERIOD    3000UL

/* Heartbeat Transmission Timing */

#define HEARTBEAT_PERIOD        1000UL

#endif
