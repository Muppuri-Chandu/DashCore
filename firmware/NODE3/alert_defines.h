#ifndef ALERT_DEFINES_H
#define ALERT_DEFINES_H

#define ALERT_PORT 0
#define ALERT_PIN_FUNC 0
/* P0.16-P0.23 must be free from GLCD and other peripherals. */
#define OVERHEAT_LED           16
#define LOW_FUEL_LED           17
#define NODE1_OFFLINE_LED      18
#define NODE2_OFFLINE_LED      19
#define TEMP_SENSOR_LED        20
#define FUEL_SENSOR_LED        21
#define COMM_FAULT_LED         22
#define ALIVE_LED              23

/* Mask covers only the eight LED GPIO pins. */
#define ALERT_MASK 0x00FF0000UL
#define LED_ON 0
#define LED_OFF 1
/* Half of the one-second alive blink cycle, in milliseconds. */
#define ALIVE_HALF_PERIOD 500UL

#endif
