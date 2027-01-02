/*
 * File:   ADC.c
 * Author: chira
 *
 * Created on 6 February, 2025, 7:43 PM
 */


#include <xc.h>


void init_adc()
{
    ADCS2 = 0;
    ADCS1 = 1;
    ADCS0 = 0;
    
    CHS2 = 0;
    CHS1 = 0;
    CHS0 = 0;
   
    ADON = 1;
    ADFM = 1;
    
   PCFG3 = 0;
   PCFG2 = 0;
   PCFG1 = 0;
   PCFG0 = 0;      
    
}
unsigned short read_adc()
{
    //start conversion
    GO = 1;
    //wait for conversion completion
    while(GO);
    //fetching digital value
    return (ADRESL) | (ADRESH << 8) ;
}