/* USER CODE BEGIN Header */
/** 
 * @file    button_handling_support.c
 * @brief   Implements functionality of features which get active on short & long press of button on camera head & camera ccu and TFT display updates,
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

#include "camera_menu_support.h"
#include "display_tft_support.h"
#include "button_handling_support.h"
#include "print_on_screen_support.h"

static const int32_t del_col_value_1 = 1;
static const int32_t del_col_value_2 = 2;
static const int32_t del_col_value_3 = 3;
static const int32_t del_col_value_4 = 4;
static const int32_t del_col_value_5 = 5;

 /**
 * @brief Handles the functionality for a short press of the 'Short' button.
 * @details This function is called by the `camera_menu_button_handler` when a short press of the 'Short' button is detected. 
 * It invokes the `check_HomeMenuStatus` function to evaluate the current status of the home menu. The outcome of this check 
 * may influence subsequent actions or state transitions related to the home menu.
 * @dependency Relies on the `check_HomeMenuStatus` function to determine the home menu's status.
 * @req CM_M_SHORT_SW: Menus that are displaying on Digital Display monitor should be turned on/off on toggling this button on short press.
 **/
void front_button_sort_press_functionality(void)
{
    check_home_menu_status();
    if (menu_state == HOMESCREEN)
    {            
        delete_screen();
    }
    return;
}


/**
 * @brief Executes the functionality for a long press of the 'Long' button.
 * @details This function is triggered by the `camera_menu_button_handler` when a long press of the 'Long' button is detected. 
 * It performs two key actions:
 * 1. Calls `DeleteColumn` to remove a column from the current data or display.
 * 2. Invokes `perform_WhiteBalance` to adjust the white balance settings.
 * The combination of these actions is intended to update the display and camera settings accordingly.
 * @dependency Relies on the `DeleteColumn` and `perform_WhiteBalance` functions for its operation.
* @req CM_M_LONG_SW:This function provides the c code to delete the camera menu & apply the white balance on long press of 'M' button on camera head.  
 **/
void front_button_long_press_functionality(void)
{
    delete_column(del_col_value_1);
    perform_white_balance();
    return;
}

/**
 * @brief Handles the functionality for a short press of the 'Left' button.
 * @details This function is invoked by the `camera_select_button_handler` when a short press of the 'Left' button is detected. 
 * It calls the `check_SelectionStatus` function to evaluate the current selection status. This assessment may be used 
 * to determine the next steps or state transitions within the application.
 * @dependency Relies on the `check_SelectionStatus` function to assess the selection status.
 * @req CM_SLT_SW: This function provides the c code to select the parameter on camera menu on short press of 'S' button on camera head.  
 **/
void left_button_sort_press_functionality(void)
{
    check_selection_status();
    return;
}

/**
 * @brief Handles the functionality for a short press of the 'Right' button.
 * @details This function is triggered by the `camera_arrow_down_button_handler` when a short press of the 'Right' button is detected. 
 * It calls the `check_NavigationStatus_arrow_down` function to evaluate the current navigation status in the downward direction. 
 * This status check may influence subsequent navigation actions or decisions within the application.
 * @dependency Relies on the `check_NavigationStatus_arrow_down` function to determine the navigation status.
 * @req CM_>>_DOWN_SW: This function provides the c code to decrease the parameter on camera menu && moves '>>' arrow downwards on short press of 'arrow down' button on camera head.  
 **/
void right_button_sort_press_functionality(void)
{
    check_navigation_status_arrow_down();
    return;
}

/**
 *
 * @brief Manages the functionality triggered by a short press of the 'Back' button.
 * @details This function is invoked by the camera_arrow_up_button_handler when a short press of the 'Back' button occurs. 
 * It calls the check_NavigationStatus_arrow_up function to assess the current navigation status when moving upward. 
 * This evaluation may affect subsequent navigation decisions or actions within the application.
 * @dependency Depends on the check_NavigationStatus_arrow_up function to determine the navigation status.
 * @req CM_>>_UP_SW: This function provides the c code to increase the parameter on camera menu && moves '>>' arrow upwards on short press of 'arrow up' button on camera head. 
 **/
void back_button_sort_press_functionality(void)
{
    check_navigation_status_arrow_up();
    return;
}

/**
 * @brief Manages the functionality for a short press of the 'SW1' button.
 * @details This function is triggered by the `device_arrow_up_button_handler` upon a short press of the 'SW1' button. 
 * It calls the `IncrementSwitch_functionality` function to handle the increment switch logic. 
 * This operation may influence the behavior or state of the application based on the increment switch functionality.
 * @dependency Depends on the `IncrementSwitch_functionality` function to perform its task.
 * @req CCU_>>_UP_SW: This function provides the c code to increase the parameter on TFT menu on short press of 'arrow up' button on camera ccu.
 **/
void sw1_sort_press_functionality(void)
{
    increment_switch_functionality();
    return;
}

/**
 *
 * @brief Handles the functionality for a short press of the 'SW2' button.
 * @details This function is invoked by the device_menu_button_handler when the 'SW2' button is short-pressed. 
 * It calls the MenuSwitch_functionality function to manage the menu switch logic. This operation may impact the application’s menu behavior or state.
 * @dependency Relies on the MenuSwitch_functionality function for its operations.
 * @req CCU_>>_MENU_SW: This function provides the c code to select the parameter on TFT menu on short press of 'menu' button on camera ccu. 
 **/
void sw2_sort_press_functionality(void)
{
    menu_switch_functionality();
    return;
}

/**
 * @brief Handles the functionality for a short press of the 'SW3' button.
 * @details This function is invoked by the device_arrow_down_button_handler during a short press of the 'SW3' button.
 * It subsequently calls the DecrementSwitch_functionality function to manage decrement operations. 
 * This action may influence the application's behavior by triggering decrement logic.
 * @dependency Relies on the DecrementSwitch_functionality function to execute the decrement operation.
 * @req CCU_>>_DOWN_SW: This function provides the c code to decrease the parameter on TFT menu on short press of 'arrow down' button on camera ccu.
 */
void sw3_sort_press_functionality(void)
{
    decrement_switch_functionality();
    return;
}

/**
 * @brief Handles the functionality for a short press of the 'SW4' button.
 * @details This function is invoked by the device_awb_button_handler during a short press of the 'SW4' button.
 * It subsequently calls the WBSwitch_functionality function to manage specific switch operations. 
 * This action may affect the application's behavior by performing related switch logic.
 * @dependency Relies on the WBSwitch_functionality function to execute the switch operation.
 * @req CCU_AWB_SW: This function provides the c code to apply the white balance parameter on TFT menu on short press of 'AWB' button on camera ccu.
 */
void sw4_sort_press_functionality(void)
{
    wb_switch_functionality();
    return;
}

/**
 * @brief Implements short press functionality for the 'SW5' button.
 * @details This function is called by the device_rec_button_handler during a short press of the 'SW5' button.
 * It subsequently invokes the DeleteColumn and FrzNfrzSwitch_functionality functions to manage column deletion and switch operations.
 * This action may impact the application's behavior by executing related tasks for column management and switch control.
 * @dependency Relies on the DeleteColumn and FrzNfrzSwitch_functionality functions to carry out their respective operations.
 * @req CCU_FRZ/UFRZ_SW: This function provides the c code to apply the screen freeze/unfreeze parameter on TFT menu on short press of 'REC' button on camera ccu.
 **/
void sw5_sort_press_functionality(void)
{
    delete_column(del_col_value_5);
    frznotfrz_switch_functionality();
    return;
}
/**
 * @brief Implements long press functionality for the 'SW5' button.
 * @details This function is invoked by the device_rec_button_handler during a long press of the 'SW5' button.
 * It subsequently calls the backSwitch_functionality function to manage specific switch operations.
 * This action may affect the application's behavior by executing related tasks for switch control.
 * @dependency Relies on the backSwitch_functionality function to perform its operation.
 * @req CCU_BACK_SW: This function provides the c code to get control back to HOMESCREEN of TFT menu on long press of 'REC' button on camera ccu.
 */
void sw5_long_press_functionality(void)
{
    back_switch_functionality();
    return;
}

/**
 * @brief Implements short press functionality for the 'SW6' button.
 * @details This function is called by the device_enh_button_handler during a short press of the 'SW6' button.
 * It subsequently invokes the ENHSwitch_functionality function to manage specific switch operations.
 * This action may influence the application's behavior by executing related tasks for switch control.
 * @dependency Relies on the ENHSwitch_functionality function to carry out its operation.
 * @req CCU_ENH_SW: This function provides the c code to apply enhancement ON/OFF & show on TFT menu on short press of 'ENH' button on camera ccu.
 */
void sw6_sort_press_functionality(void)
{
    enhancement_switch_functionality();
    return;
}



