/* 
 * File:   uart.h
 * Author: chira
 *
 * Created on 13 February, 2025, 4:52 PM
 */

#ifndef UART_H
#define	UART_H

#define FOSC                20000000

void init_uart(unsigned long baud);
unsigned char getchar(void);
void putchar(unsigned char data);
void puts(const char *s);

#endif	/* UART_H */

