#ifndef DEFINES_H
#define DEFINES_H

/* Bit Manipulation Macros */

#define SETBIT(WORD,BP) \
        ((WORD) |= (1UL << (BP)))

#define CLRBIT(WORD,BP) \
        ((WORD) &= ~(1UL << (BP)))

#define CPLBIT(WORD,BP) \
        ((WORD) ^= (1UL << (BP)))

#define READBIT(WORD,BP) \
        (((WORD) >> (BP)) & 1UL)

#define WRITEBIT(WORD,BP,BIT) \
        ((WORD) = (((WORD) & ~(1UL << (BP))) | \
        (((BIT) & 1UL) << (BP))))

/* Multiple Bit Manipulation Macros */

#define WRITENIBBLE(WORD,SBP,NIBBLE) \
        ((WORD) = (((WORD) & ~(0xFUL << (SBP))) | \
        (((NIBBLE) & 0xFUL) << (SBP))))

#define WRITEBYTE(WORD,SBP,BYTE) \
        ((WORD) = (((WORD) & ~(0xFFUL << (SBP))) | \
        (((BYTE) & 0xFFUL) << (SBP))))

#define WRITEHWORD(WORD,SBP,HWORD) \
        ((WORD) = (((WORD) & ~(0xFFFFUL << (SBP))) | \
        (((HWORD) & 0xFFFFUL) << (SBP))))

#endif
