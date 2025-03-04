/* USER CODE BEGIN Header */
/** 
 * @file    eeprom.c
 * @brief   This file c code for function necessary for using the flash memory as eeprom.
 *         - Memory Address Definitions:
 *           flash_start_address and flash_end_address are defined to specify the range of the flash memory that can be utilized. 
 *           These addresses are crucial for ensuring that memory operations do not exceed the defined boundaries, 
 *           which can lead to memory corruption or hardware faults.
 *           EEPROM_SIZE is defined as 128 KB (128 * 1024 bytes), indicating the size allocated for EEPROM, 
 *           which is non-volatile memory typically used for storing small amounts of data.
 *         - flash_current_memory_address is declared as static and volatile = flash_start_address
 *         - flash_write_data: This function writes a specified number of 32-bit words to flash memory, starting from a given address. 
 *           The success or failure of the write operation is indicated by the return value.
 *         - flash_read_byte: This function reads a single byte from a specified memory address, returning the byte read.
 *         - eeprom_erase_sector: This function erases a specific sector in flash memory, allowing for the reuse of that memory.
 *         - write_all_parameters_into_flash: This function is used to write a set of parameters into flash memory, 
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
#include "eeprom.h"
#include "stm32f4xx_hal.h"

// Use const variables instead of #define
const uint32_t flash_start_address = 0x081E0000U;
const uint32_t flash_end_address = 0x08200000U;

static const uint32_t return_success = 0U;

static const uint32_t address_count = 4U;
static uint32_t data_count = 1U;

static const uint32_t bytes_per_word = 4U;
static const uint32_t additional_sector_count = 1U;

static uint32_t flash_current_memory_address = flash_start_address; 

/**
 * @brief Erases a specified sector in the EEPROM.
 * @details This function unlocks the flash memory, erases the sector
 * at the given address, and then locks the flash memory again.
 *
 * - Uses `HAL_FLASH_Unlock()` to unlock the flash memory for write operations.
 * - Calls `FLASH_Erase_Sector()` to erase the sector located at the specified address.
 * - After erasing, it locks the flash memory again using `HAL_FLASH_Lock()` to prevent further modifications.
 *
 * @param[in] sectorAddress The address of the sector to be erased.
 * @param[out] None This function does not return a value; it modifies the flash memory directly.
 * @dependency Requires HAL library functions for flash memory operations.
 * @risk Ensure that the provided address is valid; improper addresses may lead to unintended data loss.
 * @req FLSH_ERASE_SW: this function ensures proper erasing of the flash memory after whole sector is filled.
 */

void eeprom_erase_sector(const uint32_t sector_address) 
{   
    (void)HAL_FLASH_Unlock();
    FLASH_Erase_Sector(sector_address, (uint8_t)VOLTAGE_RANGE_3);
    (void)HAL_FLASH_Lock();
    return;
}

/**
 * @brief Writes data to a specified sector in the Flash memory.
 * @details This function unlocks the Flash memory, erases the relevant sector,
 * and programs the specified data into the Flash memory word by word.
 *
 * - Unlocks the Flash memory using `HAL_FLASH_Unlock()`.
 * - Sets up the `EraseInitStruct` to configure the sectors to be erased.
 * - Calculates the starting and ending sector addresses based on the input parameters.
 * - Checks if the starting sector address exceeds the defined end sector and erases the sector if needed.
 * - Programs the specified data into the Flash memory at the given start address using `HAL_FLASH_Program()`.
 * - Finally, locks the Flash memory again using `HAL_FLASH_Lock()` to prevent further modifications.
 *
 * @param[in] StartSectorAddress The starting address of the sector where data will be written.
 * @param[in] Data The data to be written to the Flash memory.
 * @param[in] numberofwords The number of words to write, determining the range of the operation.
 * @return Returns 0 upon successful execution; error handling can be added as needed.
 * @dependency Requires HAL library functions for flash memory operations.
 * @risk Ensure that the provided addresses are valid to prevent data corruption or unintended behavior.
 * @req FLSH_WRITE_SW: This function ensures writing of the flash memory at designated memory address.
 */

uint32_t flash_write_data(const uint32_t start_sector_address, const uint32_t data, const uint8_t number_of_words)
{
    static FLASH_EraseInitTypeDef erase_init_struct;

    (void)HAL_FLASH_Unlock();

    const uint32_t start_sector = start_sector_address;
    const uint32_t end_sector = start_sector_address + EEPROM_SIZE;

    erase_init_struct.TypeErase = FLASH_TYPEERASE_SECTORS;
    erase_init_struct.VoltageRange = FLASH_VOLTAGE_RANGE_3;
    erase_init_struct.Sector = start_sector;
    erase_init_struct.NbSectors = (end_sector - start_sector) + (additional_sector_count);

    if (start_sector_address > end_sector)
    {
        (void)FLASH_Erase_Sector((uint32_t)FLASH_SECTOR_23, (uint8_t)VOLTAGE_RANGE_3);
    }
    else
    {
        (void)HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, start_sector_address, data);
    }

    (void)HAL_FLASH_Lock();
    return return_success;
}

/**
 * @brief Reads a 32-bit word from a specified Flash memory address.
 * @details This function dereferences the given address to read the data stored at that location.
 * It assumes that the address provided points to a valid location in the Flash memory.
 *
 * @param[in] address The memory address from which the data will be read.
 * @return Returns the 32-bit word read from the specified address.
 * @req FLSH_READ_SW: This function ensures reading of the flash memory at designated memory address. 
 */

uint32_t flash_read_byte(uint32_t address) 
{
    /* LDRA_EXCLUDE 440 S
       <justification start>
       MISRA 440 S violation Cast from integral type to pointer is justified here as since variable address has to return data from physical memory address.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    return *(uint32_t *)(address);
}

/**
 * @brief Writes all parameters into Flash memory.
 * @details This function checks if the current memory address exceeds the end address of 
 * the Flash memory. If it does, the specified sector is erased, and the current memory 
 * address is reset to the starting address. Otherwise, it writes the provided data at the 
 * current memory address and increments the address for the next write operation.
 *
 * @param[in] Data The 32-bit data to be written into Flash memory.
 * @note The function ensures that Flash memory is managed correctly, avoiding overflow 
 * beyond the designated memory space. Proper handling of the current memory address 
 * is crucial for sequential data storage.
 * @req FLSH_WRITE_ALL_SW: This function ensures writing all parameters on the flash memory at designated memory address.
 */

void write_all_parameters_into_flash(const uint32_t data)
{
    if (flash_current_memory_address > flash_end_address)
    {
        eeprom_erase_sector(FLASH_SECTOR_23);
        flash_current_memory_address = flash_start_address;
    }
    else
    {
        (void)flash_write_data(flash_current_memory_address, data, (uint8_t)data_count);
        flash_current_memory_address += address_count;        
    }
    return;
}  

