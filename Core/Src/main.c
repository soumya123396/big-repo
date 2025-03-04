/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "fmc.h"
#include "gpio.h"
#include "usart.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "display.h"
#include "app_file.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
static inline void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/** @ingroup application  
 * @addtogroup app_entry Application Entry
  * @{
  */
  
/** 
 * @defgroup application_control Application Control
 * This group manages the overall control of the application, including initialization 
 * and the main execution loop for handling display updates and user interactions.
 *
 * The primary functions within this group are responsible for:
 *  - Initializing the application components, including the display,buttons on camera head & ccu, 
 *  - Running the main application loop that updates the display and executes 
 *    screen-specific operations based on the current screen state.
 *
 * The group includes the following key functions:
 *  - `app_init(void)`: Initializes the necessary components of the application.
 *  - `app_Run(void)`: Runs the main application loop, updating the display,surgical monitor menu and button handling 
 *
 * @{
 */
 
/**
 * @brief Initializes the application by setting up the display, button control, and camera FPGA subsystems.
 * @req UI_POWER_PRO_SETT_SW:Upon system power-on, the HMI software shall load and apply the most recently persisted user profile.
 * -    The display of the CCU would be blank at the initial state. After the completion of the process described, 
 * -    the CCU upon restart would display the UnivLabs Logo, show "Initializing..." message for some time and then display
 * -    the menu with appropriate options. The CCU and Camera Head Buttons would now be functional.   
 **/

static inline void app_init(void)
{
    init_display();
    feed_camera_status();
    draw_home_screen();  
    return;   
}    
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
/* Main function */
int main(void)
{
    /* USER CODE BEGIN 1 */
    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset all peripherals, Initialize the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */
    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */
    LL_mDelay(200U); /* Add 'U' for unsigned literal to follow MISRA */
    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_FMC_Init();
    MX_USART2_UART_Init();
    MX_UART5_Init();

    /* USER CODE BEGIN 2 */
    LL_mDelay(100U); /* Add 'U' for unsigned literal to follow MISRA */
    app_init(); 
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    for (;;)
    {
        app_run(); /* MISRA: Avoid infinite while loop; prefer for(;;) */
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}


/**
  * @brief System Clock Configuration
  * @retval None
  */
static inline void SystemClock_Config(void)
{
    /* Set Flash latency */
    LL_FLASH_SetLatency(LL_FLASH_LATENCY_2);
    while (LL_FLASH_GetLatency() != LL_FLASH_LATENCY_2)
    {
        /* Spin-wait to ensure Flash latency is set properly */
    }

    /* Set voltage scaling */
    LL_PWR_SetRegulVoltageScaling(LL_PWR_REGU_VOLTAGE_SCALE3);

    /* Enable OverDrive mode */
    LL_PWR_EnableOverDriveMode();

    /* Enable HSE (High-Speed External) oscillator */
    LL_RCC_HSE_Enable();

    /* Wait until HSE is ready */
    while (LL_RCC_HSE_IsReady() != 1U)
    {
        /* Spin-wait to ensure HSE is ready */
    }

    /* Configure and enable the main PLL */
    LL_RCC_PLL_ConfigDomain_SYS(LL_RCC_PLLSOURCE_HSE, LL_RCC_PLLM_DIV_4, 90,
                                LL_RCC_PLLP_DIV_2);
    LL_RCC_PLL_Enable();

    /* Wait until PLL is ready */
    while (LL_RCC_PLL_IsReady() != 1U)
    {
        /* Spin-wait to ensure PLL is ready */
    }

    /* Wait until Voltage Scaling is active */
    while (LL_PWR_IsActiveFlag_VOS() == 0U)
    {
        /* Spin-wait to ensure VOS flag is active */
    }

    /* Set AHB, APB1, and APB2 prescalers */
    LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
    LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_2);
    LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_1);

    /* Set system clock source to PLL */
    LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_PLL);

    /* Wait until system clock source is set */
    while (LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_PLL)
    {
        /* Spin-wait to ensure system clock source is PLL */
    }

    /* Set system core clock to 90 MHz */
    LL_SetSystemCoreClock(90000000U);

    /* Update the HAL time base */
    if (HAL_InitTick(TICK_INT_PRIORITY) != HAL_OK)
    {
        /* Handle error */
        Error_Handler(); /* Use a defined error handler */
    }

    /* Set TIM prescaler */
    LL_RCC_SetTIMPrescaler(LL_RCC_TIM_PRESCALER_TWICE);
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
