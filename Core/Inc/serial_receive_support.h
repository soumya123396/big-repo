/* USER CODE BEGIN Header */
/** 
 * @file    serial_receive_support.h
 * @brief   This file defines the functions declarations for serial_receive_support.c.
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

#ifndef SERIAL_RECEIVE_SUPPORT_H__
#define SERIAL_RECEIVE_SUPPORT_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stddef.h>
#include <stdint.h>

/* USER CODE BEGIN Includes */

/** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */

/** 
 * @defgroup serial_receive serial receive tell back functions
 * This group manages various serial receive functions from camera ccu.
 * 
 * The primary functions within this group handle tell back from camera FPGA, 
 * These functions are responsible for:
 *    - `white_balance_tellback()`:- Processes tell back of white balance commands.
 *    - `screen_freeze_tellback()`:- Handles tell back of screen freezing.
 *    - `surgical_profile_tellback()`:- Detects tell back of surgical profile commands.
 *    - `zoom_tellback()`:- Manages tell back of zoom-related commands.
 *    - `Saturation_tellback()`:- Handles tell back of saturation commands .
 *    - `Enhancement_tellback()`:- Processes tell back of enhancement commands.
 *    - `Sharpness_tellback()`:- Manages tell back of sharpness-related commands.
 *    - `Factory_Reset_tellback()`:- Handles tell back of factory reset commands.
 *    - `MCU_FLASH_CAMERA_LOGGING()`:- to log the current camera parameters to flash memory.
 *    - `detectCommand_SerialReceive()`: Detects and processes commands received via the serial interface from camera FPGA 
 *    -  This function calls all above functions to demarcate the type of tell back received from camera FPGA
 *    - `SERIAL_PORT_READ_MCU_FLASH()`:Reads a byte of data from the MCU's flash memory based on a command received over a serial port.
 *    - `LIGHT_INTENSITY_TELLBACK()`: Adjusts the LED intensity based on received commands from a serial buffer.
 *    - `detectLS_Command()`: Detects commands received from the light source and serial port in PC to read back from flash memory.
 * @{
 */





#define SIZE_T_LENGTH_4 ((size_t)4U) 
#define SIZE_T_LENGTH_3 ((size_t)3U) 
#define SIZE_T_LENGTH_5 ((size_t)5U)

typedef char CHAR;
typedef CHAR * CHAR_PTR;
typedef const CHAR* CONST_CHAR_PTR;

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */


/* USER CODE BEGIN Prototypes */

void detect_ls_command(void);
void detect_command_serial_receive(void);
///////////////ADDED 24.10.2024////////////////////
void saturation_tellback_profile_one(void);
void saturation_tellback_profile_two(void);
void saturation_tellback_profile_three(void);
void saturation_tellback_profile_four(void);
void saturation_tellback_profile_five(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*SERIAL_RECEIVE_SUPPORT_H__ */


