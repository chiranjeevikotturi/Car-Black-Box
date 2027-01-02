/*
 * File:   ds1307.c
 * Author: chira
 *
 * Created on 6 February, 2025, 7:52 PM
 */

#include "I2C.h"
#include "ds1307.h"
#include <xc.h>

void init_ds1307(void)
{
    unsigned char dummy;
    dummy = read_ds1307(SEC_ADDR);
    dummy = dummy & 0x7F;//clear MSB bit 
    write_ds1307(SEC_ADDR, dummy);// ch = 0 --> to enable the RTC

}

unsigned char read_ds1307(unsigned char addr)
{
    unsigned char data;
    
    i2c_start();
    i2c_write(SLAVE_WRITE);
    i2c_write(addr);
    i2c_rep_start();
    i2c_write(SLAVE_READ);
    data = i2c_read(0);
    i2c_stop();
    return data;

}

void write_ds1307(unsigned char addr, unsigned char data) // SEc_ADDR, data
{
    i2c_start();
    i2c_write(SLAVE_WRITE);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
}
 