#include "includes.h"
void User_SysFun(uint8_t ch);

void UART_User_Handler(void)
{

    uint8_t flag,ch;
    DISABLE_INTERRUPTS;      

    if(!uart_get_re_int(UART_User)) goto UART_User_Handler_EXIT;

    ch = uart_re1(UART_User,&flag);        
    if(!flag) goto UART_User_Handler_EXIT; 
        uart_send1(UART_User,ch);     
    /*
       User_SysFun(ch);          //利用User串口进行程序更新
       if (gcRecvLen == 0) goto UART_User_Handler_EXIT; 
       //至此，不仅收到完整帧，且序号比较也一致，可以根据命令字节gcRecvBuf[16]进行编程
       switch(gcRecvBuf[16])  //帧标识
       {
           case 1:  //0之外的数据，自身命令
           break;
           default:
           break;
        }
        gcRecvLen = 0;   //帧已经使用完毕，下次若收到一个字节，可以继续组帧
        //【使用模板提供的User串口通信帧结构（结束)】
     */

UART_User_Handler_EXIT:
    ENABLE_INTERRUPTS;
}


void User_SysFun(uint8_t ch)
{

    if(gcRecvLen == 0)  gcRecvLen =useremuart_frame(ch,(uint8_t*)gcRecvBuf);

    if(gcRecvLen == 0) goto User_SysFun_Exit;

    if(strncmp((char *)(gcRecvBuf),(char *)((MCU_SECTOR_NUM-1)*MCU_SECTORSIZE+
       MCU_FLASH_ADDR_START),16) != 0)
    {
        gcRecvLen = 0;      
        goto User_SysFun_Exit;
    }

    switch(gcRecvBuf[16])  
    {
        case 0:
            SYSTEM_FUNCTION((uint8_t *)(gcRecvBuf+17));
            gcRecvLen = 0;     
        break;
        default:
        break;
    }
User_SysFun_Exit:
    return;
}

void SPI1_IRQHandler(void)
{
	uint8_t ch;

	DISABLE_INTERRUPTS;      
	ch = spi_receive1(SPI_1);
	uart_send1(UART_User,ch);
	ENABLE_INTERRUPTS;       
}


void SPI2_IRQHandler(void)
{
	uint8_t ch;

	DISABLE_INTERRUPTS;      
	ch = spi_receive1(SPI_2);    
	uart_send1(UART_User,ch);
	ENABLE_INTERRUPTS;       
}

