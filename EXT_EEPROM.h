/* 
 * File:   EXT_EEPROM.h
 * Author: chira
 *
 * Created on 13 February, 2025, 9:03 AM
 */

#ifndef EXT_EEPROM_H
#define	EXT_EEPROM_H

#define SLAVE_WRITE             0b10100000 // 0xA0
#define SLAVE_READ              0b10100001 // 0xA1

#define SEC_ADDR                0x00
#define MIN_ADDR                0x01
#define HOUR_ADDR               0x02

unsigned char read_ext_eeprom(unsigned char addr);
void write_ext_eeprom(unsigned char addr, unsigned char data);

#endif	/* EXT_EEPROM_H */

