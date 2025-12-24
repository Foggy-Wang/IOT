#include "gec.h"

void  Vectors_Init()
{
    #if (GEC_USER_SECTOR_START!=0)
    if(flash_isempty(MCU_SECTOR_NUM-1,24))
    {
        flash_write_physical((MCU_SECTOR_NUM-1)*MCU_SECTORSIZE+
        MCU_FLASH_ADDR_START,24,(uint8_t *)"0123456789ABCDEF20200716");
    }
    void ** bios=MCU_FLASH_ADDR_START;
    uint32_t user[MCU_SECTORSIZE/4];
    flash_read_physical((uint8_t *)user,GEC_USER_SECTOR_START*
    MCU_SECTORSIZE+MCU_FLASH_ADDR_START,MCU_SECTORSIZE);
    if(user[BIOS_UART_UPDATE_IRQn] != (uint32_t)bios[BIOS_UART_UPDATE_IRQn])
    {
        flash_erase(GEC_USER_SECTOR_START);
        user[BIOS_UART_UPDATE_IRQn]=(uint32_t)bios[BIOS_UART_UPDATE_IRQn];
        flash_write_physical(GEC_USER_SECTOR_START*MCU_SECTORSIZE+
        MCU_FLASH_ADDR_START,MCU_SECTORSIZE,(uint8_t *)user);
    }
    
    SCB->VTOR = (uint32_t)(GEC_USER_SECTOR_START*MCU_SECTORSIZE+
    MCU_FLASH_ADDR_START);
    component_fun=(void **)(MCU_FLASH_ADDR_START+
    GEC_COMPONENT_LST_START*MCU_SECTORSIZE);
    printf("  【User提示】：将进入User的main()执行...\r\n");
    
    #endif
}

void SYSTEM_FUNCTION(uint8_t * data)
{
    uint8_t info[MCU_SECTORSIZE];
    uint8_t i;
    switch(data[0])
    {
        case 0:
        if(strncmp((char *)(data+1),(char *)((MCU_SECTOR_NUM-1)*
           MCU_SECTORSIZE+MCU_FLASH_ADDR_START+16),8) == 0)
        {
            emuart_sendN(4,(uint8_t *)"same");
            break;
        }
        memcpy(component_fun[25],"user\0",5);
        NVIC_SystemReset();
        break;
        
        case 1:
        switch(data[1])
        {
            case 'r':
            flash_read_physical((uint8_t *)info,(MCU_SECTOR_NUM-1)*
                      MCU_SECTORSIZE+MCU_FLASH_ADDR_START,MCU_SECTORSIZE);
            emuart_sendN(MCU_SECTORSIZE,(uint8_t *)(info));
            break;
            case 'w':
            flash_erase(MCU_SECTOR_NUM-1);
            flash_write_physical((MCU_SECTOR_NUM-1)*MCU_SECTORSIZE+
                      MCU_FLASH_ADDR_START,MCU_SECTORSIZE,(uint8_t *)(data+2));
            emuart_sendN(3,(uint8_t *)"get");
            break;
            default:
            break;
        }
        break;
        case 9:
        emuart_sendN(19,(uint8_t *)MCU_TYPE);
        break;
        case 20:
        i=0;
        if(gcRecvLen==24)
        {
            switch(strncmp((char *)gcReccrc32,(char *)gcRecvBuf+1+17,4))
            {
                case 0:
                default:
                gcRecvDCLen=gcRecvBuf[5+17]*256+gcRecvBuf[6+17];
                if(gcRecvDCLen>((GEC_DYNAMIC_END-GEC_DYNAMIC_START+1)*
                MCU_SECTORSIZE))
                {
                    gcRecvDCLen=0xFFFF;
                    emuart_sendN(2,(uint8_t *)"no");
                    break;
                }
                else
                {
                    emuart_sendN(3,(uint8_t *)"new");
                    for(i=GEC_DYNAMIC_START;i<=GEC_DYNAMIC_END;i++)
                    {
                        flash_erase(i);
                    }
                    gcRecvDCLen=0;
                    gcReccrc32[0]=gcRecvBuf[1+17];
                    gcReccrc32[1]=gcRecvBuf[2+17];
                    gcReccrc32[2]=gcRecvBuf[3+17];
                    gcReccrc32[3]=gcRecvBuf[4+17];
                    break;
                }
                break;
            }
        }
        else
        {
            if(gcRecvDCLen==(gcRecvBuf[5+17]*256+gcRecvBuf[6+17]+24-gcRecvLen))
            {
                emuart_sendN(2,(uint8_t *)"ok");
            }
            else
            {
                emuart_sendN(3,(uint8_t *)"get");
            }
            flash_write_physical((GEC_DYNAMIC_START+(gcRecvDCLen/MCU_SECTORSIZE))*
                MCU_SECTORSIZE+gcRecvDCLen-(gcRecvDCLen/MCU_SECTORSIZE)*MCU_SECTORSIZE,
                gcRecvLen-17-7,(uint8_t *)(gcRecvBuf+7+17));
            gcRecvDCLen+=(gcRecvLen-7-17);
            break;
        }
        break;
    }
    return;
}