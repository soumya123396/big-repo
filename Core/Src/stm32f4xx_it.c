/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @brief   Interrupt Service Routines for button handler & usart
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

/** 
 * @ingroup Physical Physical Layer 
 * @addtogroup input Physical Layer
 * @{
 */

/* Includes ------------------------------------------------------------------*/
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "tim.h"
#include "serial_receive_support.h"
#include "print_on_screen_support.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */
/** 
 * @defgroup uart low level UART Controller
 * This group manages the functionality of the input capture of UART from camera FPGA,
 * enabling tell back from camera FPGA to reflected on USER interface.
 * 
 * The primary functions within this group handle the predefined sentence received on UART5 and 
 * retrieval of inputs from the GPIO controller. These functions are responsible for:
 *  - Obtaining the interrupt in case a button press event from camera head & ccu.
 *
 * The group ensures accurate detection of inputs from camera head & ccu and command retrieval,
 * allowing for effective interaction within the graphical user interface. 
 * It also manages communication with the GPIO pins, 
 * ensuring reliable data exchange for button press events along with tell back from camera ccu.
 *
 * The key functions in this group include:
 *  - `EXTI0_IRQHandler()`: Handles the interrupt from the 'ARROW DOWN' button on the camera CCU device. 
 *  - `EXTI1_IRQHandler()`: Handles the interrupt from the 'AWB' button on the camera CCU device.
 *  - `EXTI2_IRQHandler()`: Handles the interrupt from the 'ARROW DOWN' button input on the camera head. 
 *  - `EXTI3_IRQHandler()`: Handles the interrupt from the 'ARROW UP' button input on the camera head.
 *  - `EXTI4_IRQHandler()`: Handles the interrupt from the 'ARROW UP' button on the camera CCU device.
 *  - `EXTI9_5_IRQHandler()`:Handles the interrupt from the 'MENU' button on the camera CCU device & camera head.
 *  - `EXTI15_10_IRQHandler()`: Handles the interrupt from the 'REC' & 'ENH' button on the camera CCU device & 'SELECT' button on the camera head
 *  - `UART5_IRQHandler()`:Handles the interrupt from the camera FPGA & captures the tellback from camera FPGA.
 *  - `USART2_IRQHandler()`: Handles the interrupt from the Light source & NIR & captures the tellback from Light source & NIR.
 *
 * @{
 */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

unsigned char Button_flag;

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/

/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
    /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

    /* USER CODE END NonMaskableInt_IRQn 0 */
    /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
    while (1)
    {
    }
    /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
    /* USER CODE BEGIN HardFault_IRQn 0 */

    /* USER CODE END HardFault_IRQn 0 */
    while (1)
    {
        /* USER CODE BEGIN W1_HardFault_IRQn 0 */
        /* USER CODE END W1_HardFault_IRQn 0 */
    }
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
    /* USER CODE BEGIN MemoryManagement_IRQn 0 */

    /* USER CODE END MemoryManagement_IRQn 0 */
    while (1)
    {
        /* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */
        /* USER CODE END W1_MemoryManagement_IRQn 0 */
    }
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
    /* USER CODE BEGIN BusFault_IRQn 0 */

    /* USER CODE END BusFault_IRQn 0 */
    while (1)
    {
        /* USER CODE BEGIN W1_BusFault_IRQn 0 */
        /* USER CODE END W1_BusFault_IRQn 0 */
    }
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
    /* USER CODE BEGIN UsageFault_IRQn 0 */

    /* USER CODE END UsageFault_IRQn 0 */
    while (1)
    {
        /* USER CODE BEGIN W1_UsageFault_IRQn 0 */
        /* USER CODE END W1_UsageFault_IRQn 0 */
    }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
    /* USER CODE BEGIN SVCall_IRQn 0 */

    /* USER CODE END SVCall_IRQn 0 */
    /* USER CODE BEGIN SVCall_IRQn 1 */

    /* USER CODE END SVCall_IRQn 1 */
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
    /* USER CODE BEGIN DebugMonitor_IRQn 0 */

    /* USER CODE END DebugMonitor_IRQn 0 */
    /* USER CODE BEGIN DebugMonitor_IRQn 1 */

    /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
    /* USER CODE BEGIN PendSV_IRQn 0 */

    /* USER CODE END PendSV_IRQn 0 */
    /* USER CODE BEGIN PendSV_IRQn 1 */

    /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
    /* USER CODE BEGIN SysTick_IRQn 0 */

    /* USER CODE END SysTick_IRQn 0 */
    HAL_IncTick();
    /* USER CODE BEGIN SysTick_IRQn 1 */

    /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles EXTI line0 interrupt.
  */
void EXTI0_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI0_IRQn 0 */

    /* USER CODE END EXTI0_IRQn 0 */
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_0) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_0);
        /* USER CODE BEGIN LL_EXTI_LINE_0 */
        //HAL_GPIO_EXTI_Callback(SW3_Pin);
        Button_flag = DEVICE_ARROW_DOWN_BUTTON;
        /* USER CODE END LL_EXTI_LINE_0 */
    }
    /* USER CODE BEGIN EXTI0_IRQn 1 */

    /* USER CODE END EXTI0_IRQn 1 */
}

/**
  * @brief This function handles EXTI line1 interrupt.
  */
void EXTI1_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI1_IRQn 0 */

    /* USER CODE END EXTI1_IRQn 0 */
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_1) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_1);
        /* USER CODE BEGIN LL_EXTI_LINE_1 */
        //HAL_GPIO_EXTI_Callback(SW4_Pin);
        Button_flag = DEVICE_AWB_BUTTON;
        /* USER CODE END LL_EXTI_LINE_1 */
    }
    /* USER CODE BEGIN EXTI1_IRQn 1 */

    /* USER CODE END EXTI1_IRQn 1 */
}

/**
  * @brief This function handles EXTI line2 interrupt.
  */
void EXTI2_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI2_IRQn 0 */

    /* USER CODE END EXTI2_IRQn 0 */
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_2) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_2);
        /* USER CODE BEGIN LL_EXTI_LINE_2 */
        //HAL_GPIO_EXTI_Callback(CSW3_Pin);
        Button_flag = CAMERA_ARROW_DOWN_BUTTON;
        /* USER CODE END LL_EXTI_LINE_2 */
    }
    /* USER CODE BEGIN EXTI2_IRQn 1 */

    /* USER CODE END EXTI2_IRQn 1 */
}

/**
  * @brief This function handles EXTI line3 interrupt.
  */
void EXTI3_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI3_IRQn 0 */

    /* USER CODE END EXTI3_IRQn 0 */
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_3) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_3);
        /* USER CODE BEGIN LL_EXTI_LINE_3 */
        //HAL_GPIO_EXTI_Callback(CSW1_Pin);
        Button_flag = CAMERA_ARROW_UP_BUTTON;



        /* USER CODE END LL_EXTI_LINE_3 */
    }
    /* USER CODE BEGIN EXTI3_IRQn 1 */

    /* USER CODE END EXTI3_IRQn 1 */
}

/**
  * @brief This function handles EXTI line4 interrupt.
  */
void EXTI4_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI4_IRQn 0 */

    /* USER CODE END EXTI4_IRQn 0 */
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_4) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_4);
        /* USER CODE BEGIN LL_EXTI_LINE_4 */
        //HAL_GPIO_EXTI_Callback(SW1_Pin);
        Button_flag = DEVICE_ARROW_UP_BUTTON;
        /* USER CODE END LL_EXTI_LINE_4 */
    }
    /* USER CODE BEGIN EXTI4_IRQn 1 */

    /* USER CODE END EXTI4_IRQn 1 */
}

/**
  * @brief This function handles EXTI line[9:5] interrupts.
  */
void EXTI9_5_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI9_5_IRQn 0 */

    /* USER CODE END EXTI9_5_IRQn 0 */
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_5) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_5);
        /* USER CODE BEGIN LL_EXTI_LINE_5 */
        //HAL_GPIO_EXTI_Callback(SW2_Pin);
        Button_flag = DEVICE_MENU_BUTTON;
        /* USER CODE END LL_EXTI_LINE_5 */
    }
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_7) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_7);
        /* USER CODE BEGIN LL_EXTI_LINE_7 */
        //HAL_GPIO_EXTI_Callback(CSW4_Pin);
        Button_flag = CAMERA_MENU_BUTTON;
        /* USER CODE END LL_EXTI_LINE_7 */
    }
    /* USER CODE BEGIN EXTI9_5_IRQn 1 */

    /* USER CODE END EXTI9_5_IRQn 1 */
}

/**
  * @brief This function handles USART1 global interrupt.
  */
void USART1_IRQHandler(void)
{
    /* USER CODE BEGIN USART1_IRQn 0 */
    if (USART1->SR & USART_SR_RXNE)
    {
        buffer_to_receive_via_usart[index_rec] = USART1->DR;
    }

    index_rec++;
    if (index_rec > 98)
    {
        index_rec = 0;
    }
    //UART5_datarec=1;
    USART1->SR &= ~USART_SR_RXNE;
    /* USER CODE END USART1_IRQn 0 */
    /* USER CODE BEGIN USART1_IRQn 1 */
    detect_command_serial_receive();
    /* USER CODE END USART1_IRQn 1 */
}

/**
  * @brief This function handles USART2 global interrupt.
  */
void USART2_IRQHandler(void)
{
    /* USER CODE BEGIN USART2_IRQn 0 */
    if (USART2->SR & USART_SR_RXNE)
    {
        buffer_to_receive_via_ls[ls_index_rec] = USART2->DR;
    }

    ls_index_rec++;
    if (ls_index_rec > 7)
    {
        ls_index_rec = 0;
    }
    //UART2_datarec=1;
    USART2->SR &= ~USART_SR_RXNE;
    /* USER CODE END USART2_IRQn 0 */
    /* USER CODE BEGIN USART2_IRQn 1 */
    detect_ls_command();
    /* USER CODE END USART2_IRQn 1 */
}


/**
  * @brief This function handles EXTI line[15:10] interrupts.
  */
void EXTI15_10_IRQHandler(void)
{
    /* USER CODE BEGIN EXTI15_10_IRQn 0 */

    /* USER CODE END EXTI15_10_IRQn 0 */
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_11) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_11);
        /* USER CODE BEGIN LL_EXTI_LINE_11 */
        //HAL_GPIO_EXTI_Callback(SW5_Pin);
        Button_flag = DEVICE_REC_BUTTON;
        /* USER CODE END LL_EXTI_LINE_11 */
    }
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_12) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_12);
        /* USER CODE BEGIN LL_EXTI_LINE_12 */
        //HAL_GPIO_EXTI_Callback(SW6_Pin);
        Button_flag = DEVICE_ENH_BUTTON;
        /* USER CODE END LL_EXTI_LINE_12 */
    }
    if (LL_EXTI_IsActiveFlag_0_31(LL_EXTI_LINE_13) != RESET)
    {
        LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_13);
        /* USER CODE BEGIN LL_EXTI_LINE_13 */
        //HAL_GPIO_EXTI_Callback(CSW2_Pin);
        Button_flag = CAMERA_SELECT_BUTTON;
        /* USER CODE END LL_EXTI_LINE_13 */
    }
    /* USER CODE BEGIN EXTI15_10_IRQn 1 */

    /* USER CODE END EXTI15_10_IRQn 1 */
}


/**
  * @brief This function handles UART5 global interrupt.
  */
void UART5_IRQHandler(void)
{
    /* USER CODE BEGIN UART5_IRQn 0 */
    if (UART5->SR & USART_SR_RXNE)
    {
        buffer_to_receive_via_usart[index_rec] = UART5->DR;
    }

    index_rec++;
    if (index_rec > 98)
    {
        index_rec = 0;
    }
    //UART5_datarec=1;
    UART5->SR &= ~USART_SR_RXNE;
    /* USER CODE END UART5_IRQn 0 */
    /* USER CODE BEGIN UART5_IRQn 1 */
    detect_command_serial_receive();
    /* USER CODE END UART5_IRQn 1 */
}



