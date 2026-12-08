#ifndef GLCD_H
#define GLCD_H

#include "types.h"

void Init_GLCD(void);

void GLCD_SelectChip(u8 chip);

void GLCD_WriteCmd(u8 cmd);

void GLCD_WriteData(u8 data);

void GLCD_SetCursor(u8 x, u8 page);

void GLCD_Clear(void);

void GLCD_Char(u8 x, u8 page, u8 ch);

void GLCD_String(u8 x, u8 page, const char *str);

#endif
