/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

#include "stm32f4xx_ll_rcc.h"
#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_system.h"
#include "stm32f4xx_ll_exti.h"
#include "stm32f4xx_ll_cortex.h"
#include "stm32f4xx_ll_utils.h"
#include "stm32f4xx_ll_pwr.h"
#include "stm32f4xx_ll_dma.h"
#include "stm32f4xx_ll_tim.h"
#include "stm32f4xx_ll_usart.h"
#include "stm32f4xx_ll_gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
/* Pin Definitions */
#define CSW1_Pin              LL_GPIO_PIN_3
#define CSW1_GPIO_Port        GPIOE
#define CSW1_EXTI_IRQn        EXTI3_IRQn

#define CSW2_Pin              LL_GPIO_PIN_13
#define CSW2_GPIO_Port        GPIOC
#define CSW2_EXTI_IRQn        EXTI15_10_IRQn

#define CSW3_Pin              LL_GPIO_PIN_2
#define CSW3_GPIO_Port        GPIOF
#define CSW3_EXTI_IRQn        EXTI2_IRQn

#define CSW4_Pin              LL_GPIO_PIN_7
#define CSW4_GPIO_Port        GPIOF
#define CSW4_EXTI_IRQn        EXTI9_5_IRQn

#define LS_Tx_Pin             LL_GPIO_PIN_2
#define LS_Tx_GPIO_Port       GPIOA

#define LS_Rx_Pin             LL_GPIO_PIN_3
#define LS_Rx_GPIO_Port       GPIOA

#define SW1_Pin               LL_GPIO_PIN_4
#define SW1_GPIO_Port         GPIOC
#define SW1_EXTI_IRQn         EXTI4_IRQn

#define SW2_Pin               LL_GPIO_PIN_5
#define SW2_GPIO_Port         GPIOC
#define SW2_EXTI_IRQn         EXTI9_5_IRQn

#define SW3_Pin               LL_GPIO_PIN_0
#define SW3_GPIO_Port         GPIOB
#define SW3_EXTI_IRQn         EXTI0_IRQn

#define SW4_Pin               LL_GPIO_PIN_1
#define SW4_GPIO_Port         GPIOB
#define SW4_EXTI_IRQn         EXTI1_IRQn

#define SW5_Pin               LL_GPIO_PIN_11
#define SW5_GPIO_Port         GPIOF
#define SW5_EXTI_IRQn         EXTI15_10_IRQn

#define SW6_Pin               LL_GPIO_PIN_12
#define SW6_GPIO_Port         GPIOF
#define SW6_EXTI_IRQn         EXTI15_10_IRQn

#define TimerLED_Pin          LL_GPIO_PIN_14
#define TimerLED_GPIO_Port    GPIOB

#define TogglePin_Pin         LL_GPIO_PIN_10
#define TogglePin_GPIO_Port   GPIOG

/* User Button Definitions */
/* Comments added for clarity as per BARR-C */
#define DEVICE_ARROW_UP_BUTTON    1U   /* Up button for the device */
#define DEVICE_MENU_BUTTON        2U   /* Menu button for the device */
#define DEVICE_ARROW_DOWN_BUTTON  3U   /* Down button for the device */
#define DEVICE_AWB_BUTTON         4U   /* Auto white balance button */
#define DEVICE_REC_BUTTON         5U   /* Record button */
#define DEVICE_ENH_BUTTON         6U   /* Enhancement button */

/* Camera Button Definitions */
/* Added comments for clarity as per BARR-C */
#define CAMERA_ARROW_UP_BUTTON    10U  /* Up button for the camera */
#define CAMERA_SELECT_BUTTON      11U  /* Select button for the camera */
#define CAMERA_ARROW_DOWN_BUTTON  12U  /* Down button for the camera */
#define CAMERA_MENU_BUTTON        13U  /* Menu button for the camera */

extern unsigned char
Button_flag;  /* Global variable, extern keyword used to declare external linkage */


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
