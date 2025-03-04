/* USER CODE BEGIN Header */
/** 
 * @file    serial_receive_support.c
 * @brief   This file gives c code for functions which receives tell back from camera FPGA upon query: 
 *          factory_reset_tellback,sharpness_tellback,saturation_tellback, 
 *          enhancement_tellback,mcu_flash_camera_logging,white_balance_tellback,screen_freeze_tellback, 
 *          surgical_profile_tellback,zoom_tellback,detect_ls_command,detect_command_serial_receive.   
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
#include <stdbool.h>
#include "usart.h"
#include "eeprom.h"
#include "camera_menu_support.h"
#include "serial_receive_support.h"
#include "print_on_screen_support.h"

static CONST_CHAR_PTR checking_null = (CONST_CHAR_PTR) 0;

static const uint32_t led_intensity_val_0       = 0U;
static const uint32_t led_intensity_val_5       = 5U;
static const uint32_t led_intensity_val_10      = 10U;
static const uint32_t led_intensity_val_15      = 15U;
static const uint32_t led_intensity_val_20      = 20U;
static const uint32_t led_intensity_val_25      = 25U;
static const uint32_t led_intensity_val_30      = 30U;
static const uint32_t led_intensity_val_35      = 35U;
static const uint32_t led_intensity_val_40      = 40U;
static const uint32_t led_intensity_val_45      = 45U;
static const uint32_t led_intensity_val_50      = 50U;
static const uint32_t led_intensity_val_55      = 55U;
static const uint32_t led_intensity_val_60      = 60U;
static const uint32_t led_intensity_val_65      = 65U;
static const uint32_t led_intensity_val_70      = 70U;
static const uint32_t led_intensity_val_75      = 75U;
static const uint32_t led_intensity_val_80      = 80U;
static const uint32_t led_intensity_val_85      = 85U;
static const uint32_t led_intensity_val_90      = 90U;
static const uint32_t led_intensity_val_95      = 95U;
static const uint32_t led_intensity_val_100     = 100U;
static const uint32_t led_intensity_val_min     = 0U;
static const uint32_t led_intensity_val_max     = 100U;

static bool command_detected = false;

static const size_t buffer_size = 100U;
static const uint32_t initial_index_rec = 0U;
static const uint32_t initial_ls_index_rec = 0U;
static const uint8_t initial_buffer_value = 0x0U;

static const uint32_t initial_index = 0U;
static const uint32_t initial_flash_memory_data = 0U;
static const uint32_t initial_read_flash_memory_address = 0U;

static const uint32_t initial_formal_camera_parameters = 0U;

//////////////////////////NEW//////////////////////////////////////


static const uint32_t buffer_offset_1 = 1U;
static const uint32_t buffer_offset_2 = 2U;
static const uint32_t buffer_offset_3 = 3U;
static const uint32_t buffer_offset_4 = 4U;

static const uint32_t index_offset_1 = 1U;
static const uint32_t index_offset_2 = 2U;
static const uint32_t index_offset_3 = 3U;
static const uint32_t index_offset_4 = 4U;
static const uint32_t index_shift = 8U;

static const uint32_t mask_wb_index         = 0x1U;
static const uint32_t mask_profile_index    = 0xEU;
static const uint32_t mask_zoom_index       = 0x70U;
static const uint32_t mask_stu_index        = 0x1F80U;
static const uint32_t mask_enhmode_index    = 0x6000U;
static const uint32_t mask_enh_index        = 0x18000U;
static const uint32_t mask_shp_index        = 0xE0000U;

static const uint32_t shift_wb_index        = 0U;
static const uint32_t shift_profile_index    = 1U;
static const uint32_t shift_zoom_index      = 4U;
static const uint32_t shift_stu_index       = 7U;
static const uint32_t shift_enhmode_index   = 13U;
static const uint32_t shift_enh_index       = 15U;
static const uint32_t shift_shp_index       = 17U;

static uint8_t usart_control_char_cr = 0x0DU; // Carriage Return
static uint8_t usart_control_char_lf = 0x0AU; // Line Feed

static const uint32_t is_null = 0U;

static const uint32_t buffer_size_1 = 1U;
static const uint32_t buffer_size_2 = 2U;
static const uint32_t buffer_size_3 = 3U;
static const uint32_t buffer_size_4 = 4U;
static const uint32_t buffer_size_5 = 5U;

/**
 * @brief  Reads a byte of data from the MCU's flash memory based on a command received over a serial port.
 * This function is designed to be called in a context where it can access a buffer containing commands 
 * sent to the microcontroller via a serial communication interface (USART). Specifically, it looks for 
 * a command starting with "$RDFLASH:" that indicates a request to read a value from flash memory.
 * @details - The function first searches for the command "$RDFLASH:" in the `buffer_to_receive_via_ls` buffer, which 
 *   contains incoming data. If the command is found, it proceeds to parse the flash memory address from 
 *   the buffer.
 * 
 * - The address is determined by the characters following the command in the buffer, specifically the 
 *   next four bytes (representing a 32-bit unsigned integer). Each byte is read from the buffer and 
 *   shifted into the appropriate position to reconstruct the full address.
 * 
 * - Once the address is constructed, the function calls `flash_read_byte` to read the byte of data 
 *   stored at that address in the MCU's flash memory.
 *
 * - The read data is then prepared for transmission back to the sender. The data, along with the original 
 *   command information, is formatted and sent via the USART using `USART2_TX`. The output format includes 
 *   the original command and the read data in hexadecimal format, followed by a carriage return and 
 *   line feed (CRLF) to signify the end of the message.
 * 
 * - Variables used within the function are declared as `volatile` to prevent the compiler from optimizing 
 *   them away, as their values may change unexpectedly (e.g., when interacting with hardware).
 *
 * - After the operation, all temporary variables are reset to ensure that the function is clean for 
 *   potential subsequent calls.
 *
 * 
 * @param[in] None This function operates on global variables and does not accept parameters.
 * @param[out] None No output parameters produced; communication occurs via USART.
 * @dependency Relies on `flash_read_byte` for reading flash memory and `USART2_TX` for sending data.
 * @risk Potential for invalid memory access if the constructed address is out of range.
 * @req SR_PRT_TELL_BACK_SW: This function reads the command from serial port in PC & read parameters from flash memory & give the same to pc. 
 **/
 
static inline void serial_port_read_mcu_flash(void)
{
    const uint8_t index_1u = 1U;
    const uint8_t index_2u = 2U;
    const uint8_t index_3u = 3U;
    const uint8_t index_4u = 4U;
    
    const uint8_t index_6u = 6U;
    const uint8_t index_7u = 7U;
    const uint8_t index_8u = 8U;
    const uint8_t index_9u = 9U;
    
    const uint32_t shift_24 = 24U;
    const uint32_t shift_16 = 16U;
    const uint32_t shift_8  = 8U;
    const uint32_t shift_0  = 0U;
    
    const uint32_t mask_8_flash   = 0xFFU;
    
    const uint32_t mask_24  = 0xFF000000U;
    const uint32_t mask_16  = 0x00FF0000U;
    const uint32_t mask_8   = 0x0000FF00U;
    const uint32_t mask_0   = 0x000000FFU;
    
    uint8_t index;
    uint32_t read_flash_memory_address = 0U;
    uint32_t flash_memory_data;
    uint32_t buffer_to_receive_via_ls_1u;
    uint32_t buffer_to_receive_via_ls_2u;
    uint32_t buffer_to_receive_via_ls_3u;
    uint32_t buffer_to_receive_via_ls_4u;
    uint8_t log_tx_buffer[12] = {0};

    /* LDRA_EXCLUDE 554 S
       <justification start>
       MISRA 554 S violation Cast to an unrelated type is justified here as variable "location" returns the starting location of string "RDFLASH:" in array.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    CHAR_PTR location = strstr((CONST_CHAR_PTR)buffer_to_receive_via_ls, "RDFLASH:");
    CHAR_PTR* location_address = &location;


    if (location != (void *)0U)
    {
       /* LDRA_EXCLUDE 434 S
           <justification start>
           MISRA 434 S violation: Signed/unsigned conversion without cast is justified because the index is calculated as the offset of "RDFLASH:" in the array.
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */

        /* LDRA_EXCLUDE 567 S
           <justification start>
           MISRA 567 S violation Pointer arithmetic is not on array is justified here as variable "location" has been typecast to get the index. 
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */
        
        /* LDRA_EXCLUDE 554 S
           <justification start>
           MISRA 554 S Cast to an unrelated type is justified here as variable "location" has been typecast to get the index. 
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */
        
        index = ((uint8_t *)location_address - buffer_to_receive_via_ls);
        index = index + 7U;
        buffer_to_receive_via_ls_1u = (uint32_t)buffer_to_receive_via_ls[index + index_1u];
        buffer_to_receive_via_ls_2u = (uint32_t)buffer_to_receive_via_ls[index + index_2u];
        buffer_to_receive_via_ls_3u = (uint32_t)buffer_to_receive_via_ls[index + index_3u];
        buffer_to_receive_via_ls_4u = (uint32_t)buffer_to_receive_via_ls[index + index_4u];
        
        read_flash_memory_address = (read_flash_memory_address | ((buffer_to_receive_via_ls_1u << shift_24) & (mask_24)));
        read_flash_memory_address = (read_flash_memory_address | ((buffer_to_receive_via_ls_2u << shift_16) & (mask_16)));
        read_flash_memory_address = (read_flash_memory_address | ((buffer_to_receive_via_ls_3u << shift_8) & (mask_8)));
        read_flash_memory_address = (read_flash_memory_address | ((buffer_to_receive_via_ls_4u << shift_0) & (mask_0)));

        if ((read_flash_memory_address < flash_start_address) || (read_flash_memory_address > flash_end_address))
        {
            read_flash_memory_address = flash_start_address;
        }

        flash_memory_data = flash_read_byte(read_flash_memory_address);
        log_tx_buffer[index_6u] = (uint8_t)((flash_memory_data >> shift_24) & (mask_8_flash));
        log_tx_buffer[index_7u] = (uint8_t)((flash_memory_data >> shift_16) & (mask_8_flash));
        log_tx_buffer[index_8u] = (uint8_t)((flash_memory_data >> shift_8) & (mask_8_flash));
        log_tx_buffer[index_9u] = (uint8_t)((flash_memory_data >> shift_0) & (mask_8_flash));

        USART2_TX((uint8_t)'W');
        USART2_TX(buffer_to_receive_via_ls[index + index_1u]);
        USART2_TX(buffer_to_receive_via_ls[index + index_2u]);
        USART2_TX(buffer_to_receive_via_ls[index + index_3u]);
        USART2_TX(buffer_to_receive_via_ls[index + index_4u]);
        USART2_TX((uint8_t)':');
        USART2_TX(log_tx_buffer[index_6u]);
        USART2_TX(log_tx_buffer[index_7u]);
        USART2_TX(log_tx_buffer[index_8u]);
        USART2_TX(log_tx_buffer[index_9u]);
        USART2_TX(usart_control_char_cr);
        USART2_TX(usart_control_char_lf);

        location = (void *)0U;
    }
    return;
}

/**
 * @brief Processes commands related to factory reset settings, including color levels, sharpness, and enhancement settings.
 * @details This inline function analyzes the incoming data from `buffer_to_receive_via_usart` for specific 
 *  command patterns that signify settings for color levels, sharpness levels, and enhancement operations. 
 *  Each command corresponds to a specific setting, and if matched, it updates relevant global index variables 
 *  and flags to indicate that a valid command has been detected.
 * 
 * - The function checks for predefined command strings using `strstr`. Each command corresponds to a unique 
 *   configuration setting, affecting parameters like color, sharpness, and enhancement.
 * 
 * - For color settings, it assigns values to the `stu_index` variable based on matching commands, signaling 
 *   specific color levels.
 * 
 * - For sharpness settings, it sets the `shp_index` variable, determining the sharpness level as specified by 
 *   the detected command.
 * 
 * - For enhancement operations, it assigns values to `enh_index`, indicating whether enhancement is enabled 
 *   or disabled.
 * 
 * - The `command_detected` flag is set to true when any of the commands are successfully matched, allowing 
 *   the system to react accordingly.
 * 
 * @param[in] None This function operates on global variables and does not accept parameters.
 * @param[out] None No output parameters produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `buffer_to_receive_via_usart`, `stu_index`, `shp_index`, 
 *  `enh_index`, and `command_detected`.
 * @risk Potential for unrecognized commands if input does not match expected patterns.
 * @req CM_FCT_RST_TELL_BACK_SW: This function receives tell back of factory reset & sets the parameter.
 **/
 
static inline void factory_reset_tellback(void)
{
    ////////////////////COLOR///////////////////////////////
    CONST_CHAR_PTR commands_1[5U] = 
    {
        "%RE:050E:01:86:2C", "%RE:0536:01:86:2C", "%RE:055E:01:83:29", "%RE:0586:01:A5:0F", "%RE:05AE:01:A5:0F"
    };

    const STUsubmenuOptions color_levels[5U] = 
    {
        [0] = COLORLEVEL20,
        [1] = COLORLEVEL20,
        [2] = COLORLEVEL19,
        [3] = COLORLEVEL27,
        [4] = COLORLEVEL27
    };

    for (size_t i = 0U; i < (sizeof(commands_1) / sizeof(commands_1[0U])); ++i) 
    {
        if (strstr(buffer_to_receive_via_usart, commands_1[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            stu_index = color_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
    ///////////////////////Sharpness/////////////////////////////////
    CONST_CHAR_PTR commands_2[5U] = 
    {
        "%RE:0507:01:01:AB", "%RE:052F:01:01:AB", "%RE:0557:01:02:A8", "%RE:057F:01:02:A8", "%RE:05A7:01:04:AE"
    };

    const SHPsubmenuOptions sharpness_levels[5U] = 
    {
        [0] = SHARPEST,
        [1] = SHARPEST,
        [2] = SHARP,
        [3] = SHARP,
        [4] = SOFT
    };

    for (size_t i = 0U; i < (sizeof(commands_2) / sizeof(commands_2[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_2[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            shp_index = sharpness_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break; 
        }
    }

    /////////////////////////////ENH///////////////////////////////////////
    CONST_CHAR_PTR commands_3[2U] = 
    {
        "%RE:0527:01:FF:55", "%RE:054F:01:FF:55"
    };

    const ENHsubmenuOptions enhancement_levels[2U] = 
    {
        [0] = ENHANCEMENT_OFF_OPERATION,
        [1] = ENHANCEMENT_OFF_OPERATION
    };

    for (size_t i = 0U; i < (sizeof(commands_3) / sizeof(commands_3[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_3[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            enh_index = enhancement_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }

    CONST_CHAR_PTR commands_4[3U] = 
    {
        "%RE:0577:01:FF:55", "%RE:059F:01:FB:51", "%RE:05C7:01:FB:51"
    };

    const ENHsubmenuSelection enhancement_mode_indices[3U] = 
    {
        [0] = ENHANCE_RED,
        [1] = ENHANCE_RED_YELLOW,
        [2] = ENHANCE_YELLOW
    };
    
    for (size_t i = 0U; i < (sizeof(commands_4) / sizeof(commands_4[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_4[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            enhmode_index = enhancement_mode_indices[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break; 
        }
    }
}

/**
 * @brief Handles sharpness setting commands based on the currently active profile.
 * @details This inline function examines the incoming data from `buffer_to_receive_via_usart` to detect
 * specific command patterns that correspond to sharpness settings. The function supports multiple
 * profiles (PROFILE1 through PROFILE5), each associated with a unique set of commands that adjust
 * the sharpness level of a system. When a command is recognized, the function updates the global
 * variable `shp_index` to reflect the selected sharpness level and sets the `command_detected` flag
 * to true.
 *
 * - The function uses the `strstr` function to search for specific command strings within the 
 *   `buffer_to_receive_via_usart`, which contain the necessary data to determine the sharpness settings.
 *
 * - Each profile has a defined set of commands:
 *   - `SHARPNESSOFF` corresponds to no sharpness applied.
 *   - `SHARPEST` applies the maximum sharpness.
 *   - `SHARP` applies a standard sharpness level.
 *   - `SOFT` applies a soft sharpness level.
 *
 * - When a command matches the expected pattern for the current profile, the corresponding value is
 *   assigned to `shp_index`, indicating the new sharpness setting.
 *
 * - The `command_detected` flag is set to true whenever a command is successfully matched, enabling
 *   the system to take appropriate actions based on the updated sharpness level.
 *
 * @param[in] None This function operates solely on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `buffer_to_receive_via_usart`, `shp_index`, and 
 *  `command_detected`.
 * @risk The function may not recognize commands if they do not conform to the expected format, which
 *  could lead to unhandled states or unexpected behavior.
 * @req CM_SRP_TELL_BACK_SW: This function receives tell back of Sharpness level & sets the parameter.
 */
 
static inline void sharpness_tellback(void)
{
    if (profile_index == PROFILE1)
    {
        CONST_CHAR_PTR commands[4U] = 
        {
            "%RE:0507:01:00:AA", "%RE:0507:01:01:AB", "%RE:0507:01:02:A8", "%RE:0507:01:04:AE"
        };

        const SHPsubmenuOptions sharpness_levels[4U] = 
        {
            [0] = SHARPNESSOFF,
            [1] = SHARPEST,
            [2] = SHARP,
            [3] = SOFT
        };

        for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                shp_index = sharpness_levels[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }

    if (profile_index == PROFILE2)
    {
        CONST_CHAR_PTR commands[4U] = 
        {
            "%RE:052F:01:00:AA", "%RE:052F:01:01:AB", "%RE:052F:01:02:AC", "%RE:052F:01:04:AE"
        };

        const SHPsubmenuOptions sharpness_levels[4U] = 
        {
            [0] = SHARPNESSOFF,
            [1] = SHARPEST,
            [2] = SHARP,
            [3] = SOFT
        };

        for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                shp_index = sharpness_levels[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }

    if (profile_index == PROFILE3)
    {
        CONST_CHAR_PTR commands[4U] = 
        {
            "%RE:0557:01:00:AA", "%RE:0557:01:01:AB", "%RE:0557:01:02:AC", "%RE:0557:01:04:AE"
        };

        const SHPsubmenuOptions sharpness_levels[4U] = 
        {
            [0] = SHARPNESSOFF,
            [1] = SHARPEST,
            [2] = SHARP,
            [3] = SOFT
        };

        for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                shp_index = sharpness_levels[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }

    if (profile_index == PROFILE4)
    {
        CONST_CHAR_PTR commands[4U] = 
        {
            "%RE:057F:01:00:AA", "%RE:057F:01:01:AB", "%RE:057F:01:02:AC", "%RE:057F:01:04:AE"
        };

        const SHPsubmenuOptions sharpness_levels[4U] = 
        {
            [0] = SHARPNESSOFF,
            [1] = SHARPEST,
            [2] = SHARP,
            [3] = SOFT
        };

        for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                shp_index = sharpness_levels[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }

    if (profile_index == PROFILE5)
    {
        CONST_CHAR_PTR commands[4U] = 
        {
            "%RE:05A7:01:00:AA", "%RE:05A7:01:01:AB", "%RE:05A7:01:02:AC", "%RE:05A7:01:04:AE"
        };

        const SHPsubmenuOptions sharpness_levels[4U] = 
        {
            [0] = SHARPNESSOFF,
            [1] = SHARPEST,
            [2] = SHARP,
            [3] = SOFT
        };

        for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                shp_index = sharpness_levels[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }
    return;
}

/**
 * @brief Handles saturation level commands based on the currently active profile.
 * @details This inline function examines the incoming data from `buffer_to_receive_via_usart` to detect
 * specific command patterns corresponding to saturation level settings. The function supports two 
 * profiles (PROFILE1 and PROFILE5), each associated with a unique set of commands that adjust 
 * the saturation level of a system. When a command is recognized, the function updates the global 
 * variable `stu_index` to reflect the selected saturation level and sets the `command_detected` flag 
 * to true.
 *
 * - The function uses the `strstr` function to search for specific command strings within the 
 *   `buffer_to_receive_via_usart`, which contain the necessary data to determine the saturation settings.
 *
 * - Each profile has a defined set of commands:
 *   - For `PROFILE1`, commands range from `%RE:050E:01:00:AA` to `%RE:050E:01:FF:55`, 
 *     corresponding to saturation levels from `COLORLEVEL0` to `COLORLEVEL34`.
 *   - For `PROFILE2`, commands range from `%RE:0536:01:00:AA` to `%RE:0536:01:FF:55`, 
 *     also corresponding to saturation levels from `COLORLEVEL0` to `COLORLEVEL34`.
 *   - For `PROFILE3`, commands range from `%RE:055E:01:00:AA` to `%RE:055E:01:FF:55`, 
 *     corresponding to saturation levels from `COLORLEVEL0` to `COLORLEVEL34`.
 *   - For `PROFILE4`, commands range from `%RE:0586:01:00:AA` to `%RE:0586:01:FF:55`, 
 *     also corresponding to saturation levels from `COLORLEVEL0` to `COLORLEVEL34`.
 *   - For `PROFILE5`, commands range from `%RE:05AE:01:00:AA` to `%RE:05AE:01:FF:55`, 
 *     corresponding to saturation levels from `COLORLEVEL0` to `COLORLEVEL34`.
 *
 * - When a command matches the expected pattern for the current profile, the corresponding value is 
 *   assigned to `stu_index`, indicating the new saturation setting.
 *
 * - The `command_detected` flag is set to true whenever a command is successfully matched, enabling 
 *   the system to take appropriate actions based on the updated saturation level.
 *
 * @param[in] None This function operates solely on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `buffer_to_receive_via_usart`, `stu_index`, and 
 *  `command_detected`.
 * @risk The function may not recognize commands if they do not conform to the expected format, which
 *  could lead to unhandled states or unexpected behavior.
 * @req CM_SAT_TELL_BACK_SW: This function receives tell back of Saturation level & operation & sets the parameter.
 */

static inline void saturation_tellback(void)
{
    switch (profile_index)
    {
        case PROFILE1:
        {
            saturation_tellback_profile_one();
            break;
        }
        case PROFILE2:
        {
            saturation_tellback_profile_two();
            break;
        }
        case PROFILE3:
        {
            saturation_tellback_profile_three();
            break;
        }
        case PROFILE4:
        {
            saturation_tellback_profile_four();
            break;
        }
        case PROFILE5:
        {
            saturation_tellback_profile_five();
            break;
        }
        default:
        {
            break;
        }
    }
}

/**
 * @brief Handles enhancement setting commands based on the currently active profile.
 * @details This inline function examines incoming data from `buffer_to_receive_via_usart` to detect
 * specific command patterns corresponding to enhancement operations. The function supports five
 * profiles (PROFILE1 through PROFILE5), each associated with unique commands that modify
 * enhancement levels of a system. When a command is recognized, the function updates the global
 * variable `enh_index` or `enhmode_index` to reflect the selected enhancement setting and sets the
 * `command_detected` flag to true.
 *
 * - The function utilizes the `strstr` function to search for specific command strings within the 
 *   `buffer_to_receive_via_usart`, which contain the necessary data for determining the enhancement settings.
 *
 * - Each profile has a defined set of commands:
 *   - `ENHANCEMENT_OFF_OPERATION` corresponds to disabling the enhancement.
 *   - `ENHANCEMENT_ON_OPERATION` corresponds to enabling the enhancement.
 *   - `ENHANCE_RED` corresponds to enhancing the red channel.
 *   - `ENHANCE_RED_YELLOW` corresponds to enhancing both the red and yellow channels.
 *   - `ENHANCE_YELLOW` corresponds to enhancing the yellow channel.
 *
 * - When a command matches the expected pattern for the current profile, the corresponding value is
 *   assigned to `enh_index` or `enhmode_index`, indicating the new enhancement setting.
 *
 * - The `command_detected` flag is set to true whenever a command is successfully matched, enabling
 *   the system to take appropriate actions based on the updated enhancement level.
 *
 * @param[in] None This function operates solely on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `buffer_to_receive_via_usart`, `enh_index`, `enhmode_index`,
 *  and `command_detected`.
 * @risk The function may not recognize commands if they do not conform to the expected format, which
 *  could lead to unhandled states or unexpected behavior.
 * @req CM_ENH_TELL_BACK_SW: This function receives tell back of enhancement mode & operation & sets the parameter.
 */

static inline void enhancement_tellback(void)
{
    if (profile_index == PROFILE1) 
    {  
        CONST_CHAR_PTR commands_1[2U] = 
        {
            "%RE:0527:01:FF:55", "%RE:0527:01:FB:51"
        };

        const ENHsubmenuOptions enhancement_indices[2U] = 
        {
            [0] = ENHANCEMENT_OFF_OPERATION,
            [1] = ENHANCEMENT_ON_OPERATION
        };
        
        CONST_CHAR_PTR commands_2[3U] = 
        {
            "RE:0511:01:00:AA", "RE:0511:01:01:AB", "RE:0511:01:02:A8"
        };

        const ENHsubmenuSelection enhancement_mode_indices[3U] = 
        {
            [0] = ENHANCE_RED,
            [1] = ENHANCE_RED_YELLOW,
            [2] = ENHANCE_YELLOW
        };
        
        for (size_t i = 0U; i < (sizeof(commands_1) / sizeof(commands_1[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_1[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enh_index = enhancement_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break; 
            }
        }

        for (size_t i = 0U; i < (sizeof(commands_2) / sizeof(commands_2[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_2[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enhmode_index = enhancement_mode_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }  

    if (profile_index == PROFILE2) 
    {  
        CONST_CHAR_PTR commands_1[2U] = 
        {
            "%RE:054F:01:FF:55", "%RE:054F:01:FB:51"
        };

        const ENHsubmenuOptions enhancement_indices[2U] = 
        {
            [0] = ENHANCEMENT_OFF_OPERATION,
            [1] = ENHANCEMENT_ON_OPERATION
        };

        CONST_CHAR_PTR commands_2[3U] = 
        {
            "RE:0539:01:00:AA", "RE:0539:01:01:AB", "RE:0539:01:02:A8"
        };

        const ENHsubmenuSelection enhancement_mode_indices[3U] = 
        {
            [0] = ENHANCE_RED,
            [1] = ENHANCE_RED_YELLOW,
            [2] = ENHANCE_YELLOW
        };
        for (size_t i = 0U; i < (sizeof(commands_1) / sizeof(commands_1[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_1[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enh_index = enhancement_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break; 
            }
        }

        for (size_t i = 0U; i < (sizeof(commands_2) / sizeof(commands_2[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_2[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enhmode_index = enhancement_mode_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }  

    if (profile_index == PROFILE3) 
    {  
        CONST_CHAR_PTR commands_1[2U] = 
        {
            "%RE:0577:01:FF:55", "%RE:0577:01:FB:51"
        };
        
        const ENHsubmenuOptions enhancement_indices[2U] = 
        {
            [0] = ENHANCEMENT_OFF_OPERATION,
            [1] = ENHANCEMENT_ON_OPERATION
        };

        CONST_CHAR_PTR commands_2[3U] = 
        {
            "RE:0561:01:00:AA", "RE:0561:01:01:AB", "RE:0561:01:02:A8"
        };

        const ENHsubmenuSelection enhancement_mode_indices[3U] = 
        {
            [0] = ENHANCE_RED,
            [1] = ENHANCE_RED_YELLOW,
            [2] = ENHANCE_YELLOW
        };

        for (size_t i = 0U; i < (sizeof(commands_1) / sizeof(commands_1[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_1[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enh_index = enhancement_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break; 
            }
        }

        for (size_t i = 0U; i < (sizeof(commands_2) / sizeof(commands_2[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_2[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enhmode_index = enhancement_mode_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    } 

    if (profile_index == PROFILE4) 
    {  
        CONST_CHAR_PTR commands_1[2U] = 
        {
            "%RE:059F:01:FF:55", "%RE:059F:01:FB:51"
        };
         
        const ENHsubmenuOptions enhancement_indices[2U] = 
        {
            [0] = ENHANCEMENT_OFF_OPERATION,
            [1] = ENHANCEMENT_ON_OPERATION
        };


        CONST_CHAR_PTR commands_2[3U] = 
        {
            "RE:0589:01:00:AA", "RE:0589:01:01:AB", "RE:0589:01:02:A8"
        };

        const ENHsubmenuSelection enhancement_mode_indices[3U] = 
        {
            [0] = ENHANCE_RED,
            [1] = ENHANCE_RED_YELLOW,
            [2] = ENHANCE_YELLOW
        };

        for (size_t i = 0U; i < (sizeof(commands_1) / sizeof(commands_1[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_1[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enh_index = enhancement_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break; 
            }
        }

        for (size_t i = 0U; i < (sizeof(commands_2) / sizeof(commands_2[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_2[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enhmode_index = enhancement_mode_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }  

    if (profile_index == PROFILE5) 
    {  
        CONST_CHAR_PTR commands_1[2U] = 
        {
            "%RE:05C7:01:FF:55", "%RE:05C7:01:FB:51"
        };
               
        const ENHsubmenuOptions enhancement_indices[2U] = 
        {
            [0] = ENHANCEMENT_OFF_OPERATION,
            [1] = ENHANCEMENT_ON_OPERATION
        };

        CONST_CHAR_PTR commands_2[3U] = 
        {
            "RE:05B1:01:00:AA", "RE:05B1:01:01:AB", "RE:05B1:01:02:A8"
        };

        const ENHsubmenuSelection enhancement_mode_indices[3U] = 
        {
            [0] = ENHANCE_RED,
            [1] = ENHANCE_RED_YELLOW,
            [2] = ENHANCE_YELLOW
        };
        for (size_t i = 0U; i < (sizeof(commands_1) / sizeof(commands_1[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_1[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enh_index = enhancement_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break; 
            }
        }

        for (size_t i = 0U; i < (sizeof(commands_2) / sizeof(commands_2[0U])); ++i) 
        {
            if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands_2[i]) != checking_null) 
            {
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                enhmode_index = enhancement_mode_indices[i];
                
                /* LDRA_EXCLUDE 151 D
                 <justification start>
                 MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
                 <justification end>
                 Author: Neeraj Gupta
                 Reviewer: Gurpreet kohli
                */
                command_detected = true;
                break;
            }
        }
    }  
    return;
}


/**
 * @brief Logs current camera parameters to flash memory if they differ from previous parameters.
 * @details This inline function captures the current settings of various camera parameters, packs
 * them into a single 32-bit variable (`current_camera_parameters`), and compares this with previously
 * stored parameters (`formal_camera_parameters`). If there is a difference, it triggers a function to
 * write the current parameters into flash memory. This process ensures that any changes to camera 
 * settings are recorded persistently.
 *
 * - The parameters are packed as follows:
 *   - `wb_index`: White balance index (bits 0-0).
 *   - `profile_index`: Profile index (bits 1-3).
 *   - `zoom_index`: Zoom index (bits 4-6).
 *   - `stu_index`: Status index (bits 7-11).
 *   - `enhmode_index`: Enhancement mode index (bits 12-13).
 *   - `enh_index`: Enhancement index (bits 15-16).
 *   - `shp_index`: Sharpness index (bits 17-22).
 *
 * - Each index is shifted into its corresponding position in the `current_camera_parameters` variable
 *   using bitwise operations, ensuring that multiple parameters can coexist within a single 32-bit word.
 *
 * - The function checks if the `current_camera_parameters` differs from the `formal_camera_parameters`.
 *   If a difference is detected, it calls `write_all_parameters_into_flash` to save the current settings 
 *   to flash memory, ensuring data integrity across power cycles.
 *
 * - After logging, the function resets the `formal_camera_parameters` to match the new `current_camera_parameters`
 *   and clears `current_camera_parameters` for the next logging cycle.
 *
 * @param[in] None This function operates solely on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `wb_index`, `profile_index`, `zoom_index`, `stu_index`, 
 *  `enhmode_index`, `enh_index`, and `shp_index`.
 * @risk The function may overwrite previous settings if there is an error in parameter packing or flash writing,
 *  leading to potential data loss.
 * @req UI_DEF_SETT_EEPROM_SW:HMI software shall:
 * -                          Persist the selected preconfigured profile to EEPROM.
 * -                          Store modifications made to any configured profile in EEPROM.
 */

static inline void mcu_flash_camera_logging(void)
{
    static volatile uint32_t current_camera_parameters = 0U;
    static volatile uint32_t formal_camera_parameters = 0U;   

    uint32_t temp_camera_parameters = current_camera_parameters;
    uint32_t temp_formal_parameters = formal_camera_parameters;
   
     /* LDRA_EXCLUDE 123 S
       <justification start>
       MISRA 123 S violation Use of underlying enum representation value is justified here as enum variable has been typecast to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    
    /* LDRA_EXCLUDE 442 S
       <justification start>
       MISRA 442 S violation Signed integral type cast to unsigned is justified here to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    temp_camera_parameters |= ((((uint32_t)wb_index) << shift_wb_index) & mask_wb_index);
    
    /* LDRA_EXCLUDE 123 S
       <justification start>
       MISRA 123 S violation Use of underlying enum representation value is justified here as enum variable has been typecast to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    
    /* LDRA_EXCLUDE 442 S
       <justification start>
       MISRA 442 S violation Signed integral type cast to unsigned is justified here to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    temp_camera_parameters |= ((((uint32_t)profile_index) << shift_profile_index) & mask_profile_index);
    
    /* LDRA_EXCLUDE 123 S
       <justification start>
       MISRA 123 S violation Use of underlying enum representation value is justified here as enum variable has been typecast to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    
    /* LDRA_EXCLUDE 442 S
       <justification start>
       MISRA 442 S violation Signed integral type cast to unsigned is justified here to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    temp_camera_parameters |= ((((uint32_t)zoom_index) << shift_zoom_index) & mask_zoom_index);
    
    /* LDRA_EXCLUDE 123 S
       <justification start>
       MISRA 123 S violation Use of underlying enum representation value is justified here as enum variable has been typecast to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    
    /* LDRA_EXCLUDE 442 S
       <justification start>
       MISRA 442 S violation Signed integral type cast to unsigned is justified here to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    temp_camera_parameters |= ((((uint32_t)stu_index) << shift_stu_index) & mask_stu_index);
    
    /* LDRA_EXCLUDE 123 S
       <justification start>
       MISRA 123 S violation Use of underlying enum representation value is justified here as enum variable has been typecast to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    
    /* LDRA_EXCLUDE 442 S
       <justification start>
       MISRA 442 S violation Signed integral type cast to unsigned is justified here to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    temp_camera_parameters |= ((((uint32_t)enhmode_index) << shift_enhmode_index) & mask_enhmode_index);
    
    /* LDRA_EXCLUDE 123 S
       <justification start>
       MISRA 123 S violation Use of underlying enum representation value is justified here as enum variable has been typecast to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    
    /* LDRA_EXCLUDE 442 S
       <justification start>
       MISRA 442 S violation Signed integral type cast to unsigned is justified here to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    temp_camera_parameters |= ((((uint32_t)enh_index) << shift_enh_index) & mask_enh_index);
    
    /* LDRA_EXCLUDE 123 S
       <justification start>
       MISRA 123 S violation Use of underlying enum representation value is justified here as enum variable has been typecast to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    
    /* LDRA_EXCLUDE 442 S
       <justification start>
       MISRA 442 S violation Signed integral type cast to unsigned is justified here to suit the requirement of logical operation.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    temp_camera_parameters |= ((((uint32_t)shp_index) << shift_shp_index) & mask_shp_index);


    if (temp_camera_parameters != temp_formal_parameters)
    {           
        write_all_parameters_into_flash(temp_camera_parameters);
    }
       
    formal_camera_parameters = temp_camera_parameters;       
    return;   
}


/**
 * @brief Processes white balance status commands received via USART.
 * @details This inline function checks the received data buffer (`buffer_to_receive_via_usart`) for specific
 * commands related to white balance status. Depending on the command detected, it updates the `wb_index`
 * variable to reflect the current white balance state and sets a flag (`command_detected`) to indicate
 * that a command has been processed.
 *
 * - The function looks for the following commands:
 *   - `"OWH:2"`: Indicates that white balance adjustment is in progress.
 *     - Updates `wb_index` to `WBINPROCESS` and sets `command_detected` to true.
 *   - `"OWH:0"`: Indicates that white balance adjustment was successful.
 *     - Updates `wb_index` to `WBGOOD` and sets `command_detected` to true.
 *   - `"OWH:1"`: Indicates that white balance adjustment was unsuccessful.
 *     - Updates `wb_index` to `WBNOTGOOD` and sets `command_detected` to true.
 *
 * - The function uses the `strstr` function to check for the presence of these command strings in the
 *   `buffer_to_receive_via_usart`, allowing it to respond dynamically to incoming data.
 *
 * - The commented-out lines of code (currently disabled) suggest that there was an intention to send
 *   feedback messages via `Serial_UART3Send`, which could be used for debugging or status indication.
 *   These lines can be uncommented if needed.
 *
 * @param[in] None This function does not accept any input parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on the global variable `buffer_to_receive_via_usart` for command input, as well as 
 *  the global variables `command_detected` and `wb_index` for state tracking.
 * @risk The function assumes the integrity of the received data and may misinterpret commands if the 
 *  data format changes or if the buffer contains unexpected values.
 * @req CM_WB_TELL_BACK_SW: This function receives tell back of white balance & sets the parameter.
 */

static inline void white_balance_tellback(void)
{
    CONST_CHAR_PTR states[3U] = {"OWH:2", "OWH:0", "OWH:1"};
    
    const WBsubmenuOptions wb_index_values[3] = 
    {
        [0] = WBINPROCESS,
        [1] = WBGOOD,
        [2] = WBNOTGOOD
    };

    for (size_t i = 0U; i < (sizeof(states) / sizeof(states[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, states[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            wb_index = wb_index_values[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}
/**
 * @brief Processes screen freeze commands received via USART.
 * @details This inline function checks the received data buffer (`buffer_to_receive_via_usart`) for specific
 * commands related to screen freeze status. Depending on the command detected, it sets the `command_detected`
 * flag to true, indicating that a relevant command has been processed.
 *
 * - The function looks for the following commands:
 *   - `"OFZ:0"`: Indicates that the screen should be unfrozen.
 *     - Sets `command_detected` to true. (Feedback message to indicate "SCR UnFREEZE" is currently commented out.)
 *   - `"OFZ:1"`: Indicates that the screen should be frozen.
 *     - Sets `command_detected` to true. (Feedback message to indicate "SCREEN FRZ" is currently commented out.)
 *   - `"OWS"`: Indicates that the white balance operation has completed.
 *     - Sets `command_detected` to true. (Feedback message to indicate "WB Complete" is currently commented out.)
 *
 * - The function uses the `strstr` function to search for these command strings in the 
 *   `buffer_to_receive_via_usart`, allowing it to respond dynamically to incoming commands.
 *
 * - The commented-out lines suggest that there was an intention to send feedback messages via 
 *   `Serial_UART3Send`, which could be useful for debugging or providing status updates. These lines
 *   can be uncommented if needed.
 *
 * @param[in] None This function does not accept any input parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on the global variable `buffer_to_receive_via_usart` for command input, as well as 
 *  the global variable `command_detected` for state tracking.
 * @risk The function assumes the integrity of the received data and may misinterpret commands if the 
 *  data format changes or if the buffer contains unexpected values.
 * @req CM_FRZ_TELL_BACK_SW: This function receives tell back of freeze/unfreeze & sets the parameter.
 */
static inline void screen_freeze_tellback(void)
{
    CONST_CHAR_PTR states[3U] = {"OFZ:0", "OFZ:1", "OWS"};

    for (size_t i = 0U; i < (sizeof(states) / sizeof(states[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, states[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break; 
        }
    }
}

/**
 * @brief Processes surgical profile commands received via USART.
 * @details This inline function checks the received data buffer (`buffer_to_receive_via_usart`) for specific
 * commands that correspond to different surgical profiles. When a matching command is detected, it updates
 * the `profile_index` variable to reflect the active profile and sets the `command_detected` flag to true,
 * indicating that a relevant command has been processed.
 *
 * - The function looks for the following commands:
 *   - `"XSF:1"`: Corresponds to PROFILE 1.
 *     - Updates `profile_index` to `PROFILE1` and sets `command_detected` to true.
 *   - `"XSF:2"`: Corresponds to PROFILE 2.
 *     - Updates `profile_index` to `PROFILE2` and sets `command_detected` to true.
 *   - `"XSF:3"`: Corresponds to PROFILE 3.
 *     - Updates `profile_index` to `PROFILE3` and sets `command_detected` to true.
 *   - `"XSF:4"`: Corresponds to PROFILE 4.
 *     - Updates `profile_index` to `PROFILE4` and sets `command_detected` to true.
 *   - `"XSF:5"`: Corresponds to PROFILE 5.
 *     - Updates `profile_index` to `PROFILE5` and sets `command_detected` to true.
 *
 * - The function utilizes the `strstr` function to search for these profile command strings in the
 *   `buffer_to_receive_via_usart`, allowing it to respond dynamically to incoming commands.
 *
 * - Each command sets the `profile_index` variable, which is likely used elsewhere in the system to configure
 *   behavior based on the active surgical profile.
 *
 * @param[in] None This function does not accept any input parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on the global variable `buffer_to_receive_via_usart` for command input, as well as 
 *  the global variable `profile_index` for profile tracking and `command_detected` for state tracking.
 * @risk The function assumes the integrity of the received data and may misinterpret commands if the 
 *  data format changes or if the buffer contains unexpected values.
 * @req CM_SURG_TELL_BACK_SW: This function receives tell back of surgical profile & sets the parameter.
 */

static inline void surgical_profile_tellback(void)
{
    CONST_CHAR_PTR states[5U] = {"XSF:1", "XSF:2", "XSF:3", "XSF:4", "XSF:5"};
    
    const PROFILEsubmenuOptions profile_index_values[5U] = 
    {
        [0] = PROFILE1,
        [1] = PROFILE2,
        [2] = PROFILE3,
        [3] = PROFILE4,
        [4] = PROFILE5
    };

    for (size_t i = 0U; i < (sizeof(states) / sizeof(states[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, states[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            profile_index = profile_index_values[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}


/**
 * @brief Processes zoom commands received via USART.
 * @details This inline function checks the incoming data buffer (`buffer_to_receive_via_usart`) for specific
 * commands related to zoom options. When a matching command is detected, it updates the `zoom_index` variable
 * to reflect the selected zoom option and sets the `command_detected` flag to true, indicating that a command
 * has been processed.
 *
 * - The function looks for the following zoom command patterns:
 *   - `"OSD:42:00"`: Corresponds to ZOOM_OPTION1.
 *     - Updates `zoom_index` to `ZOOM_OPTION1` and sets `command_detected` to true.
 *   - `"OSD:42:10"`: Corresponds to ZOOM_OPTION1.
 *     - Also updates `zoom_index` to `ZOOM_OPTION1` and sets `command_detected` to true.
 *   - `"OSD:42:15"`: Corresponds to ZOOM_OPTION2.
 *     - Updates `zoom_index` to `ZOOM_OPTION2` and sets `command_detected` to true.
 *   - `"OSD:42:20"`: Corresponds to ZOOM_OPTION3.
 *     - Updates `zoom_index` to `ZOOM_OPTION3` and sets `command_detected` to true.
 *   - `"OSD:42:25"`: Corresponds to ZOOM_OPTION4.
 *     - Updates `zoom_index` to `ZOOM_OPTION4` and sets `command_detected` to true.
 *
 * - The function utilizes the `strstr` function to search for these zoom command strings within the
 *   `buffer_to_receive_via_usart`, enabling it to dynamically respond to incoming zoom commands.
 *
 * - Each command sets the `zoom_index` variable, which is likely used elsewhere in the system to determine the
 *   current zoom level or configuration.
 *
 * @param[in] None This function does not accept any input parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on the global variable `buffer_to_receive_via_usart` for command input, as well as 
 *  the global variable `zoom_index` for zoom level tracking and `command_detected` for state tracking.
 * @risk The function assumes the integrity of the received data and may misinterpret commands if the 
 *  data format changes or if the buffer contains unexpected values.
 * @req CM_ZOOM_TELL_BACK_SW: This function receives tell back of zoom & sets the parameter.   
 */

static inline void zoom_tellback(void)
{
    CONST_CHAR_PTR states[5U] = {"OSD:42:00", "OSD:42:10", "OSD:42:15", "OSD:42:20", "OSD:42:25"};
    
    const ZMsubmenuOptions zoom_index_values[5U] = 
    {
        [0] = ZOOM_OPTION1,
        [1] = ZOOM_OPTION1,
        [2] = ZOOM_OPTION2,
        [3] = ZOOM_OPTION3,
        [4] = ZOOM_OPTION4
    };

    for (size_t i = 0U; i < (sizeof(states) / sizeof(states[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, states[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            zoom_index = zoom_index_values[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}

/**
 * @brief Detects commands received from the light sensor (LS) and processes them.
 * @details This function serves to read data from the light sensor, check for specific commands, and
 *          handle any detected commands. The process includes reading from the MCU flash, invoking a 
 *          light intensity callback, and resetting relevant buffers and indices if a command is detected.
 *
 * Steps performed by the function:
 * 1. **Read from Flash Memory**: Calls `serial_port_read_mcu_flash()` to read any necessary data 
 *    from the flash memory. This may include configuration settings or command data relevant to the LS.
 *
 * 3. **Command Detection**: Checks if the global variable `command_detected` is set to true, indicating
 *    that a command has been processed. If a command is detected:
 *   - Optional Debugging: Original debug lines (commented out) send the contents of the buffer to UART 
 *     for monitoring purposes.
 *   - **Buffer Reset**: Calls `memset(buffer_to_receive_via_ls, 0x0, 100)` to clear the buffer `buffer_to_receive_via_ls`
 *     by setting all 100 bytes to zero, effectively resetting it for the next set of data.
 *   - **Reset Command Flag**: Sets `command_detected` back to false to indicate that the command has been 
 *     handled and is ready for the next command detection cycle.
 *   - **Reset Index**: Resets the `LSindexRec` variable to 0, likely preparing it for future commands 
 *     to ensure that previous command indices do not interfere with new data.
 *   - Optional Menu Scrolling: The commented line scroll_throughMenu() suggests there may be a 
 *     functionality to scroll through a menu based on the command detection.
 *
 * @param[in] None This function does not take any input parameters.
 * @param[out] None No explicit output parameters; it modifies global state variables.
 * @dependency Relies on the global variables `command_detected`, `buffer_to_receive_via_ls`, and `LSindexRec` 
 *  for operation.
 * @risk The function assumes that the command detection logic is correctly handled elsewhere in the code,
 *  and improper handling may lead to missed commands or erroneous buffer states.
 * @req INPUT_TELL_BACK_SW: This function is required to process tell back from LIGHT/NIR source & PC to read back FLASH memory using serial port.
 */

/* LDRA_EXCLUDE 76 D
 <justification start>
 MISRA 76 D violation Procedure is not called or referenced in code analysed is justified here as this procedure gets called via hardware interrupt activation.
 <justification end>
 Author: Neeraj Gupta
 Reviewer: Gurpreet kohli
*/
void detect_ls_command(void)
{
    serial_port_read_mcu_flash();   
    memset(buffer_to_receive_via_ls, 0x0U, LS_BUFFER_SIZE);
    ls_index_rec = initial_ls_index_rec;
    return;
}

/**
 * @brief Detects and processes commands received via the serial interface.
 * @details This function is responsible for handling a variety of commands 
 *          received from a serial interface. It invokes specific callbacks 
 *          for different functionalities, checks for command indicators in 
 *          the received buffer, and manages the state of command detection.
 *
 * Steps performed by the function:
 * 1. **Callback Function Invocations**: Calls multiple functions that handle 
 *    specific command types. These functions are:
 *    - `white_balance_tellback()`: Processes white balance commands.
 *    - `screen_freeze_tellback()`: Handles commands related to screen freezing.
 *    - `surgical_profile_tellback()`: Detects and processes surgical profile commands.
 *    - `zoom_tellback()`: Manages zoom-related commands.
 *    - `saturation_tellback()`: Handles saturation commands (function not shown).
 *    - `enhancement_tellback()`: Processes enhancement commands (function not shown).
 *    - `sharpness_tellback()`: Manages sharpness-related commands (function not shown).
 *    - `factory_reset_tellback()`: Handles factory reset commands (function not shown).
 *
 * 2. **Command Detection**: Checks the received buffer (`buffer_to_receive_via_usart`) for specific command strings:
 *   - If the buffer contains "%WM:OK", it sets the `command_detected` flag to true, indicating successful command reception.
 *   - If the buffer contains "%WM:NG", it also sets the `command_detected` flag to true and includes commented-out debugging code for unknown commands.
 *
 * 3. **Processing Detected Commands**: If `command_detected` is true:
 *   - Calls `mcu_flash_camera_logging()` to log the current camera parameters to flash memory.
 *   - Performs an additional check to see if "%WM:OK" is not present in the buffer, suggesting that an unknown command was detected (with optional debugging output commented out).
 *   - Resets the `buffer_to_receive_via_usart` by zeroing out 100 bytes with `memset`, clearing the buffer for future commands.
 *   - Resets `command_detected` to false, indicating that the current command has been handled.
 *   - Resets `indexRec` to 0, preparing for the next command reception cycle.
 *
 * @param[in] None This function does not take any input parameters.
 * @param[out] None No explicit output parameters; it modifies global state variables.
 * @dependency Relies on the global variables `command_detected`, `buffer_to_receive_via_usart`, and `indexRec` 
 *  for operation. Also depends on various callback functions to process specific command types.
 * @risk The function assumes the command parsing logic in callback functions is correctly implemented.
 *  Failure to do so may lead to missed commands or incorrect states.
 * @req CM_TELL_BACK_SW:This function is required to process & demarcate types of tell back from camera fpga.
 */

/* LDRA_EXCLUDE 76 D
 <justification start>
 MISRA 76 D violation Procedure is not called or referenced in code analysed is justified here as this procedure gets called via hardware interrupt activation.
 <justification end>
 Author: Neeraj Gupta
 Reviewer: Gurpreet kohli
*/
void detect_command_serial_receive(void)
{
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    white_balance_tellback();
    
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    screen_freeze_tellback(); 
    
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    surgical_profile_tellback();
    
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    zoom_tellback();
    
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    saturation_tellback();
    
    /* LDRA_EXCLUDE 151 D
       <justification start>
       MISRA 151 D violation: Data flow anomaly found (DD) is justified because this function is required for correct operation of tellback.
       <justification end>
       Author: Neeraj Gupta
       Reviewer: Gurpreet Kohli
    */
    enhancement_tellback();
    
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    sharpness_tellback();
    
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    factory_reset_tellback(); 
         
    if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart,
               "%WM:OK") != checking_null )   
    {
        /* LDRA_EXCLUDE 151 D
         <justification start>
         MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
         <justification end>
         Author: Neeraj Gupta
         Reviewer: Gurpreet kohli
        */
        command_detected = true;
    }
    if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart,
               "%WM:NG") != checking_null )     
    {
        /* LDRA_EXCLUDE 151 D
         <justification start>
         MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
         <justification end>
         Author: Neeraj Gupta
         Reviewer: Gurpreet kohli
        */
        command_detected = true;
    }

    if (command_detected == true)
    {
        mcu_flash_camera_logging(); 
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, "%WM:OK") == checking_null)
        {
            //Do Nothing...........
        }
        memset(buffer_to_receive_via_usart, 0x0U, USART_BUFFER_SIZE);
        /* LDRA_EXCLUDE 151 D
         <justification start>
         MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
         <justification end>
         Author: Neeraj Gupta
         Reviewer: Gurpreet kohli
        */
        command_detected = false;
        index_rec = initial_index_rec;
    }

    return;

}

/**
 * @brief Processes saturation tellback commands for profile one.
 * @details This function checks the received buffer for specific commands
 *  associated with saturation levels. If a matching command is found, it
 *  updates the student index (stu_index) and sets a command detected flag.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes the existence of the buffer_to_receive_via_usart,
 *  constants COLORLEVEL0 to COLORLEVEL34, and the function strstr.
 * @risk If the buffer does not contain any recognized commands, no action will be taken.
 * @req PS_PROCESS_SATURATION_TELLBACK_PROFILE_ONE: This function manages 
 *  saturation tellback for profile one.
 */

void saturation_tellback_profile_one(void)
{
    CONST_CHAR_PTR commands[35U] = 
    {
        "%RE:050E:01:00:AA", "%RE:050E:01:0F:A5", "%RE:050E:01:1E:B4", "%RE:050E:01:2D:87",
        "%RE:050E:01:37:9D", "%RE:050E:01:41:EB", "%RE:050E:01:4B:E1", "%RE:050E:01:55:FF",
        "%RE:050E:01:5A:F0", "%RE:050E:01:5F:F5", "%RE:050E:01:64:CE", "%RE:050E:01:69:C3",
        "%RE:050E:01:6E:C4", "%RE:050E:01:71:DB", "%RE:050E:01:74:DE", "%RE:050E:01:77:DD",
        "%RE:050E:01:7A:D0", "%RE:050E:01:7D:D7", "%RE:050E:01:80:2A", "%RE:050E:01:83:29",
        "%RE:050E:01:86:2C", "%RE:050E:01:89:23", "%RE:050E:01:8C:26", "%RE:050E:01:91:3B",
        "%RE:050E:01:96:3C", "%RE:050E:01:9B:31", "%RE:050E:01:A0:0A", "%RE:050E:01:A5:0F",
        "%RE:050E:01:AF:05", "%RE:050E:01:B9:13", "%RE:050E:01:C3:69", "%RE:050E:01:D2:78",
        "%RE:050E:01:E1:4B", "%RE:050E:01:F0:5A", "%RE:050E:01:FF:55"
    };

    const STUsubmenuOptions color_levels[35U] = 
    {
        [0] = COLORLEVEL0,
        [1] = COLORLEVEL1,
        [2] = COLORLEVEL2,
        [3] = COLORLEVEL3,
        [4] = COLORLEVEL4,
        [5] = COLORLEVEL5,
        [6] = COLORLEVEL6,
        [7] = COLORLEVEL7,
        [8] = COLORLEVEL8,
        [9] = COLORLEVEL9,
        [10] = COLORLEVEL10,
        [11] = COLORLEVEL11,
        [12] = COLORLEVEL12,
        [13] = COLORLEVEL13,
        [14] = COLORLEVEL14,
        [15] = COLORLEVEL15,
        [16] = COLORLEVEL16,
        [17] = COLORLEVEL17,
        [18] = COLORLEVEL18,
        [19] = COLORLEVEL19,
        [20] = COLORLEVEL20,
        [21] = COLORLEVEL21,
        [22] = COLORLEVEL22,
        [23] = COLORLEVEL23,
        [24] = COLORLEVEL24,
        [25] = COLORLEVEL25,
        [26] = COLORLEVEL26,
        [27] = COLORLEVEL27,
        [28] = COLORLEVEL28,
        [29] = COLORLEVEL29,
        [30] = COLORLEVEL30,
        [31] = COLORLEVEL31,
        [32] = COLORLEVEL32,
        [33] = COLORLEVEL33,
        [34] = COLORLEVEL34
    };

    for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            stu_index = color_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}

/**
 * @brief Processes saturation tellback commands for profile two.
 * @details This function checks the received buffer for specific commands
 *  associated with saturation levels. If a matching command is found, it
 *  updates the student index (stu_index) and sets a command detected flag.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes the existence of the buffer_to_receive_via_usart,
 *  constants COLORLEVEL0 to COLORLEVEL34, and the function strstr.
 * @risk If the buffer does not contain any recognized commands, no action will be taken.
 * @req PS_PROCESS_SATURATION_TELLBACK_PROFILE_TWO: This function manages 
 *  saturation tellback for profile two.
 */


void saturation_tellback_profile_two(void)
{
    CONST_CHAR_PTR commands[35U] = 
    {
        "%RE:0536:01:00:AA", "%RE:0536:01:0F:A5", "%RE:0536:01:1E:B4", "%RE:0536:01:2D:87",
        "%RE:0536:01:37:9D", "%RE:0536:01:41:EB", "%RE:0536:01:4B:E1", "%RE:0536:01:55:FF",
        "%RE:0536:01:5A:F0", "%RE:0536:01:5F:F5", "%RE:0536:01:64:CE", "%RE:0536:01:69:C3",
        "%RE:0536:01:6E:C4", "%RE:0536:01:71:DB", "%RE:0536:01:74:DE", "%RE:0536:01:77:DD",
        "%RE:0536:01:7A:D0", "%RE:0536:01:7D:D7", "%RE:0536:01:80:2A", "%RE:0536:01:83:29",
        "%RE:0536:01:86:2C", "%RE:0536:01:89:23", "%RE:0536:01:8C:26", "%RE:0536:01:91:3B",
        "%RE:0536:01:96:3C", "%RE:0536:01:9B:31", "%RE:0536:01:A0:0A", "%RE:0536:01:A5:0F",
        "%RE:0536:01:AF:05", "%RE:0536:01:B9:13", "%RE:0536:01:C3:69", "%RE:0536:01:D2:78",
        "%RE:0536:01:E1:4B", "%RE:0536:01:F0:5A", "%RE:0536:01:FF:55"
    };

    const STUsubmenuOptions color_levels[35U] = 
    {
        [0] = COLORLEVEL0,
        [1] = COLORLEVEL1,
        [2] = COLORLEVEL2,
        [3] = COLORLEVEL3,
        [4] = COLORLEVEL4,
        [5] = COLORLEVEL5,
        [6] = COLORLEVEL6,
        [7] = COLORLEVEL7,
        [8] = COLORLEVEL8,
        [9] = COLORLEVEL9,
        [10] = COLORLEVEL10,
        [11] = COLORLEVEL11,
        [12] = COLORLEVEL12,
        [13] = COLORLEVEL13,
        [14] = COLORLEVEL14,
        [15] = COLORLEVEL15,
        [16] = COLORLEVEL16,
        [17] = COLORLEVEL17,
        [18] = COLORLEVEL18,
        [19] = COLORLEVEL19,
        [20] = COLORLEVEL20,
        [21] = COLORLEVEL21,
        [22] = COLORLEVEL22,
        [23] = COLORLEVEL23,
        [24] = COLORLEVEL24,
        [25] = COLORLEVEL25,
        [26] = COLORLEVEL26,
        [27] = COLORLEVEL27,
        [28] = COLORLEVEL28,
        [29] = COLORLEVEL29,
        [30] = COLORLEVEL30,
        [31] = COLORLEVEL31,
        [32] = COLORLEVEL32,
        [33] = COLORLEVEL33,
        [34] = COLORLEVEL34
    };

    for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            stu_index = color_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}

/**
 * @brief Processes saturation tellback commands for profile three.
 * @details This function checks the received buffer for specific commands
 *  associated with saturation levels. If a matching command is found, it
 *  updates the student index (stu_index) and sets a command detected flag.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes the existence of the buffer_to_receive_via_usart,
 *  constants COLORLEVEL0 to COLORLEVEL34, and the function strstr.
 * @risk If the buffer does not contain any recognized commands, no action will be taken.
 * @req PS_PROCESS_SATURATION_TELLBACK_PROFILE_THREE: This function manages 
 *  saturation tellback for profile three.
 */

void saturation_tellback_profile_three(void)
{
    CONST_CHAR_PTR commands[35U] = 
    {
        "%RE:055E:01:00:AA", "%RE:055E:01:0F:A5", "%RE:055E:01:1E:B4", "%RE:055E:01:2D:87",
        "%RE:055E:01:37:9D", "%RE:055E:01:41:EB", "%RE:055E:01:4B:E1", "%RE:055E:01:55:FF",
        "%RE:055E:01:5A:F0", "%RE:055E:01:5F:F5", "%RE:055E:01:64:CE", "%RE:055E:01:69:C3",
        "%RE:055E:01:6E:C4", "%RE:055E:01:71:DB", "%RE:055E:01:74:DE", "%RE:055E:01:77:DD",
        "%RE:055E:01:7A:D0", "%RE:055E:01:7D:D7", "%RE:055E:01:80:2A", "%RE:055E:01:83:29",
        "%RE:055E:01:86:2C", "%RE:055E:01:89:23", "%RE:055E:01:8C:26", "%RE:055E:01:91:3B",
        "%RE:055E:01:96:3C", "%RE:055E:01:9B:31", "%RE:055E:01:A0:0A", "%RE:055E:01:A5:0F",
        "%RE:055E:01:AF:05", "%RE:055E:01:B9:13", "%RE:055E:01:C3:69", "%RE:055E:01:D2:78",
        "%RE:055E:01:E1:4B", "%RE:055E:01:F0:5A", "%RE:055E:01:FF:55"
    };

    const STUsubmenuOptions color_levels[35U] = 
    {
        [0] = COLORLEVEL0,
        [1] = COLORLEVEL1,
        [2] = COLORLEVEL2,
        [3] = COLORLEVEL3,
        [4] = COLORLEVEL4,
        [5] = COLORLEVEL5,
        [6] = COLORLEVEL6,
        [7] = COLORLEVEL7,
        [8] = COLORLEVEL8,
        [9] = COLORLEVEL9,
        [10] = COLORLEVEL10,
        [11] = COLORLEVEL11,
        [12] = COLORLEVEL12,
        [13] = COLORLEVEL13,
        [14] = COLORLEVEL14,
        [15] = COLORLEVEL15,
        [16] = COLORLEVEL16,
        [17] = COLORLEVEL17,
        [18] = COLORLEVEL18,
        [19] = COLORLEVEL19,
        [20] = COLORLEVEL20,
        [21] = COLORLEVEL21,
        [22] = COLORLEVEL22,
        [23] = COLORLEVEL23,
        [24] = COLORLEVEL24,
        [25] = COLORLEVEL25,
        [26] = COLORLEVEL26,
        [27] = COLORLEVEL27,
        [28] = COLORLEVEL28,
        [29] = COLORLEVEL29,
        [30] = COLORLEVEL30,
        [31] = COLORLEVEL31,
        [32] = COLORLEVEL32,
        [33] = COLORLEVEL33,
        [34] = COLORLEVEL34
    };

    for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            stu_index = color_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}

/**
 * @brief Processes saturation tellback commands for profile four.
 * @details This function checks the received buffer for specific commands
 *  associated with saturation levels. If a matching command is found, it
 *  updates the student index (stu_index) and sets a command detected flag.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes the existence of the buffer_to_receive_via_usart,
 *  constants COLORLEVEL0 to COLORLEVEL34, and the function strstr.
 * @risk If the buffer does not contain any recognized commands, no action will be taken.
 * @req PS_PROCESS_SATURATION_TELLBACK_PROFILE_FOUR: This function manages 
 *  saturation tellback for profile four.
 */

void saturation_tellback_profile_four(void)
{
    CONST_CHAR_PTR commands[35U] = 
    {
        "%RE:0586:01:00:AA", "%RE:0586:01:0F:A5", "%RE:0586:01:1E:B4", "%RE:0586:01:2D:87",
        "%RE:0586:01:37:9D", "%RE:0586:01:41:EB", "%RE:0586:01:4B:E1", "%RE:0586:01:55:FF",
        "%RE:0586:01:5A:F0", "%RE:0586:01:5F:F5", "%RE:0586:01:64:CE", "%RE:0586:01:69:C3",
        "%RE:0586:01:6E:C4", "%RE:0586:01:71:DB", "%RE:0586:01:74:DE", "%RE:0586:01:77:DD",
        "%RE:0586:01:7A:D0", "%RE:0586:01:7D:D7", "%RE:0586:01:80:2A", "%RE:0586:01:83:29",
        "%RE:0586:01:86:2C", "%RE:0586:01:89:23", "%RE:0586:01:8C:26", "%RE:0586:01:91:3B",
        "%RE:0586:01:96:3C", "%RE:0586:01:9B:31", "%RE:0586:01:A0:0A", "%RE:0586:01:A5:0F",
        "%RE:0586:01:AF:05", "%RE:0586:01:B9:13", "%RE:0586:01:C3:69", "%RE:0586:01:D2:78",
        "%RE:0586:01:E1:4B", "%RE:0586:01:F0:5A", "%RE:0586:01:FF:55"
    };

    const STUsubmenuOptions color_levels[35U] = 
    {
        [0] = COLORLEVEL0,
        [1] = COLORLEVEL1,
        [2] = COLORLEVEL2,
        [3] = COLORLEVEL3,
        [4] = COLORLEVEL4,
        [5] = COLORLEVEL5,
        [6] = COLORLEVEL6,
        [7] = COLORLEVEL7,
        [8] = COLORLEVEL8,
        [9] = COLORLEVEL9,
        [10] = COLORLEVEL10,
        [11] = COLORLEVEL11,
        [12] = COLORLEVEL12,
        [13] = COLORLEVEL13,
        [14] = COLORLEVEL14,
        [15] = COLORLEVEL15,
        [16] = COLORLEVEL16,
        [17] = COLORLEVEL17,
        [18] = COLORLEVEL18,
        [19] = COLORLEVEL19,
        [20] = COLORLEVEL20,
        [21] = COLORLEVEL21,
        [22] = COLORLEVEL22,
        [23] = COLORLEVEL23,
        [24] = COLORLEVEL24,
        [25] = COLORLEVEL25,
        [26] = COLORLEVEL26,
        [27] = COLORLEVEL27,
        [28] = COLORLEVEL28,
        [29] = COLORLEVEL29,
        [30] = COLORLEVEL30,
        [31] = COLORLEVEL31,
        [32] = COLORLEVEL32,
        [33] = COLORLEVEL33,
        [34] = COLORLEVEL34
    };

    for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            stu_index = color_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}

/**
 * @brief Processes saturation tellback commands for profile five.
 * @details This function checks the received buffer for specific commands
 *  associated with saturation levels. If a matching command is found, it
 *  updates the student index (stu_index) and sets a command detected flag.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes the existence of the buffer_to_receive_via_usart,
 *  constants COLORLEVEL0 to COLORLEVEL34, and the function strstr.
 * @risk If the buffer does not contain any recognized commands, no action will be taken.
 * @req PS_PROCESS_SATURATION_TELLBACK_PROFILE_FIVE: This function manages 
 *  saturation tellback for profile five.
 */

void saturation_tellback_profile_five(void)
{
    CONST_CHAR_PTR commands[35U] = 
    {
        "%RE:05AE:01:00:AA", "%RE:05AE:01:0F:A5", "%RE:05AE:01:1E:B4", "%RE:05AE:01:2D:87",
        "%RE:05AE:01:37:9D", "%RE:05AE:01:41:EB", "%RE:05AE:01:4B:E1", "%RE:05AE:01:55:FF",
        "%RE:05AE:01:5A:F0", "%RE:05AE:01:5F:F5", "%RE:05AE:01:64:CE", "%RE:05AE:01:69:C3",
        "%RE:05AE:01:6E:C4", "%RE:05AE:01:71:DB", "%RE:05AE:01:74:DE", "%RE:05AE:01:77:DD",
        "%RE:05AE:01:7A:D0", "%RE:05AE:01:7D:D7", "%RE:05AE:01:80:2A", "%RE:05AE:01:83:29",
        "%RE:05AE:01:86:2C", "%RE:05AE:01:89:23", "%RE:05AE:01:8C:26", "%RE:05AE:01:91:3B",
        "%RE:05AE:01:96:3C", "%RE:05AE:01:9B:31", "%RE:05AE:01:A0:0A", "%RE:05AE:01:A5:0F",
        "%RE:05AE:01:AF:05", "%RE:05AE:01:B9:13", "%RE:05AE:01:C3:69", "%RE:05AE:01:D2:78",
        "%RE:05AE:01:E1:4B", "%RE:05AE:01:F0:5A", "%RE:05AE:01:FF:55"
    };

    const STUsubmenuOptions color_levels[35U] = 
    {
        [0] = COLORLEVEL0,
        [1] = COLORLEVEL1,
        [2] = COLORLEVEL2,
        [3] = COLORLEVEL3,
        [4] = COLORLEVEL4,
        [5] = COLORLEVEL5,
        [6] = COLORLEVEL6,
        [7] = COLORLEVEL7,
        [8] = COLORLEVEL8,
        [9] = COLORLEVEL9,
        [10] = COLORLEVEL10,
        [11] = COLORLEVEL11,
        [12] = COLORLEVEL12,
        [13] = COLORLEVEL13,
        [14] = COLORLEVEL14,
        [15] = COLORLEVEL15,
        [16] = COLORLEVEL16,
        [17] = COLORLEVEL17,
        [18] = COLORLEVEL18,
        [19] = COLORLEVEL19,
        [20] = COLORLEVEL20,
        [21] = COLORLEVEL21,
        [22] = COLORLEVEL22,
        [23] = COLORLEVEL23,
        [24] = COLORLEVEL24,
        [25] = COLORLEVEL25,
        [26] = COLORLEVEL26,
        [27] = COLORLEVEL27,
        [28] = COLORLEVEL28,
        [29] = COLORLEVEL29,
        [30] = COLORLEVEL30,
        [31] = COLORLEVEL31,
        [32] = COLORLEVEL32,
        [33] = COLORLEVEL33,
        [34] = COLORLEVEL34
    };

    for (size_t i = 0U; i < (sizeof(commands) / sizeof(commands[0U])); ++i) 
    {
        if (strstr((CONST_CHAR_PTR)buffer_to_receive_via_usart, commands[i]) != checking_null) 
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            stu_index = color_levels[i];
            
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this variable is required for correct operation of tellback.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            command_detected = true;
            break;
        }
    }
}

