#include <LPC21xx.h>
#include "types.h"
#include "defines.h"
#include "glcd.h"
#include "glcd_defines.h"
#include "PinFunSet.h"
#include "delay.h"
#include "font.h"

void GLCD_Char(u8 x, u8 page, u8 ch)
{
    u8 i;
    const u8 *font;

    if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
       page >= GLCD_PAGES)
    {
        return;
    }

    font = Font_GetChar(ch);

    for(i = 0; i < GLCD_FONT_WIDTH; i++)
    {
        GLCD_SetCursor(x + i, page);
        GLCD_WriteData(font[i]);
    }

    GLCD_SetCursor(x + GLCD_FONT_WIDTH, page);
    GLCD_WriteData(0x00);
}

void GLCD_String(u8 x, u8 page, const char *str)
{
    while(*str != '\0')
    {
        if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
           page >= GLCD_PAGES)
        {
            break;
        }

        GLCD_Char(x, page, (u8)*str);

        x += GLCD_CHAR_WIDTH;

        str++;
    }
}

/* Controller Selection */

void GLCD_SelectChip(u8 chip)
{
    WRITEBIT(IO1PIN, GLCD_CS1, GLCD_CS_INACTIVE);
    WRITEBIT(IO1PIN, GLCD_CS2, GLCD_CS_INACTIVE);

    if(chip == GLCD_LEFT || chip == GLCD_BOTH)
    {
        WRITEBIT(IO1PIN, GLCD_CS1, GLCD_CS_ACTIVE);
    }

    if(chip == GLCD_RIGHT || chip == GLCD_BOTH)
    {
        WRITEBIT(IO1PIN, GLCD_CS2, GLCD_CS_ACTIVE);
    }
}

/* GLCD Command Writing */

void GLCD_WriteCmd(u8 cmd)
{
    CLRBIT(IO0PIN, GLCD_RS);
    CLRBIT(IO1PIN, GLCD_RW);

    IO0CLR = GLCD_DATA_MASK;

    IO0SET = ((u32)cmd & 0xF7UL) |
             (((u32)cmd & 0x08UL) << 5);

    delay_us(GLCD_SETUP_DELAY);

    SETBIT(IO0PIN, GLCD_EN);

#if GLCD_USE_EN1
    SETBIT(IO1PIN, GLCD_EN1);
#endif

    delay_us(GLCD_ENABLE_DELAY);

    CLRBIT(IO0PIN, GLCD_EN);

#if GLCD_USE_EN1
    CLRBIT(IO1PIN, GLCD_EN1);
#endif

    delay_us(GLCD_HOLD_DELAY);
    delay_us(GLCD_WRITE_DELAY);
}

/* GLCD Data Writing */

void GLCD_WriteData(u8 data)
{
    SETBIT(IO0PIN, GLCD_RS);
    CLRBIT(IO1PIN, GLCD_RW);

    IO0CLR = GLCD_DATA_MASK;

		IO0SET = ((u32)data & 0xF7UL) |
         (((u32)data & 0x08UL) << 5);

    delay_us(GLCD_SETUP_DELAY);

    SETBIT(IO0PIN, GLCD_EN);

#if GLCD_USE_EN1
    SETBIT(IO1PIN, GLCD_EN1);
#endif

    delay_us(GLCD_ENABLE_DELAY);

    CLRBIT(IO0PIN, GLCD_EN);

#if GLCD_USE_EN1
    CLRBIT(IO1PIN, GLCD_EN1);
#endif

    delay_us(GLCD_HOLD_DELAY);
    delay_us(GLCD_WRITE_DELAY);
}

/* GLCD Cursor Position */

void GLCD_SetCursor(u8 x, u8 page)
{
    if(x >= GLCD_WIDTH || page >= GLCD_PAGES)
        return;

    if(x < GLCD_CHIP_WIDTH)
    {
        GLCD_SelectChip(GLCD_LEFT);
    }
    else
    {
        GLCD_SelectChip(GLCD_RIGHT);

        x = x - GLCD_CHIP_WIDTH;
    }

    GLCD_WriteCmd(GLCD_SET_PAGE | page);

    GLCD_WriteCmd(GLCD_SET_COLUMN | x);
}

/* GLCD Clear Display */

void GLCD_Clear(void)
{
    u8 page, column;

    GLCD_SelectChip(GLCD_BOTH);

    for(page = 0; page < GLCD_PAGES; page++)
    {
        GLCD_WriteCmd(GLCD_SET_PAGE | page);

        GLCD_WriteCmd(GLCD_SET_COLUMN);

        for(column = 0;
            column < GLCD_CHIP_WIDTH;
            column++)
        {
            GLCD_WriteData(0x00);
        }
    }

    GLCD_SetCursor(0, 0);
}

/* GLCD Initialization */

void Init_GLCD(void)
{
    u32 i;

    /* Port 0 Pin Function Configuration */

    for(i = 0; i < 8; i++)
    {
        if(i == 3)
            PinFunSet(0, 8, GLCD_GPIO_FUNC);
        else
            PinFunSet(0, i, GLCD_GPIO_FUNC);
    }

    PinFunSet(0, GLCD_RS, GLCD_GPIO_FUNC);

    PinFunSet(0, GLCD_EN, GLCD_GPIO_FUNC);

    /* Disable Port 1 Trace Function */

    CLRBIT(PINSEL2, GLCD_TRACE_BIT);

    /* Initial Output Levels */

    IO0CLR = GLCD_DATA_MASK |
             (1UL << GLCD_RS) |
             (1UL << GLCD_EN);

    IO1CLR = (1UL << GLCD_RW);

    WRITEBIT(IO1PIN, GLCD_CS1, GLCD_CS_INACTIVE);
    WRITEBIT(IO1PIN, GLCD_CS2, GLCD_CS_INACTIVE);

    /* GPIO Direction Configuration */

    IO0DIR |= GLCD_DATA_MASK;

    SETBIT(IO0DIR, GLCD_RS);
    SETBIT(IO0DIR, GLCD_EN);

    SETBIT(IO1DIR, GLCD_RW);
    SETBIT(IO1DIR, GLCD_CS1);
    SETBIT(IO1DIR, GLCD_CS2);

#if GLCD_USE_EN1
    CLRBIT(IO1PIN, GLCD_EN1);
    SETBIT(IO1DIR, GLCD_EN1);
#endif

    delay_ms(GLCD_POWERON_DELAY);

    /* Initialize Both Controllers */

    GLCD_SelectChip(GLCD_BOTH);

    GLCD_WriteCmd(GLCD_DISPLAY_OFF);

    GLCD_WriteCmd(GLCD_START_LINE);

    GLCD_Clear();

    GLCD_SelectChip(GLCD_BOTH);

    GLCD_WriteCmd(GLCD_DISPLAY_ON);

    GLCD_SetCursor(0, 0);
}
