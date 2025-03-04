/* USER CODE BEGIN Header */
/** 
 * @file    fmc.h
 * @brief   This file provides code for the configuration of the FMC peripheral.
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
#ifndef __FMC_H
#define __FMC_H
/** 
 * @defgroup fmc FMC Initialization
 * This group manages the initialization of the FMC output Controller for 3.2 inch TFT onboard camera ccu,
 * enabling output of camera menu functions on 3.2 inch TFT for the user interface.
 * 
 * The primary functions within this group handle the initialization required FMC core & GPIO pins for the FMC controller. 
 *
 * The group ensures accurate initialization of GPIO pins for FMC
 * allowing for effective interaction within the graphical user interface on TFT inside camera ccu. 
 * It also manages communication of the TFT connected on FMC, 
 * ensuring reliable effect for button press events to shown on TFT.
 *
 * The key functions in this group include:
 *  -`MX_FMC_Init()`: 
 *  - Enables the clock for FMC. 
 *  - This function enables the following parts of FMC core:
 *  - It selects NOR SRAM inside FMC as extended device    
 *  - It selects BANK4 inside NORSRAM of FMC
 *  - It selects DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE 
 *  - It selects MemoryType = FMC_MEMORY_TYPE_SRAM 
 *  - It selects MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16 
 *  - It selects BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE 
 *  - It selects WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW 
 *  - It selects WrapMode = FMC_WRAP_MODE_DISABLE
 *  - It selects WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS
 *  - It selects WriteOperation = FMC_WRITE_OPERATION_ENABLE
 *  - It selects WaitSignal = FMC_WAIT_SIGNAL_DISABLE
 *  - It selects ExtendedMode = FMC_EXTENDED_MODE_DISABLE
 *  - It selects AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE
 *  - It selects WriteBurst = FMC_WRITE_BURST_DISABLE 
 *  - It selects ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY
 *  - It selects PageSize = FMC_PAGE_SIZE_NONE     
 *  - It configures AddressSetupTime = 2 
 *  - It configures AddressHoldTime = 3
 *  - It configures DataSetupTime = 15
 *  - It configures BusTurnAroundDuration = 15
 *  - It configures CLKDivision = 16
 *  - It configures DataLatency = 17
 *  - It selects AccessMode = FMC_ACCESS_MODE_A
 *  -`HAL_FMC_MspInit()`:
 *  - Enables the clock for GPIO required for FMC.
 *  - INTIALIZE THE GPIO AS Alternate function for FMC, No pull up, very high speed
 * @{ 
 */
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern SRAM_HandleTypeDef hsram4;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_FMC_Init(void);
void HAL_SRAM_MspInit(SRAM_HandleTypeDef* hsram);
void HAL_SRAM_MspDeInit(SRAM_HandleTypeDef* hsram);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__FMC_H */

/** @} */ // end of input
/** @} */ // end of Physical
