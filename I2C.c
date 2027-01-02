/*
 * File:   I2C.c
 * Author: chira
 *
 * Created on 6 February, 2025, 7:50 PM
 */

#include "I2C.h"
#include <xc.h>

void init_i2c(unsigned long baud)
{
    /* Set I2C Master Mode */
    SSPM3 = 1;
    
    /* Set the Required Baudrate */
    SSPADD  = (unsigned char)(FOSC / (4 * baud)) - 1;
    
    /* Enable SSP  serial port enable*/
    SSPEN = 1;
}

static void i2c_wait_for_idle(void)
{
    /* Wait till no activity on the bus */
    while (R_nW || (SSPCON2 & 0x1F)); // R_nW || (SSPCON2 & 0x1F) == 0
    
    // SEN || RSEN || PEN || RCEN || ACKEN || R_nW --> any one of these bits is is set I2C is busy so we are checking it in while loop as above
}

void i2c_start(void)
{
    i2c_wait_for_idle(); //wait is to avoid override
    SEN = 1; //master will put start condition
}

void i2c_rep_start(void)
{
//    i2c_stop();
//    i2c_start();
    i2c_wait_for_idle();
     RSEN = 1;
    
}

void i2c_stop(void)
{
    i2c_wait_for_idle();
    PEN = 1;
}

unsigned char i2c_read(unsigned char ack)
{
    unsigned char data;
    
    i2c_wait_for_idle();
    RCEN = 1;
    
    i2c_wait_for_idle();
    data = SSPBUF;
    
    
    //transmitting acknowledgment 
    if (ack == 1)
    {
        ACKDT = 1;
    }
    else
    {
        ACKDT = 0;
    }
  
    ACKEN = 1;
    
    return data;
}

int i2c_write(unsigned char data)
{
    i2c_wait_for_idle();
    SSPBUF = data;
    
    return !ACKSTAT; // !1
}
