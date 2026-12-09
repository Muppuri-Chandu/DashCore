/* PinFunSet.c */

#include <LPC21xx.h>
#include "PinFunSet.h"

void PinFunSet(u32 portNo, u32 pinNo, u32 pinFunc)
{
    if(pinFunc > 3)
        return;

    if(portNo == 0)
    {
        if(pinNo <= 15)
        {
            PINSEL0 = ((PINSEL0 & ~(3UL << (pinNo*2))) |
                       (pinFunc << (pinNo*2)));
        }
        else if(pinNo >= 16 && pinNo <= 31)
        {
            PINSEL1 = ((PINSEL1 & ~(3UL << ((pinNo-16)*2))) |
                       (pinFunc << ((pinNo-16)*2)));
        }
    }
		else if(portNo==1)
		{
		 if(pinNo>=16 && pinNo<=31)
		 {
	   PINSEL2=((PINSEL2&~(3<<((pinNo-16)*2)))|
	            (pinFunc<<((pinNo-16)*2)));
	   }
	  
		} 
}


