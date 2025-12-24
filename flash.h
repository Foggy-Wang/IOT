#ifndef _FLASH_H
#define _FLASH_H

#include "mcu.h"
#include "string.h"

#define USE_BIOS_FLASH (0)

#if(USE_BIOS_FLASH==0)

#define FLASH_KEY1 0x45670123U
#define FLASH_KEY2 0xCDEF89ABU

#define FLASH_PDKEY1 0x04152637U
#define FLASH_PDKEY2 0xFAFBFCFDU

#define FLASH_OPTKEY1 0x08192A3BU
#define FLASH_OPTKEY2 0x4C5D6E7FU

#define FLASH_PAGE_SIZE ((uint32_t)0x800)

void flash_init();

uint8_t flash_erase(uint16_t sect);

uint8_t flash_write(uint16_t sect,uint16_t offset,uint16_t N,uint8_t *buf);

uint8_t flash_write_physical(uint32_t addr,uint16_t N,uint8_t buf[]);

void flash_read_logic(uint8_t *dest,uint16_t sect,uint16_t offset,uint16_t N);

void flash_read_physical(uint8_t *dest,uint32_t addr,uint16_t N);

void flash_protect(uint8_t M);
void flash_unprotect(uint8_t M);

uint8_t flash_isempty(uint16_t sect,uint16_t N);

uint8_t flash_isSectorProtected(uint16_t sect);

#elif (USE_BIOS_FLASH == 1)
#define flash_init ((void ()())(component_fun[23]))
#define flash_erase ((uint8_t ()(uint16_t sect))(component_fun[24]))
#define flash_write ((uint8_t ()(uint16_t sect,uint16_t offset,uint16_t N,uint8_t buf))(component_fun[25]))
#define flash_write_physical ((uint8_t ()(uint32_t destaddr,uint16_t N,uint8_t buf))(component_fun[26]))
#define flash_read_logic ((void ()(uint8_t dest,uint16_t sect,uint16_t offset,uint16_t N))(component_fun[27]))
#define flash_read_physical ((void ()(uint8_t dest,uint32_t addr,uint16_t N))(component_fun[28]))
#define flash_protect ((void ()(uint8_t sect))(component_fun[29]))
#define flash_isempty ((uint8_t ()(uint16_t sect,uint16_t offset,uint16_t N))(component_fun[30]))
#endif

#endif