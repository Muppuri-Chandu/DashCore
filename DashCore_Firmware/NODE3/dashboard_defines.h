#ifndef DASHBOARD_DEFINES_H
#define DASHBOARD_DEFINES_H

#include "node3_defines.h"
#include "glcd_defines.h"

/* Dashboard Dimensions */

#define DASHBOARD_WIDTH       128
#define DASHBOARD_HEIGHT      64

/* Title Position */

#define TITLE_X               40
#define TITLE_Y               0

/* CAN Status Position */

#define CAN_STATUS_X          0
#define CAN_STATUS_Y          8

/* Temperature Region */

#define TEMP_ICON_X           2
#define TEMP_ICON_Y           18

#define TEMP_TEXT_X           14
#define TEMP_TEXT_Y           17

#define TEMP_BAR_Y            27

/* Fuel Region */

#define FUEL_ICON_X           2
#define FUEL_ICON_Y           38

#define FUEL_TEXT_X           14
#define FUEL_TEXT_Y           37

#define FUEL_BAR_Y            47

/* Bar Graph Dimensions */

#define BAR_X                 14
#define BAR_WIDTH             110
#define BAR_HEIGHT            8

#define BAR_INNER_WIDTH       (BAR_WIDTH - 2)
#define BAR_INNER_HEIGHT      (BAR_HEIGHT - 2)

/* Measurement Limits */

#define TEMP_DISPLAY_MIN      TEMP_MIN
#define TEMP_DISPLAY_MAX      TEMP_MAX

#define TEMP_BAR_MAX          TEMP_MAX
#define FUEL_BAR_MAX          FUEL_MAX

/* Warning Threshold Markers */

#define TEMP_THRESHOLD        800UL
#define FUEL_THRESHOLD        15UL

#define TEMP_MARKER_X         \
    (BAR_X + 1 + ((TEMP_THRESHOLD * \
     BAR_INNER_WIDTH) / TEMP_BAR_MAX))

#define FUEL_MARKER_X         \
    (BAR_X + 1 + ((FUEL_THRESHOLD * \
     BAR_INNER_WIDTH) / FUEL_BAR_MAX))

/* Warning Region */

#define WARNING_X             0
#define WARNING_Y             56
#define WARNING_HEIGHT        8

/* Numerical Conversion */

#define DECIMAL_BASE          10
#define TEMP_DECIMAL_SCALE    10
#define ASCII_ZERO            '0'

#define DEGREE_SYMBOL         GLCD_DEGREE_CHAR

/* Character Dimensions */

#define DASHBOARD_CHAR_WIDTH  GLCD_CHAR_WIDTH

/* Dashboard Timing */

#define DASHBOARD_PERIOD      200UL
#define WARNING_ALT_PERIOD    1000UL

/* Dashboard Cache */

#define CACHE_INVALID         0xFFU

/* Individual Node Status */

#define NODE_WAIT             0
#define NODE_ONLINE           1
#define NODE_OFFLINE          2
#define NODE_FAULT            3

/* CAN Display Status */

#define DASH_CAN_WAIT         0
#define DASH_CAN_OK           1
#define DASH_CAN_FAULT        2

/* Dashboard Warning States */

#define DASH_WARN_NORMAL      0
#define DASH_WARN_HIGH_TEMP   1
#define DASH_WARN_LOW_FUEL    2
#define DASH_WARN_COMM        3
#define DASH_WARN_OFFLINE     4
#define DASH_WARN_SENSOR      5
#define DASH_WARN_STARTUP     6

#endif
