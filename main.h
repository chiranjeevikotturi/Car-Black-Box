/* 
 * File:   main.h
 * Author: chira
 *
 * Created on 6 February, 2025, 7:31 PM
 */

#ifndef MAIN_H
#define	MAIN_H

//variables declarations
int main_flag;
char events[9][3]={"ON","GN","GR","G1","G2","G3","G4","G5"," C"};
char *options[]={ "View  log   ","Clear log   ","Download log","Set Time    "};
unsigned char key;
unsigned char addr = 0x00;
unsigned char download_data[16];
unsigned char view_logs[16];
unsigned char read_dkp_edge();
void init_adc();
unsigned short read_adc();
void init_i2c(unsigned long baud);
void init_ds1307(void);
void init_clcd(void);
void dash_board(void);
void main_menu(void);
void view_log(void);
void clear_log(void);
void download_log(void);
void set_time(void);
void store_ext_eeprom(void);

#define Up_key       0x3E
#define Down_key     0x3D
#define Coll_key     0x3B
#define ENTER_key    0x37
#define EXIT_key     0x2F

typedef enum
{
    DASH_BOARD,
    MAIN_MENU,
    VIEW_LOG,
    DOWNLOAD_LOG,
    CLEAR_LOG,
    SET_TIME        
}select;

#endif	/* MAIN_H */

