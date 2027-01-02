/*
 * File:   main.c
 * Author: chiranjeevi
 *
 * Created on 6 February, 2025, 7:31 PM new commit
 */
#pragma config WDTE = OFF
#include "main.h"
#include <xc.h>
#include "uart.h"

 void init_config()
{
     init_i2c(100000);//100k baud rate
     init_uart(9600);
     init_ds1307();
     init_clcd();
     init_adc();
     TRISB = TRISB | 0x3F;
}
void main(void) 
{
    
    init_config();
    
    while(1)
    {
        //key = read_dkp_edge();
        if(main_flag == DASH_BOARD)
           dash_board();
        else if(main_flag ==  MAIN_MENU)
            main_menu();
        else if(main_flag ==  VIEW_LOG)
            view_log();
        else if(main_flag == CLEAR_LOG)
            clear_log();
        else if(main_flag == DOWNLOAD_LOG)
            download_log();
        else if(main_flag == SET_TIME)
            set_time();
    }
}

