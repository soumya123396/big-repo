/* USER CODE BEGIN Header */
/** 
 * @file    gpio.h
 * @brief   This file declaration for GPIO initialization functions
 * @author  UnivLabs/NEERAJ GUPTA
 * 
 * @attention
 * COPYRIGHT NOTICE: (c) 2024, UnivLabs Pvt. Ltd. All rights reserved.
 * This software is confidential and proprietary information of UnivLabs Pvt. Ltd.
 * and its suppliers. Use, disclosure, or reproduction is prohibited without
 * the prior express written permission of UnivLabs Pvt. Ltd.
 *
 */
 
/** 
 * @ingroup Physical Physical Layer 
 * @addtogroup input Physical Layer
 * @{
 */ 
 
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GPIO_H__
#define __GPIO_H__

/** 
 * @defgroup gpio input GPIO Initialization
 * This group manages the initialization of the input GPIO Controller,
 * enabling input capturing for the user interface.
 * 
 * The primary functions within this group handle the initialization required GPIO pins for the GPIO controller. 
 *
 * The group ensures accurate initialization of GPIO pins for camera head & ccu
 * allowing for effective interaction within the graphical user interface. 
 * It also manages communication modes of the GPIO pins, 
 * ensuring reliable data exchange for button press events.
 *
 * The key functions in this group include:
 *  -`MX_GPIO_Init()`:This function enables the following parts of GPIO core:
 *  -                 Required GPIO Ports Clock 
 *  -                 Initialize GPIO pins as interrupt based inputs
 *  -                 Initialize all GPIO pins for camera head on rising edge trigger. 
 *  -                 Initialize all GPIO pins for camera head on pull down mode.
 *  -                 Initialize all GPIO pins for camera ccu on falling edge trigger. 
 *  -                 Initialize all GPIO pins for camera ccu on pull up mode.
 *  -                 Initialize NVIC for EXTI0,EXTI1,EXTI2,EXTI3,EXTI4,EXTI5 to 9,EXTI10 to 15 IRQ handler.
 * 
 * @{
 */
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

/** @} */ // end of input
/** @} */ // end of Physical
