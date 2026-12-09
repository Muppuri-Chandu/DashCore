#include "glcd_graphics.h"
#include "glcd_graphics_defines.h"
#include "glcd.h"
#include "font.h"
#include "glcd_defines.h"

/* Software Framebuffer */

static u8 GLCD_Buffer[GLCD_TOTAL_PAGES][GLCD_WIDTH];

/* Dirty Region Tracking */

static u8 Dirty_Start[GLCD_TOTAL_PAGES];
static u8 Dirty_End[GLCD_TOTAL_PAGES];

static void GLCD_MarkDirty(u8 page, u8 col)
{
    if(col < Dirty_Start[page])
        Dirty_Start[page] = col;

    if(col > Dirty_End[page])
        Dirty_End[page] = col;
}

void GLCD_Invalidate(void)
{
    u8 page;

    for(page = 0; page < GLCD_TOTAL_PAGES; page++)
    {
        Dirty_Start[page] = GLCD_FIRST_COLUMN;
        Dirty_End[page] = GLCD_LAST_COLUMN;
    }
}

void GLCD_BufferClear(void)
{
    u8 page, col;

    for(page = 0; page < GLCD_TOTAL_PAGES; page++)
    {
        for(col = 0; col < GLCD_WIDTH; col++)
        {
            if(GLCD_Buffer[page][col] != GLCD_PIXEL_OFF)
            {
                GLCD_Buffer[page][col] = GLCD_PIXEL_OFF;

                GLCD_MarkDirty(page, col);
            }
        }
    }
}

void GLCD_Update(void)
{
    u8 page, col;
    u8 start, end;

    for(page = 0; page < GLCD_TOTAL_PAGES; page++)
    {
        if(Dirty_Start[page] == GLCD_DIRTY_NONE)
            continue;

        start = Dirty_Start[page];
        end = Dirty_End[page];

        GLCD_SetCursor(start, page);

        for(col = start; col <= end; col++)
        {
            if(col == GLCD_CHIP_WIDTH &&
               col != start)
            {
                GLCD_SetCursor(col, page);
            }

            GLCD_WriteData(GLCD_Buffer[page][col]);
        }

        Dirty_Start[page] = GLCD_DIRTY_NONE;
        Dirty_End[page] = GLCD_FIRST_COLUMN;
    }
}

void GLCD_SetPixel(u8 x, u8 y)
{
    u8 page, bit;
    u8 mask;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    page = y / GLCD_PAGE_HEIGHT;
    bit = y % GLCD_PAGE_HEIGHT;

    mask = GLCD_PIXEL_MASK << bit;

    if(!(GLCD_Buffer[page][x] & mask))
    {
        GLCD_Buffer[page][x] |= mask;

        GLCD_MarkDirty(page, x);
    }
}

void GLCD_ClearPixel(u8 x, u8 y)
{
    u8 page, bit;
    u8 mask;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    page = y / GLCD_PAGE_HEIGHT;
    bit = y % GLCD_PAGE_HEIGHT;

    mask = GLCD_PIXEL_MASK << bit;

    if(GLCD_Buffer[page][x] & mask)
    {
        GLCD_Buffer[page][x] &= ~mask;

        GLCD_MarkDirty(page, x);
    }
}

void GLCD_DrawHLine(u8 x, u8 y, u8 length)
{
    u8 i;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    if(length > (GLCD_WIDTH - x))
        length = GLCD_WIDTH - x;

    for(i = 0; i < length; i++)
    {
        GLCD_SetPixel(x + i, y);
    }
}

void GLCD_DrawVLine(u8 x, u8 y, u8 length)
{
    u8 i;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    if(length > (GLCD_HEIGHT - y))
        length = GLCD_HEIGHT - y;

    for(i = 0; i < length; i++)
    {
        GLCD_SetPixel(x, y + i);
    }
}

void GLCD_DrawRect(u8 x, u8 y,
                   u8 width, u8 height)
{
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    if(width == 0 || height == 0)
        return;

    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    GLCD_DrawHLine(x, y, width);

    GLCD_DrawHLine(x, y + height - 1, width);

    GLCD_DrawVLine(x, y, height);

    GLCD_DrawVLine(x + width - 1, y, height);
}

void GLCD_FillRect(u8 x, u8 y,
                   u8 width, u8 height)
{
    u8 i;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    if(width == 0 || height == 0)
        return;

    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    for(i = 0; i < height; i++)
    {
        GLCD_DrawHLine(x, y + i, width);
    }
}

void GLCD_DrawBitmap(u8 x, u8 y,
                     u8 width, u8 height,
                     const u8 *bitmap)
{
    u8 row, col;
    u8 drawWidth, drawHeight;
    u8 bytesPerRow;
    u8 mask;
    u16 index;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    if(width == 0 || height == 0 || bitmap == 0)
        return;

    bytesPerRow = (width + GLCD_BITMAP_BITS - 1)
                   / GLCD_BITMAP_BITS;

    drawWidth = width;
    drawHeight = height;

    if(drawWidth > (GLCD_WIDTH - x))
        drawWidth = GLCD_WIDTH - x;

    if(drawHeight > (GLCD_HEIGHT - y))
        drawHeight = GLCD_HEIGHT - y;

    for(row = 0; row < drawHeight; row++)
    {
        for(col = 0; col < drawWidth; col++)
        {
            index = (u16)row * bytesPerRow
                    + col / GLCD_BITMAP_BITS;

            mask = GLCD_BITMAP_MASK
                   >> (col % GLCD_BITMAP_BITS);

            if(bitmap[index] & mask)
                GLCD_SetPixel(x + col, y + row);
            else
                GLCD_ClearPixel(x + col, y + row);
        }
    }
}

void GLCD_ClearRegion(u8 x, u8 y,
                      u8 width, u8 height)
{
    u8 row, col;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    if(width == 0 || height == 0)
        return;

    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    for(row = 0; row < height; row++)
    {
        for(col = 0; col < width; col++)
        {
            GLCD_ClearPixel(x + col, y + row);
        }
    }
}

void GLCD_InvertRegion(u8 x, u8 y,
                       u8 width, u8 height)
{
    u8 row, col;
    u8 page, bit;

    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    if(width == 0 || height == 0)
        return;

    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    for(row = 0; row < height; row++)
    {
        page = (y + row) / GLCD_PAGE_HEIGHT;
        bit = (y + row) % GLCD_PAGE_HEIGHT;

        for(col = 0; col < width; col++)
        {
            GLCD_Buffer[page][x + col] ^=
                        (GLCD_PIXEL_MASK << bit);

            GLCD_MarkDirty(page, x + col);
        }
    }
}

void GLCD_BufferChar(u8 x, u8 y, u8 ch)
{
    u8 col, row;
    u8 pattern;
    const u8 *font;

    if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
       y > (GLCD_HEIGHT - GLCD_PAGE_HEIGHT))
    {
        return;
    }

    font = Font_GetChar(ch);

    for(col = 0; col < GLCD_CHAR_WIDTH; col++)
    {
        if(col < GLCD_FONT_WIDTH)
            pattern = font[col];
        else
            pattern = GLCD_PIXEL_OFF;

        for(row = 0; row < GLCD_PAGE_HEIGHT; row++)
        {
            if(pattern & (GLCD_PIXEL_MASK << row))
                GLCD_SetPixel(x + col, y + row);
            else
                GLCD_ClearPixel(x + col, y + row);
        }
    }
}

void GLCD_BufferString(u8 x, u8 y,
                       const char *str)
{
    if(str == 0)
        return;

    while(*str != '\0')
    {
        if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
           y > (GLCD_HEIGHT - GLCD_PAGE_HEIGHT))
        {
            break;
        }

        GLCD_BufferChar(x, y, (u8)*str);

        x += GLCD_CHAR_WIDTH;

        str++;
    }
}
