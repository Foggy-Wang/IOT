
#ifndef GEC_H    //防止重复定义（GEC_H 开始）
#define GEC_H
#include "mcu.h"
#include "printf.h"
#include "flash.h"
#include "emuart.h"
#include "includes.h"

#define GEC_USER_SECTOR_START    (26)   /*【0启动】2/2处，0-0启动，26-从BIOS启动*/
#define GEC_COMPONENT_LST_START  (19)   //构件库函数列表开始扇区号
#define BIOS_UART_UPDATE_IRQn    (55)   //BIOS程序写入串口的中断号（STM32，仅一处）

#define GEC_DYNAMIC_START        (14)                                     
#define GEC_DYNAMIC_END	         (18) 

void **  component_fun;
void SYSTEM_FUNCTION(uint8_t * data);
#endif  //防止重复定义（GEC_H 结尾）
