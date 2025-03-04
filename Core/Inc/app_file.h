/* USER CODE BEGIN Header */
/** 
 * @file    APP_file.h
 * @brief   This file defines the functions necessary for initializing the application.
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
#ifndef APP_H__
#define APP_H__

/** @defgroup application Application Layer 
 *  This is the application layer group responsible for functions related to applications.
 *  @{
 */


/* Includes ------------------------------------------------------------------*/


/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/* USER CODE BEGIN Prototypes */
void handle_button(void);
void app_run(void);
void feed_camera_status(void);
static inline void update_screen_use_timer(void);
/* USER CODE END Prototypes */


#endif

