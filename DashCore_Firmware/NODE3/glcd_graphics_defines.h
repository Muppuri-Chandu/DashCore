#ifndef GLCD_GRAPHICS_DEFINES_H
#define GLCD_GRAPHICS_DEFINES_H

#include "glcd_defines.h"

/* Graphics Configuration */

#define GLCD_PAGE_HEIGHT    8

#define GLCD_TOTAL_PAGES    GLCD_PAGES

/* Pixel Configuration */

#define GLCD_PIXEL_OFF      0x00
#define GLCD_PIXEL_ON       0xFF
#define GLCD_PIXEL_MASK     0x01U

/* Bitmap Configuration */

#define GLCD_BITMAP_BITS    8U
#define GLCD_BITMAP_MASK    0x80U

/* Dirty Region Configuration */

#define GLCD_DIRTY_NONE     GLCD_WIDTH
#define GLCD_FIRST_COLUMN   0
#define GLCD_LAST_COLUMN    (GLCD_WIDTH - 1)

#endif
