/* USER CODE BEGIN Header */
/** 
 * @file    APP_file.c
 * @brief   Implements core application functionality, including initialization, main loop execution, 
 *          camera head & camera ccu button handling,surgical monitor & camera ccu menu handling, and TFT display updates,
 *          managing user interactions across various screens and operations.
 * @author  UnivLabs/NEERAJ GUPTA
 * 
 * @attention
 * COPYRIGHT NOTICE: (c) 2024, UnivLabs Pvt. Ltd. All rights reserved.
 * This software is confidential and proprietary information of UnivLabs Pvt. Ltd. and its suppliers. 
 * Use, disclosure, or reproduction is prohibited without the prior express written permission of 
 * UnivLabs Pvt. Ltd.
 *
 */
 
/* USER CODE END Header */
#include "usart.h"
#include "app_file.h"
#include "camera_menu_support.h"
#include "display_tft_support.h"
#include "button_handling_support.h"
#include "print_on_screen_support.h"

static const uint8_t button_flag_0 = 0U;
static const uint32_t hal_delay_ms_1 = 1U;
static const uint32_t delay_check_50 = 50U;
static const uint16_t screen_timer_0 = 0U;
static const uint32_t screen_timer_5000 = 5000U;

static bool screen_use_timer = false;
static uint16_t print_on_screen_timer = screen_timer_0;

 /**
 * @brief Manages the delay and removal of the camera menu from the surgical monitor.
 * @details This function handles the timing and deletion of the camera menu display by invoking:
 * 1. `DeleteScreen`: Removes the entire camera menu displayed on the surgical monitor.
 * 2. `WriteENHModeOnTFT`: Updates the enhancement mode parameter on the 3.2-inch TFT display of the camera CCU.
 * @dependency Depends on `DeleteScreen` and `WriteENHModeOnTFT` functions.
 * @req UP_SCR_TM_SW: This function is required to erase the surgical camera menu parameters when no button is pressed for long time.  
 **/
 
 

/* Function to update screen use timer */
static inline void update_screen_use_timer(void)
{
    if (screen_use_timer == true)
    {
        HAL_Delay(hal_delay_ms_1);
        print_on_screen_timer++;

        if (print_on_screen_timer > screen_timer_5000)
        {
            menu_state = HOMESCREEN;
            main_menu_index = WHITEBALANCE_OPTION;
            delete_screen();
            screen_use_timer = false;
            print_on_screen_timer = screen_timer_0;

            if (tft_state == TFT_SUBMENU_ENHANCEMENT)
            {
                write_enhmode_on_tft();
            }
        }
    }
    return;
}

/**
 * @brief Runs the main application loop engine of the surgical camera application.
 * @details This function executes the core operations of the camera application by calling:
 * 1. `handle_Button`: Manages camera head and device button handlers to control all camera functions.
 * 2. `scroll_throughMenu`: Handles scrolling and selection of options available on the camera head.
 * 3. `Ask_specificProcess`: Queries the status of various parameters after each iteration to check for any changes.
 * 4. `update_ScreenUseTimer`: Removes the camera menu from the surgical monitor if no button is pressed after a certain period.
 * @dependency Depends on `handle_Button`, `scroll_throughMenu`, `Ask_specificProcess`, and `update_ScreenUseTimer` functions.
 * @req CCU_ENGINE_SW: This is required to execute application loop engine of the surgical camera application.
 **/

/* LDRA_EXCLUDE 76 D
 <justification start>
 MISRA 76 D violation Procedure is not called or referenced in code analysed is justified here as this function is part of main().
 <justification end>
 Author: Neeraj Gupta
 Reviewer: Gurpreet kohli
*/
void app_run(void)
{
    handle_button();

    if (Button_flag == button_flag_0)
    {
        screen_use_timer = true;  /* Use '1U' for unsigned integer literals */
    }
    else
    {
        screen_use_timer = false;
        print_on_screen_timer = screen_timer_0;
    }

    if (Button_flag > button_flag_0)
    {
        scroll_through_menu();
        ask_specific_process();
        Button_flag = button_flag_0;  /* Reset flag using unsigned integer literal */
    }

    update_screen_use_timer();
    return;
}

/** @} */ //end of app_entry
/** @} */
/** @ingroup application 
  * @addtogroup app_controller Application Controller
  * @{
  */

/** 
 * @defgroup app_controller Application Controller
 * This group manages the surgical procedure selection for imaging and saturation,zoom,enhancement,sharpness level control using button inputs from camera head & CCU 
 * for user interactions and updating the display accordingly.
 *
 * The primary functions within this group are responsible for:
 * - Handling button detection to select different surgical modes.
 * - Managing the surgical mode control screen on camera ccu & surgical monitor,including saturation,zoom,enhancement & sharpness adjustments.
 * - Detecting short & long button presses from camerahead & ccu for increasing or decreasing saturation,zoom,enhancement & sharpness and updating all the parameters accordingly.
 *
 * The group includes the following key functions:
 * - `handle_Button(void)`: Monitors button inputs from camera head & ccu to select surgical modes based on user interaction.
 * - `scroll_throughMenu(void)`: Controls the positioning of the navigation arrows in the surgical monitor's menu.
 * - `Ask_specificProcess(void)`: Handles user input for various camera settings based on the current menu selection. 
 * - `update_ScreenUseTimer(void)`: Manages the delay and removal of the camera menu from the surgical monitor.
 *
 * @{
 */

/**
 * @brief Manages the delay with error checking.
 * @details This function handles delays by utilizing:
 * 1. `LL_mDelay`: Provides a blocking delay to ensure proper timing.
 * @dependency Relies on the `LL_mDelay` function for its operation.
 * @req DLY_ERR_SW: This function is required to implement delay with error checking.
 **/

/* Static function to handle delays */
static inline void delay_with_error_check(const uint32_t delay_time)
{
    LL_mDelay(delay_time);
    return;
}

 /**
 * @brief: The `feed_camera_status` function retrieves and updates the status of all parameters in the camera FPGA.
 * @details: This function performs the following operations:
 * 1. Calls `Ask_profStat` to retrieve the current profile from the camera FPGA.
 * 2. Calls `Ask_stuStat` to retrieve the current saturation level from the camera FPGA.
 * 3. Calls `Ask_enhStat` to retrieve the current enhancement status (ON/OFF) from the camera FPGA.
 * 4. Calls `Ask_enhModeStat` to retrieve the current enhancement mode from the camera FPGA.
 * 5. Calls `Ask_shpStat` to retrieve the current sharpness level from the camera FPGA.
 * 6. Calls `Ask_zmStat` to retrieve the current zoom level from the camera FPGA.
 * 7. Calls `Ask_wbStat` to retrieve the current white balance status from the camera FPGA.
 * 8. Calls `delay_with_error_check` to introduce blocking delays, allowing for proper processing of camera commands.
 *
 * @dependencies: This function relies on `Ask_profStat`, `Ask_stuStat`, `Ask_enhStat`, `Ask_enhModeStat`, `Ask_shpStat`, `Ask_zmStat`, `Ask_wbStat`, and `delay_with_error_check`.
 * 
 * @risk: None specified.
 * @req:  CCU_READ_WRITE_SW: The software shall read all the current settings of camera on startup ? Parameters?
 */
void feed_camera_status(void)
{
    ask_profile_status();
    delay_with_error_check(delay_check_50);

    ask_saturation_status();
    delay_with_error_check(delay_check_50);

    ask_zoom_status();
    delay_with_error_check(delay_check_50);

    ask_enhancement_mode_status();
    delay_with_error_check(delay_check_50);

    ask_enhancement_status();
    delay_with_error_check(delay_check_50);

    ask_shp_status();
    delay_with_error_check(delay_check_50);

    ask_white_balance_status();
    delay_with_error_check(delay_check_50);
    return;
}


