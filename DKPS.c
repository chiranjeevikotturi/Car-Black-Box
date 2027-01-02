/*
 * File:   DKPS.c
 * Author: chira
 *
 * Created on 6 February, 2025, 7:41 PM
 */

#include "main.h"
#include <xc.h>

unsigned char read_dkp_edge()
{
    static unsigned char once = 1;
    if(((PORTB & 0x3F)!= 0x3F) && once)
    {
        once = 0;
        return (PORTB & 0x3F);
    }
    else if((PORTB & 0x3F)==0X3F)
    {
        once = 1;
    }
    return 0x3F;
}
