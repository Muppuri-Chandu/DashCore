#ifndef GLCD_DEFINES_H
#define GLCD_DEFINES_H

/* GLCD Data Bus */

#define GLCD_DATA_SHIFT      0
#define GLCD_DATA_MASK       (0x1F7UL)

/* Port 0 Control Pins */

#define GLCD_RS              11
#define GLCD_EN              15

/* Port 1 Control Pins */

#define GLCD_RW              21
#define GLCD_EN1             18
#define GLCD_CS1             16
#define GLCD_CS2             17

/* Additional Enable Configuration */

#define GLCD_USE_EN1         0

/* GLCD Dimensions */

#define GLCD_WIDTH           128
#define GLCD_HEIGHT          64
#define GLCD_PAGES           8
#define GLCD_CHIP_WIDTH      64

#define GLCD_BUFFER_SIZE     (GLCD_WIDTH * GLCD_PAGES)

/* GLCD Commands */

#define GLCD_DISPLAY_OFF     0x3E
#define GLCD_DISPLAY_ON      0x3F
#define GLCD_SET_COLUMN      0x40
#define GLCD_SET_PAGE        0xB8
#define GLCD_START_LINE      0xC0

/* Controller Selection */

#define GLCD_LEFT            0
#define GLCD_RIGHT           1
#define GLCD_BOTH            2

/* Chip Select Polarity */

#define GLCD_CS_ACTIVE       1
#define GLCD_CS_INACTIVE     (!GLCD_CS_ACTIVE)

/* GPIO Configuration */

#define GLCD_GPIO_FUNC       0
#define GLCD_TRACE_BIT       3

/* GLCD Timing */

#define GLCD_SETUP_DELAY     1
#define GLCD_ENABLE_DELAY    1
#define GLCD_HOLD_DELAY      1
#define GLCD_WRITE_DELAY     10
#define GLCD_POWERON_DELAY   50


/* GLCD Font Configuration */

#define GLCD_FONT_WIDTH      5
#define GLCD_FONT_HEIGHT     7
#define GLCD_CHAR_WIDTH      6
#define GLCD_DEGREE_CHAR     0xB0

#endif
