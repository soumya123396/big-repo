/* USER CODE BEGIN Header */
/** 
 * @file   usart.h
 * @brief  This header file contains all the function prototypes for usart.c
 * @author UnivLabs/NEERAJ GUPTA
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
#ifndef __USART_H__
#define __USART_H__

/** 
 * @defgroup usart USART Initialization
 * This group manages the initialization of the USART Controller,
 * enabling I/O for the communication with camera FPGA.
 * 
 * The primary functions within this group handle the initialization required GPIO pins for the USART controller. 
 *
 * The group ensures accurate initialization of GPIO pins for USART required for camera head & ccu
 * allowing for effective interaction directional with camera FPGA. 
 * It also manages communication modes of the USART pins, 
 * ensuring reliable data exchange with camera FPGA on button press events.
 *
 * The key functions in this group include:
 *  -`MX_UART5_Init()`: This UART5 is required for camera FPGA 
 *  -                   This function enables the following parts of UART5 core:
 *  -                   Required GPIO Ports & UART5 Clock 
 *  -                   Initialize GPIO pins required for UART5
 *  -                   Configure NVIC for UART5 IRQ handler for reception 
 *  -                   BaudRate = 19200 
 *  -                   DataWidth = USART DATAWIDTH 9B
 *  -                   StopBits =  USART STOPBITS 1
 *  -                   Parity = USART PARITY EVEN
 *  -                   TransferDirection = USART DIRECTION TX & RX
 *  -                   HardwareFlowControl = USART HWCONTROL NONE
 *  -                   OverSampling = USART OVERSAMPLING 16
 *  -                   UART5 mode : ConfigAsyncMode
 *  -                   UART5 core: ENABLE 
 *  -                   UART5 interrupt enable:RXNE
 *  -`MX_USART2_UART_Init()`: This USART2 is required for Logging & external control of NIR source 
 *  -                   This function enables the following parts of USART2 core:
 *  -                   Required GPIO Ports & USART2 Clock 
 *  -                   Configure NVIC for USART2 IRQ handler for reception
 *  -                   Initialize GPIO pins required for USART2
 *  -                   BaudRate = 115200 
 *  -                   DataWidth = USART DATAWIDTH 8B
 *  -                   StopBits =  USART STOPBITS 1
 *  -                   Parity = USART PARITY NONE
 *  -                   TransferDirection = USART DIRECTION TX & RX
 *  -                   HardwareFlowControl = USART HWCONTROL NONE
 *  -                   OverSampling = USART OVERSAMPLING 16
 *  -                   USART2 mode : ConfigAsyncMode
 *  -                   USART2 core: ENABLE 
 *  -                   USART2 interrupt enable:RXNE 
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

void MX_UART5_Init(void);
void MX_USART2_UART_Init(void);


/* USER CODE BEGIN Prototypes */
void USART2_TX(const unsigned char ch);
void Serial_CameraSend(const char* string);
void Serial_UART2Send(const char* string);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

