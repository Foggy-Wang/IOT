#include "flash.h"
#include "string.h"

#if(USE_BIOS_FLASH==0)

uint8_t flash_write_DoubleWord(uint32_t addr,uint32_t data_l,uint32_t data_h);
uint8_t flash_Best(uint16_t sect,uint16_t offset,uint16_t N,uint8_t *buf);

void flash_init(void)
{
    FLASH->SR &= 0xFFFFFFUL;
    if((FLASH->CR & FLASH_CR_LOCK) != 0U)
    {
        FLASH->KEYR = (uint32_t)FLASH_KEY1;
        FLASH->KEYR = (uint32_t)FLASH_KEY2;
    }
    while((FLASH->CR & FLASH_CR_LOCK) != 0U);
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    FLASH->ACR &= ~FLASH_ACR_DCEN_Msk;
    FLASH->CR &= ~FLASH_CR_PG_Msk;
}

uint8_t flash_erase(uint16_t sect)
{
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    FLASH->SR &= 0xFFFFFFUL;
    FLASH->CR &= ~FLASH_CR_PG;
    FLASH->CR |= FLASH_CR_PER;
    FLASH->CR &= ~FLASH_CR_PNB;
    FLASH->CR |= (uint32_t)(sect << 3u);
    FLASH->CR |= FLASH_CR_STRT;
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    FLASH->CR &= ~FLASH_CR_PER;
    return 0;
}

uint8_t flash_write(uint16_t sect,uint16_t offset,uint16_t N,uint8_t *buf)
{
    uint16_t i;
    FLASH->SR &= 0xFFFFFFUL;
    if(offset+N>MCU_SECTORSIZE)
    {
        flash_write(sect,offset,MCU_SECTORSIZE-offset,buf);
        flash_write(sect+1,0,N-(MCU_SECTORSIZE-offset),buf+(MCU_SECTORSIZE-offset));
    }
    else
    {
            uint8_t data[MCU_SECTORSIZE];
            flash_read_logic(data,sect,0,MCU_SECTORSIZE);
            for(i = 0;i<N;i++)
            {
                data[offset+i] = buf[i];
            }
            flash_erase(sect);
            flash_Best(sect,0,MCU_SECTORSIZE,data);
    }
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    return 0;
}

uint8_t flash_write_physical(uint32_t addr,uint16_t N,uint8_t buf[])
{
    uint16_t sect;
    uint16_t offset;
    sect = (addr-MCU_FLASH_ADDR_START)/MCU_SECTORSIZE;
    offset = addr-(sect*MCU_SECTORSIZE)-MCU_FLASH_ADDR_START;
    flash_write(sect,offset,N,buf);
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    return 0;
}

void flash_read_logic(uint8_t *dest,uint16_t sect,uint16_t offset,uint16_t N)
{
    uint8_t *src;
    src=(uint8_t *)(FLASH_BASE+sect*FLASH_PAGE_SIZE+offset);
    memcpy(dest,src,N);
}

void flash_read_physical(uint8_t *dest,uint32_t addr,uint16_t N)
{
    uint8_t *src;
    src=(uint8_t *)addr;
    memcpy(dest,src,N);
}

void flash_protect(uint8_t M)
{
    uint32_t temp;
    temp = M|((M+1)<<16);
    if((FLASH->CR & FLASH_CR_OPTLOCK) != 0U)
    {
        FLASH->OPTKEYR = (uint32_t)FLASH_OPTKEY1;
        FLASH->OPTKEYR = (uint32_t)FLASH_OPTKEY2;
    }
    while((FLASH->CR & FLASH_CR_OPTLOCK) != 0U);
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    FLASH->WRP1AR &= 0x0;
    FLASH->WRP1AR |= temp;
    FLASH->CR |= FLASH_CR_OPTSTRT;
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    FLASH->CR &= ~FLASH_CR_OPTSTRT;
}

void flash_unprotect(uint8_t M)
{
    uint32_t temp;
    temp = 0xff00ffff;
    if((FLASH->CR & FLASH_CR_OPTLOCK) != 0U)
    {
        FLASH->OPTKEYR = (uint32_t)FLASH_OPTKEY1;
        FLASH->OPTKEYR = (uint32_t)FLASH_OPTKEY2;
    }
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    FLASH->WRP1AR &= 0x0;
    FLASH->WRP1AR |= temp;
    FLASH->CR |= FLASH_CR_OPTSTRT;
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    FLASH->CR &= ~FLASH_CR_OPTSTRT;
}

uint8_t flash_isempty(uint16_t sect,uint16_t N)
{
    uint16_t i,flag;
    uint8_t dest[N];
    uint8_t *src;
    flag = 1;
    src=(uint8_t *)(FLASH_BASE+sect*FLASH_PAGE_SIZE);
    memcpy(dest,src,N);
    for(i = 0; i<N; i++)
    {
        if(dest[i]!=0xff)
        {
            flag=0;
            break;
        }
    }
    return flag;
}

uint8_t flash_isSectorProtected(uint16_t sect)
{
    uint8_t STRT,END;
    uint32_t temp;
    temp = FLASH->WRP1AR;
    STRT = temp;
    END = temp>>16;
    if(sect>=STRT && sect<END)
    return 1;
    temp = FLASH->WRP1BR;
    STRT = temp;
    END = temp>>16;
    if(sect>=STRT && sect<END)
    return 1;
    return 0;
}

uint8_t flash_write_DoubleWord(uint32_t addr,uint32_t data_l,uint32_t data_h)
{
    if((FLASH->ACR & FLASH_ACR_DCEN) != 0U)
    {
        FLASH->ACR &= ~FLASH_ACR_DCEN;
    }
    FLASH->CR |= FLASH_CR_PG;
    *(__IO uint32_t*)addr = data_l;
    *(__IO uint32_t*)(addr+4U) = data_h;
    FLASH->CR &= ~FLASH_CR_PG;
    return 0;
}
#endif

uint8_t flash_Best(uint16_t sect,uint16_t offset,uint16_t N,uint8_t *buf)
{
    uint32_t temp_l,temp_h;
    uint32_t addr;
    uint16_t i;
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    addr = (uint32_t)(FLASH_BASE+sect*FLASH_PAGE_SIZE+offset);
    for(i = 0; i < N; i+=8)
    {
        temp_l = (uint32_t)((buf[i])|(buf[i+1]<<8)|(buf[i+2]<<16)|(buf[i+3]<<24));
        temp_h = (uint32_t)((buf[i+4])|(buf[i+5]<<8)|(buf[i+6]<<16)|(buf[i+7]<<24));
        flash_write_DoubleWord((addr+i),temp_l,temp_h);
    }
    while( (FLASH->SR & FLASH_SR_BSY) != 0U);
    return 0;
}