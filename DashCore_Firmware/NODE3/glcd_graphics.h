#ifndef GLCD_GRAPHICS_H
#define GLCD_GRAPHICS_H

#include "types.h"

void GLCD_BufferClear(void);
void GLCD_Invalidate(void);
void GLCD_Update(void);

void GLCD_SetPixel(u8 x, u8 y);
void GLCD_ClearPixel(u8 x, u8 y);

void GLCD_DrawHLine(u8 x, u8 y, u8 length);
void GLCD_DrawVLine(u8 x, u8 y, u8 length);

void GLCD_DrawRect(u8 x, u8 y,
                   u8 width, u8 height);

void GLCD_FillRect(u8 x, u8 y,
                   u8 width, u8 height);

void GLCD_DrawBitmap(u8 x, u8 y,
                     u8 width, u8 height,
                     const u8 *bitmap);

void GLCD_ClearRegion(u8 x, u8 y,
                      u8 width, u8 height);

void GLCD_InvertRegion(u8 x, u8 y,
                       u8 width, u8 height);

void GLCD_BufferChar(u8 x, u8 y, u8 ch);

void GLCD_BufferString(u8 x, u8 y,
                       const char *str);

#endif
