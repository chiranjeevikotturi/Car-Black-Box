#include "ds1307.h"
#include "clcd.h"
#include "main.h"
#include <xc.h>
#include <string.h>
#include "I2C.h"
#include "EXT_EEPROM.h"
#include "uart.h"

unsigned int event_index;
unsigned int menu_index;
unsigned short speed;
unsigned char clock_reg[3];
char time[9];
char temp[9];
int press = 0;
int count =0;
int clear_flag = 0;
int change_field=1;
static int once=1;
int value;
unsigned char hour_bcd, min_bcd, sec_bcd;
unsigned static int wait =0;
void dash_board()
{
    clcd_print("TIME      EV  SP",LINE1(0));
    
    //get time for RTC
    //Display the time,LINE2(0);
        get_time(clock_reg); // HH MM SS
        
        display_time(clock_reg); // HH:MM:SS --> 13:14:15   
    
    clcd_print(events[event_index],LINE2(10));    
    key = read_dkp_edge();
    if(key == Up_key)
    {
        if(event_index<7)
        {
            event_index++;
            press=1;
        }
        else if(event_index >=7)
        {
            event_index = 1;
            press=1;
        }
        
    }
    else if(key==Down_key)
    {
        if(event_index>1)
         event_index--;
        if(event_index == 8)
        {
            event_index = 1;
        }
        press=1;
    }
    else if(key==Coll_key)
    {
        event_index = 8;
        press=1;
    }
    else if(key== ENTER_key)
    {
        
        clcd_print("                ",LINE1(0));
        clcd_print("                ",LINE2(0));
        main_flag = MAIN_MENU;
        return;
    }
    
    //read adc value for speed
     speed = read_adc();
    //0-1023 convert to 0-99  speed/10.2
     speed = (short)speed/10.2 ;
     if(speed>99)
         speed=0;
     clcd_putch((speed/10) + '0', LINE2(14));
     clcd_putch((speed%10) + '0', LINE2(15));
     
     if(press==1)
     {
        store_ext_eeprom();
        press=0;//resetting 
     }

}
 static void display_time(unsigned char *clock_reg)
 {
                //BCD Format 
                //clock_reg[0] = HH
                //clock_reg[1] = MM
                //clock_reg[2] = SS

                /* To store the time in HH:MM:SS format */
       // "HH:MM:SS"
                // HH -> 
     time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
     time[1] = (clock_reg[0] & 0x0F) + '0';

     time[2] = ':';
                // MM 
     time[3] = ((clock_reg[1] >> 4) & 0x07) + '0';
     time[4] = (clock_reg[1] & 0x0F) + '0';

         time[5] = ':';
                // SS
     time[6] = ((clock_reg[2] >> 4) & 0x07) + '0';
     time[7] = (clock_reg[2] & 0x0F) + '0';
     time[8] = '\0';

     clcd_print(time, LINE2(0)); // HH:MM:SS 
 }
 static void get_time(unsigned char *clock_reg)
     {
         clock_reg[0] = read_ds1307(HOUR_ADDR); // HH -> BCD 
         clock_reg[1] = read_ds1307(MIN_ADDR); // MM -> BCD 
         clock_reg[2] = read_ds1307(SEC_ADDR); // SS -> BCD 
     }
 
 void main_menu(void)
 {
     clcd_putch( '*', LINE1(0));
     clcd_print(options[menu_index],LINE1(2));

     if((menu_index + 1) <= 3)
     clcd_print(options[menu_index + 1],LINE2(2));
     else
      clcd_print("                ",LINE2(0));   
     key = read_dkp_edge();
     
     if(key == Up_key)
     {
         //scroll thne menu up
         if(menu_index<=2)
            menu_index++;
        if(menu_index == 4)
        {
            
            menu_index = 0;
        }
     }
     else if(key==Down_key)
    {
        if(menu_index>=1)
         menu_index--;
       
    }
     else if(key == ENTER_key)
     {
         if(menu_index == 0)
         {    
          main_flag = VIEW_LOG;
          clcd_print("                ",LINE1(0));
          clcd_print("                ",LINE2(0));
          return;
         }
         else if(menu_index == 1 )
         {
          main_flag =  CLEAR_LOG;
          return;
         }
         else if(menu_index == 2)
         {
          main_flag =  DOWNLOAD_LOG;
          return;
         }
         else if(menu_index == 3)
         {
             main_flag = SET_TIME;
             return;
         }
     }
     else if(key==EXIT_key)
     {
         clcd_print("                ",LINE1(0));
         clcd_print("                ",LINE2(0));
         
         main_flag =  DASH_BOARD;
         clear_flag = 0;   //resetting clear flag to download new events
     }
 }
 void view_log(void)
 {
     static unsigned log_index = 0;
      key = read_dkp_edge();
      
      if(clear_flag==0)
     {
          clcd_print("TIME      EV  SP",LINE1(0));
         addr = log_index * 0x0C;
         
             for(int j=0;j<16;j++)
             {
                 if(j==8||j==9||j==12||j==13)
                 view_logs[j]=' ';
                 else
                 view_logs[j] = read_ext_eeprom(addr++);
             }
             
             clcd_print(view_logs,LINE2(0));
            if (key == Up_key)
            {
                if (log_index < count - 1)  // Move up if there are more logs
                {
                    log_index++;
                }
            }
            else if (key == Down_key)
            {
                if (log_index > 0)  // Move down but not below the first entry
                {
                    log_index--;
                }
            }

       }
     else
     {
         clcd_print("No logs present ",LINE1(0));
         clcd_print("                ",LINE2(0));
     }
      
     if(key == EXIT_key)
     {     
     clcd_print("                ",LINE1(0));
     clcd_print("                ",LINE2(0));
     main_flag = MAIN_MENU;
     log_index = 0;
     return;
     }
 }
 void download_log(void)
 {
     clcd_print("Downloaded Logs ",LINE1(0));
     clcd_print("                ",LINE2(0));
     if(clear_flag==0)
     {
         addr = 0x00;
         for(int i=0;i<count;i++)
         {
             for(int j=0;j<12;j++)
             {
                 download_data[j] = read_ext_eeprom(addr++);
             }
             puts("TIME    EVSP");
             puts("\n\r");
             puts(download_data);
             puts("\n\r");
         }
     }
     else
     {
         puts("NO LOGS IN\n\r");
     }
     
     
     if(++wait==5)
     {    
     main_flag = MAIN_MENU;
     wait=0;
     clcd_print("                ",LINE1(0));
     clcd_print("                ",LINE2(0));
     return;
     }
 }
 void clear_log(void)
 {
     clcd_print("  Cleared Logs  ",LINE1(0));
     clcd_print("                ",LINE2(0));
     addr = 0x00;
     count = 0;
     clear_flag =1;
     if(++wait==50)
     {   
      main_flag = MAIN_MENU;
      wait=0;
      return;
     }
     
 }
   
 void set_time(void)
 {   
     static int blink_flag = 0;
     clcd_print("    HH:MM:SS    ",LINE1(0));
     if(once==1)
     {
     strcpy(temp,time);
     once=0;
     }
       key = read_dkp_edge();
      clcd_print(temp,LINE2(4));
     if(key == Up_key)
     {
         
         if(change_field==1) ///hours field
         { 
             
             value=((temp[0] - '0') * 10) + (temp[1] - '0');
             value = (value + 1)%24;
             temp[0]=(value/10)+'0';
             temp[1]=(value%10)+'0';  
         }
         else if(change_field==2)//minutes field
         { 
             
                 value=((temp[3] - '0') * 10) + (temp[4] - '0');
                 value = (value+1)%60;
                 temp[3]=(value/10)+'0';
                 temp[4]=(value%10)+'0';    
         }
         else if(change_field==3)  //seconds field
          { 
             
             value=((temp[6] - '0') * 10) + (temp[7] - '0');
             value = (value + 1)%60;
             temp[6]=(value/10)+'0';
             temp[7]= (value%10)+'0';     
         }
         clcd_print(temp, LINE2(4));
     }
      else if(key == Down_key)
     { 
          // Clear previous highlights before updating
            clcd_putch(' ', LINE2(4));
            clcd_putch(' ', LINE2(5));
            clcd_putch(' ', LINE2(7));
            clcd_putch(' ', LINE2(8));
            clcd_putch(' ', LINE2(10));
            clcd_putch(' ', LINE2(11));                                                                 
            change_field++;
            wait=0;
            if(change_field > 3)
            {
             change_field=1;
            }
     }   
     
       // Blinking logic
    if (++wait<20)  // Change the blink every 200 iterations
    {
        wait = 0;
        blink_flag = !blink_flag;
    }
      if(blink_flag)
      {
         if(change_field==1)     //hours field
         {     
              clcd_putch('_',LINE2(4));
              clcd_putch('_',LINE2(5));   
         }
         else if(change_field==2)  //minutes field
         { 
               clcd_putch('_',LINE2(7));
               clcd_putch('_',LINE2(8));
         }
         else if(change_field==3)  //seconds field
          { 
               clcd_putch('_',LINE2(10));
               clcd_putch('_',LINE2(11));
          }
      }
     if(key == ENTER_key)
     {
        // Convert ASCII to BCD
        hour_bcd = ((temp[0] - '0') << 4) | (temp[1] - '0');
        min_bcd = ((temp[3] - '0') << 4) | (temp[4] - '0');
        sec_bcd = ((temp[6] - '0') << 4) | (temp[7] - '0');
        write_ds1307(SEC_ADDR, sec_bcd);
        write_ds1307(MIN_ADDR, min_bcd);
        write_ds1307(HOUR_ADDR, hour_bcd);
        
        main_flag = MAIN_MENU;
        return;
     }
      else if(key == EXIT_key)
     {     
     clcd_print("                ",LINE1(0));
     clcd_print("                ",LINE2(0));
     main_flag = MAIN_MENU;
     return;
     }
 }
 
 void store_ext_eeprom()
 {
            count++;
         if(count>10)
         {
             count=0;
             addr=0x00;
         }
            
         for(int i=0;i<8;i++)
         {
             write_ext_eeprom(addr++,time[i]);
         }
           write_ext_eeprom(addr++,events[event_index][0]);
           write_ext_eeprom(addr++,events[event_index][1]);
     
           write_ext_eeprom(addr++,(speed/10)+'0');
           write_ext_eeprom(addr++,(speed%10)+'0');  
 }