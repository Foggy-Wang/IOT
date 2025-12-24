#define GLOBLE_VAR
#include "includes.h"      //包含总头文件

int main(void)
{
	uint32_t mMainLoopCount;  
	uint8_t send_data[11]={'S','P','I','-','T','e','s','t','!','\r','\n'};   
	DISABLE_INTERRUPTS;
    mMainLoopCount=0;    
	gpio_init(LIGHT_BLUE, GPIO_OUTPUT, LIGHT_OFF);
	uart_init(UART_User,115200);
	spi_init(SPI_1,SPI_MASTER,6000,0,0);
	spi_init(SPI_2,SPI_SLAVE,6000,0,0);     
 	spi_enable_re_int(SPI_2);		
	ENABLE_INTERRUPTS;
	printf("金葫芦提示：请打开readme查看测试工程功能！\r\n");
	printf("金葫芦提示：SPI构件测试开始！\r\n");
	printf("金葫芦提示：主机开始向从机发送消息\r\n");
    printf("金葫芦提示：请打开User串口查看SPI发送的数据\r\n");  

	for(;;)   
	{
		mMainLoopCount++;
        if(mMainLoopCount<=20000000) continue;
        mMainLoopCount=0;
		gpio_reverse(LIGHT_BLUE);
		printf("SPI发送开始！\r\n");
        spi_sendN(SPI_1,11,send_data);
        printf("SPI发送结束！\r\n\n");
	}  
}   