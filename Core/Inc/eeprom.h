#ifndef EEPROM_H__
#define EEPROM_H__  

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file    eeprom.h
 * @brief   This file defines the function declaration for using the flash memory as eeprom.
 *         - Memory Address Definitions:
 *           FLASH_START_ADDRESS and FLASH_END_ADDRESS are defined to specify the range of the flash memory that can be utilized. 
 *           These addresses are crucial for ensuring that memory operations do not exceed the defined boundaries, 
 *           which can lead to memory corruption or hardware faults.
 *           EEPROM_SIZE is defined as 128 KB (128 * 1024 bytes), indicating the size allocated for EEPROM, 
 *           which is non-volatile memory typically used for storing small amounts of data.
 *         - FLASH_CURRENT_MEMORY_ADDRESS is declared as static and volatile = FLASH_START_ADDRESS
 *         - Flash_Write_Data: This function writes a specified number of 32-bit words to flash memory, starting from a given address. 
 *           The success or failure of the write operation is indicated by the return value.
 *         - FLASH_ReadByte: This function reads a single byte from a specified memory address, returning the byte read.
 *         - EEPROM_EraseSector: This function erases a specific sector in flash memory, allowing for the reuse of that memory.
 *         - WRITE_ALL_PARAMETERS_INTO_FLASH: This function is used to write a set of parameters into flash memory, 
 *           which might be useful for storing configuration or state information.  
 ********************************************************************************************************************
 * @author  UnivLabs/NEERAJ GUPTA
 * 
 * @attention
 * COPYRIGHT NOTICE: (c) 2024, UnivLabs Pvt. Ltd. All rights reserved.
 * This software is confidential and proprietary information of UnivLabs Pvt. Ltd.
 * and its suppliers. Use, disclosure, or reproduction is prohibited without
 * the prior express written permission of UnivLabs Pvt. Ltd.
 *
 */
/* USER CODE END Header */


/** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */

/** 
 * @defgroup flash flash as eeprom 
 * This group manages various flash memory as eeprom.
 * 
 * The primary functions within this group handle flash memory as eeprom inside MCU, 
 * These functions are responsible for:
 *  - `EEPROM_EraseSector()`:Erases a specified sector in the EEPROM.
 *  - `Flash_Write_Data()`: Writes data to a specified flash memory address in the Flash memory.
 *  - `FLASH_ReadByte()`:Reads a 32-bit word from a specified Flash memory address.
 *  - `WRITE_ALL_PARAMETERS_INTO_FLASH()`: Writes all parameters into Flash memory.
 * @{
 */







#include <stdint.h>

#define EEPROM_SIZE        (128U * 1024U)     // EEPROM size in bytes

extern const uint32_t flash_start_address;
extern const uint32_t flash_end_address;

uint32_t flash_write_data(const uint32_t start_sector_address, const uint32_t data, const uint8_t number_of_words);
uint32_t flash_read_byte(uint32_t address);
void eeprom_erase_sector(const uint32_t sector_address);
void write_all_parameters_into_flash(const uint32_t data);

#ifdef __cplusplus
}
#endif

#endif /* EEPROM_H__ */
