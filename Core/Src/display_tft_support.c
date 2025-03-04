/* USER CODE BEGIN Header */
/** 
 * @file    display_tft_support.c
 * @brief   This file provides c code of TFT application level functions which report the level of various parameters given camera FPGA   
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


#include "UTFT.h"
#include "usart.h"
#include "ili9327.h"
#include "display.h"
#include "app_file.h"
#include "arial_bold.h"
#include "default_fonts.h"
#include "grotesk_bold_16x32.h"
#include "strings_for_camera.h"
#include "camera_menu_support.h"
#include "display_tft_support.h"
#include "print_on_screen_support.h"

static const uint8_t pin_is_low = 0U;
static const uint8_t value_zero = 0U;
static const uint8_t value_one = 1U;
static const uint8_t value_two = 2U;
static const uint8_t value_three = 3U;
static const uint8_t value_five = 5U;
static const uint8_t value_ten = 10U;
static const uint8_t value_fifteen = 15U;
static const uint8_t value_twenty = 20U;
static const uint8_t value_twenty_five = 25U;
static const uint8_t value_thirty = 30U;
static const uint8_t value_thirty_five = 35U;
static const uint8_t value_forty = 40U;
static const uint8_t value_forty_five = 45U;
static const uint8_t value_fifty = 50U;
static const uint8_t value_fifty_five = 55U;
static const uint8_t value_sixty = 60U;
static const uint8_t value_sixty_five = 65U;
static const uint8_t value_seventy = 70U;
static const uint8_t value_seventy_five = 75U;
static const uint8_t value_eighty = 80U;
static const uint8_t value_eighty_five = 85U;
static const uint8_t value_ninety = 90U;
static const uint8_t value_ninety_five = 95U;
static const uint8_t value_one_hundred = 100U;

static const int32_t display_val_0       = 0;
static const int32_t display_val_8       = 8;
static const int32_t display_val_10      = 10;
static const int32_t display_val_12      = 12;
static const int32_t display_val_15      = 15;
static const int32_t display_val_20      = 20;
static const int32_t display_val_30      = 30;
static const int32_t display_val_35      = 35;
static const int32_t display_val_45      = 45;
static const int32_t display_val_50      = 50;
static const int32_t display_val_60      = 60;
static const int32_t display_val_70      = 70;
static const int32_t display_val_72      = 72;
static const int32_t display_val_74      = 74;
static const int32_t display_val_80      = 80;
static const int32_t display_val_85      = 85;
static const int32_t display_val_90      = 90;
static const int32_t display_val_92      = 92;
static const int32_t display_val_100     = 100;
static const int32_t display_val_110     = 110;
static const int32_t display_val_115     = 115;
static const int32_t display_val_120     = 120;
static const int32_t display_val_130     = 130;
static const int32_t display_val_150     = 150;
static const int32_t display_val_155     = 155;
static const int32_t display_val_157     = 157;
static const int32_t display_val_171     = 171;
static const int32_t display_val_175     = 175;
static const int32_t display_val_180     = 180;
static const int32_t display_val_200     = 200;
static const int32_t display_val_210     = 210;
static const int32_t display_val_230     = 230;
static const int32_t display_val_240     = 240;
static const int32_t display_val_290     = 290;
static const int32_t display_val_300     = 300;
static const int32_t display_val_315     = 315;
static const int32_t display_val_320     = 320;

static const uint8_t frznfrz_stat_val_0 = 0U;
static const uint8_t frznfrz_stat_val_1 = 1U;
static const uint32_t delay_time_ms_1000 = 1000U;
static const uint32_t delay_time_ms_3000 = 3000U;
static const uint32_t delay_time_ms_11000 = 11000U;

static const uint8_t draw_round_rect_val_one = 1U;
static const uint8_t draw_round_rect_val_two = 2U;
static const uint8_t draw_round_rect_val_zero = 0U;
static const uint8_t draw_round_rect_val_three = 3U;

TFTMenuStatus tft_state = TFT_HOMESCREEN;
uint8_t frznotfrz_status = frznfrz_stat_val_0;


/* LDRA_EXCLUDE 440 S
   <justification start>
   MISRA 440 S violation is justified here as the cast from integral type to pointer is required for accessing hardware-specific timer registers.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
static GPIO_TypeDef* const port_b_tft = GPIOB;

/* LDRA_EXCLUDE 440 S
   <justification start>
   MISRA 440 S violation is justified here as the cast from integral type to pointer is required for accessing hardware-specific timer registers.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
static GPIO_TypeDef* const port_c_tft = GPIOC;


/**
 * @brief Manages the menu navigation on the TFT display.
 * @details This function increments the current menu state (`tftStat`) each time it is called,
 * unless the maximum menu state (`TFT_EXIT_MENU`) has been reached. In that case, it resets 
 * the state to the home screen (`TFT_HOMESCREEN`). After updating the menu state, it clears
 * the previous screen using `DeleteScreen()` and refreshes the display with the new content
 * using `Update_tft()`.
 * @dependency Relies on the global variable `tftStat` and the functions `DeleteScreen()` and `Update_tft()`.
 * @req TFT_MENU_SW: This function provides the c code to select the parameter on TFT menu.
 **/
 
void menu_switch_functionality(void)
{
    switch (tft_state)
    {
        case TFT_HOMESCREEN:
        {
            tft_state = TFT_SUBMENU_PROFILE;
            break;
        }
        
        case TFT_SUBMENU_PROFILE:
        {
            tft_state = TFT_SUBMENU_SATURATION;
            break;
        }
        
        case TFT_SUBMENU_SATURATION:
        {
            tft_state = TFT_SUBMENU_ZOOM;
            break;
        }
        
        case TFT_SUBMENU_ZOOM:
        {
            tft_state = TFT_SUBMENU_ENHANCEMENT;
            break;
        }
        
        case TFT_SUBMENU_ENHANCEMENT:
        {
            tft_state = TFT_SUBMENU_SHARPNESS;
            break;
        }
        
        case TFT_SUBMENU_SHARPNESS:
        {
            tft_state = TFT_SUBMENU_FACTORY_RESET;
            break;
        }
        
        case TFT_SUBMENU_FACTORY_RESET:
        {
            tft_state = TFT_EXIT_MENU;
            break;
        }
        
        case TFT_EXIT_MENU:
        {
            tft_state = TFT_HOMESCREEN;
            break;
        }
        
        default:
        {
            tft_state = TFT_HOMESCREEN;
            break;
        }
    }
    delete_screen(); 
    update_tft();
}

/**
 * @brief Navigates back to the home screen on the TFT display.
 * @details This function sets the menu state (`tftStat`) to the home screen state (`TFT_HOMESCREEN`),
 * effectively resetting the menu navigation. After updating the state, it refreshes the display 
 * to reflect the home screen using the `Update_tft()` function.
 * @dependency Relies on the global variable `tftStat` and the function `Update_tft()`.
 * @req TFT_HOME_SW: This function provides the c code to get control back to HOMESCREEN of TFT menu. 
 **/
void back_switch_functionality(void)
{
    tft_state = TFT_HOMESCREEN;
    update_tft();
    return;
}

/**
 * @brief Increments the current selection based on the active submenu.
 * @details This function handles the incrementing of various indices corresponding to the currently
 * active submenu on the TFT display. Each case within the switch statement checks the value of `tftStat`,
 * representing the current submenu, and updates the relevant index variable accordingly. When the maximum 
 * value for an index is reached, it wraps around to the minimum value. After updating the index, it calls
 * specific functions to reflect these changes on the display and to perform any related actions.
 *
 * - The behavior for each submenu is as follows:
 *   - `TFT_SUBMENU_PROFILE`: Increments `profIndex` until `PROFILE5`, then wraps to `PROFILE1`.
 *     Calls `WriteProfileStringonTFT()` and `perform_profileStatus()` to update the display and
 *     status accordingly.
 *   - `TFT_SUBMENU_SATURATION`: Increments `stuIndex` until `COLORLEVEL34`, then wraps to `COLORLEVEL0`.
 *     Calls `DrawSaturationStatus_TFT()` and `perform_saturationLevel()` for display update and action.
 *   - `TFT_SUBMENU_ZOOM`: Increments `zmIndex` until `ZOOM_OPTION4`, then wraps to `ZOOM_OPTION1`.
 *     Calls `DrawZoomStatus_TFT()` and `perform_zoomLevel()` to reflect changes on the display.
 *   - `TFT_SUBMENU_ENHANCEMENT`: Increments `enhmodeIndex` until `ENHANCE_RED_YELLOW`, then wraps to `ENHANCE_RED`.
 *     Calls `WriteENHModeOnTFT()` and `perform_Enhancement_mode()` to update the relevant status.
 *   - `TFT_SUBMENU_SHARPNESS`: Increments `shpIndex` until `SHARPEST`, then wraps to `SHARPNESSOFF`.
 *     Calls `WriteSharpnessLevelOnTFT()` and `perform_sharpnessLevel()` to refresh the display.
 *   - `TFT_SUBMENU_FACTORY_RESET`: Increments `factoryrstIndex` until `YES`, then wraps to `NO`.
 *     Calls `draw_factory_reset_status_tft()` and `perform_Factory_Reset()` for factory reset confirmation.
 *   - `TFT_HOMESCREEN` and `TFT_EXIT_MENU`: No action is performed for these states.
 *   - The default case handles any unexpected values of `tftStat` by performing no action.
 *
 * After processing the switch statement, `Update_tft()` is called to refresh the TFT display with the 
 * updated state.
 *
 * @param[in] None This function operates on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `tftStat`, `profIndex`, `stuIndex`, `zmIndex`,
 *  `enhmodeIndex`, `shpIndex`, and `factoryrstIndex`, as well as various display update functions.
 * @risk The function may not handle unexpected states of `tftStat` effectively, leading to potential 
 *  undefined behavior. Proper validation or handling of unexpected cases is recommended.
 * @req TFT_INC_SW: This function provides the c code to increase the parameter on TFT menu.
 */
void increment_switch_functionality(void)
{
    switch (tft_state)
    {
        case TFT_SUBMENU_PROFILE:
        {
            sct_submenu_profile_isf();
            write_profile_string_on_tft();
            perform_profile_status();
            break;
        }
        case TFT_SUBMENU_SATURATION:
        {
            sct_submenu_saturation_isf();
            draw_saturation_status_tft();
            perform_saturation_level();
            break;
        }
        case TFT_SUBMENU_ZOOM:
        {
            sct_submenu_zoom_isf();
            draw_zoom_status_tft();
            perform_zoom_level();
            break;
        }
        case TFT_SUBMENU_ENHANCEMENT:
        {
            sct_submenu_enhancement_isf();
            write_enhmode_on_tft();
            perform_enhancement_mode();
            break;
        }
        case TFT_SUBMENU_SHARPNESS:
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            sct_submenu_sharpness_isf();
            write_sharpness_level_on_tft();
            perform_sharpness_level();
            break;
        }    
        case TFT_SUBMENU_FACTORY_RESET:
        {
            switch (factory_rst_index)
            {
                case NO:
                {
                    factory_rst_index = YES;
                    break;
                }
                case YES:
                {
                    factory_rst_index = NO;
                    break;
                }
                default:
                {
                    factory_rst_index = NO;
                    break;
                }
            }
            draw_factory_reset_status_tft();    
            perform_factory_reset();  
            break;
        }
        case TFT_HOMESCREEN:
        {
            break;
        }
        case TFT_EXIT_MENU:
        {
            break;
        }
        default:
        {
            break;
        }
    }
    update_tft();  
    return;
}

/**
 * @brief Decrements the current selection based on the active submenu.
 * @details This function manages the decrementing of various indices associated with the currently
 * active submenu on the TFT display. The switch statement evaluates the value of `tftStat`, 
 * which indicates the current submenu, and updates the corresponding index variable. When the 
 * minimum value for an index is reached, it wraps around to the maximum value. After modifying 
 * the index, the function calls specific update functions to reflect these changes on the display 
 * and perform related actions.
 *
 * - The behavior for each submenu is as follows:
 *   - `TFT_SUBMENU_PROFILE`: Decrements `profIndex` down to `PROFILE1`, then wraps to `PROFILE5`.
 *     Calls `WriteProfileStringonTFT()` and `perform_profileStatus()` to update the display and
 *     profile status.
 *   - `TFT_SUBMENU_SATURATION`: Decrements `stuIndex` down to `COLORLEVEL0`, then wraps to `COLORLEVEL34`.
 *     Calls `DrawSaturationStatus_TFT()` and `perform_saturationLevel()` to refresh the display and 
 *     perform the corresponding action.
 *   - `TFT_SUBMENU_ZOOM`: Decrements `zmIndex` down to `ZOOM_OPTION1`, then wraps to `ZOOM_OPTION4`.
 *     Calls `DrawZoomStatus_TFT()` and `perform_zoomLevel()` for the necessary updates.
 *   - `TFT_SUBMENU_ENHANCEMENT`: Decrements `enhmodeIndex` down to `ENHANCE_RED`, then wraps to `ENHANCE_RED_YELLOW`.
 *     Calls `WriteENHModeOnTFT()` and `perform_Enhancement_mode()` to reflect the current enhancement mode.
 *   - `TFT_SUBMENU_SHARPNESS`: Decrements `shpIndex` down to 1, then wraps to `SHARPEST`.
 *     Calls `WriteSharpnessLevelOnTFT()` and `perform_sharpnessLevel()` to update sharpness on the display.
 *   - `TFT_SUBMENU_FACTORY_RESET`: Decrements `factoryrstIndex` down to `NO`, then wraps to `YES`.
 *     Calls `draw_factory_reset_status_tft()` and `perform_Factory_Reset()` for factory reset confirmation.
 *   - `TFT_HOMESCREEN` and `TFT_EXIT_MENU`: No action is performed for these states.
 *   - The default case handles any unexpected values of `tftStat` by performing no action.
 *
 * After processing the switch statement, `Update_tft()` is called to refresh the TFT display with 
 * the updated state.
 *
 * @param[in] None This function operates on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `tftStat`, `profIndex`, `stuIndex`, `zmIndex`, 
 *  `enhmodeIndex`, `shpIndex`, and `factoryrstIndex`, along with various display update functions.
 * @risk The function may not handle unexpected states of `tftStat` effectively, potentially leading 
 *  to undefined behavior. Proper validation or handling of unexpected cases is recommended.
 * @req TFT_DEC_SW: This function provides the c code to decrease the parameter on TFT menu. 
 */
 
void decrement_switch_functionality(void)
{
    switch (tft_state)
    {
        case TFT_SUBMENU_PROFILE:
        {
            switch (profile_index)
            {
                case PROFILE5:
                {
                    profile_index = PROFILE4;
                    break;
                }
                case PROFILE4:
                {
                    profile_index = PROFILE3;
                    break;
                }
                case PROFILE3:
                {
                    profile_index = PROFILE2;
                    break;
                }
                case PROFILE2:
                {
                    profile_index = PROFILE1;
                    break;
                }
                case PROFILE1:
                {
                    profile_index = PROFILE5;
                    break;
                }
                default:
                {
                    profile_index = PROFILE1;
                    break;
                }
            }
            write_profile_string_on_tft();
            perform_profile_status();
            break;
        }
        case TFT_SUBMENU_SATURATION:
        {
            sct_submenu_saturation_dsf();
            draw_saturation_status_tft();
            perform_saturation_level();
            break;
        }
        case TFT_SUBMENU_ZOOM:
        {
            switch (zoom_index)
            {
                case ZOOM_OPTION4:
                {
                    zoom_index = ZOOM_OPTION3;
                    break;
                }
                case ZOOM_OPTION3:
                {
                    zoom_index = ZOOM_OPTION2;
                    break;
                }
                case ZOOM_OPTION2:
                {
                    zoom_index = ZOOM_OPTION1;
                    break;
                }
                case ZOOM_OPTION1:
                {
                    zoom_index = ZOOM_OPTION4;
                    break;
                }
                default:
                {
                    break;
                }
            }
            draw_zoom_status_tft();
            perform_zoom_level();
            break;
        }
        case TFT_SUBMENU_ENHANCEMENT:
        {
            switch (enhmode_index)
            {
                case ENHANCE_RED_YELLOW:
                {
                    enhmode_index = ENHANCE_YELLOW;
                    break;
                }
                case ENHANCE_YELLOW:
                {
                    enhmode_index = ENHANCE_RED;
                    break;
                }
                case ENHANCE_RED:
                {
                    enhmode_index = ENHANCE_RED_YELLOW;
                    break;
                }
                default:
                {
                    enhmode_index = ENHANCE_RED;
                    break;
                }
            }
            write_enhmode_on_tft();
            perform_enhancement_mode();
            break;
        }
        case TFT_SUBMENU_SHARPNESS:
        {
            switch (shp_index)
            {
                case SHARPEST:
                {
                    /* LDRA_EXCLUDE 151 D
                     <justification start>
                     MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
                     <justification end>
                     Author: Neeraj Gupta
                     Reviewer: Gurpreet kohli
                    */
                    shp_index = SHARP;
                    break;
                }
                case SHARP:
                {
                    /* LDRA_EXCLUDE 151 D
                     <justification start>
                     MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
                     <justification end>
                     Author: Neeraj Gupta
                     Reviewer: Gurpreet kohli
                    */
                    shp_index = SOFT;
                    break;
                }
                case SOFT:
                {
                    /* LDRA_EXCLUDE 151 D
                     <justification start>
                     MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
                     <justification end>
                     Author: Neeraj Gupta
                     Reviewer: Gurpreet kohli
                    */
                    shp_index = SHARPNESSOFF;
                    break;
                }
                case SHARPNESSOFF:
                {
                    /* LDRA_EXCLUDE 151 D
                     <justification start>
                     MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
                     <justification end>
                     Author: Neeraj Gupta
                     Reviewer: Gurpreet kohli
                    */
                    shp_index = SHARPEST;
                    break;
                }
                default:
                {
                    /* LDRA_EXCLUDE 151 D
                     <justification start>
                     MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
                     <justification end>
                     Author: Neeraj Gupta
                     Reviewer: Gurpreet kohli
                    */
                    shp_index = SHARPNESSOFF;
                    break;
                }
            }
            write_sharpness_level_on_tft();
            perform_sharpness_level();
            break;
        }
        case TFT_SUBMENU_FACTORY_RESET:
        {
            switch (factory_rst_index)
            {
                case YES:
                {
                    factory_rst_index = NO;
                    break;
                }
                case NO:
                {
                    factory_rst_index = YES;
                    break;
                }
                default:
                {
                    factory_rst_index = NO;
                    break;
                }
            }
            draw_factory_reset_status_tft();    
            perform_factory_reset();  
            break;
        }
        case TFT_HOMESCREEN:
        {
            break;
        }
        case TFT_EXIT_MENU:
        {
            break;
        }
        default:
        {
            break;
        }
    }
    update_tft();
    return;
}

/**
 * @brief Handles the functionality of the white balance switch.
 * @details This function is triggered when the white balance switch is activated. It performs the following operations:
 * 1. Calls `DeleteScreen()` to clear the current display on the TFT.
 * 2. Invokes `perform_WhiteBalance()` to execute the white balance adjustment process.
 *
 * This function ensures that any existing display is cleared before initiating the white balance adjustment, providing a clean user interface for the operation.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; it primarily affects the display and invokes another function for white balance processing.
 * @dependency Relies on the `DeleteScreen()` and `perform_WhiteBalance()` functions.
 * @req CCU_WB_SW: This function provides the c code to apply the white balance parameter on TFT menu. 
 */
 
void wb_switch_functionality(void)
{
    delete_screen();
    perform_white_balance();
    return;

}

/**
 * @brief Toggles the freeze/non-freeze state of the camera.
 * @details This function is called when the freeze/non-freeze switch is activated. It performs the following actions:
 * 1. Clears the current display by calling `DeleteScreen()`.
 * 2. Checks the current state of `frzNfrzStat`:
 *    - If `frzNfrzStat` is 0 (non-frozen state), it sets `frzNfrzStat` to 1 (frozen state) and sends the freeze command to the camera using `Serial_CameraSend()`.
 *    - If `frzNfrzStat` is 1 (frozen state), it sends the non-freeze command to the camera and resets `frzNfrzStat` to 0.
 * 3. Updates the user interface by calling `print_FRZstatus()` to display the current freeze status.
 *
 * This function effectively toggles the camera's freeze state and updates the display accordingly.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; it modifies the freeze state and updates the display.
 * @dependency Relies on the `DeleteScreen()`, `Serial_CameraSend()`, and `print_FRZstatus()` functions.
 * @req UI_DSPLY_FREEZE_UNFREEZE_SW: The camera system shall do Freeze / Unfreeze frame in CCU UI Interface on Toggling of record button on board camera control unit.
 */
 
void frznotfrz_switch_functionality(void)
{
    delete_screen();

    if (frznotfrz_status == frznfrz_stat_val_0)
    {
        frznotfrz_status = frznfrz_stat_val_1;
        Serial_CameraSend(Apply_freeze);
    }
    else
    {
        Serial_CameraSend(Apply_nonfreeze);
        frznotfrz_status = frznfrz_stat_val_0;
    }

    print_freeze_status();
    return;
}

/**
 * @brief Toggles the enhancement functionality on the TFT display.
 * @details This function manages the toggling of the enhancement mode by switching between
 * the ON and OFF states. It begins by clearing the display and writing the current enhancement
 * and sharpness settings. Depending on the current enhancement index (`enhIndex`), the function
 * either activates or deactivates the enhancement mode. It updates the display to reflect the
 * current state, using the appropriate font and colors, and prints the corresponding status 
 * ("ON" or "OFF") at the specified coordinates on the TFT display. Finally, it prints the 
 * current enhancement mode and status.
 *
 * - If `enhIndex` is `ENHANCEMENT_OFF_OPERATION`:
 *   - Set `enhIndex` to `ENHANCEMENT_ON_OPERATION`.
 *   - Call `perform_Enhancement_mode()` and `perform_Enhancement()` to enable enhancements.
 *   - Update the display to show "ON".
 *
 * - If `enhIndex` is already `ENHANCEMENT_ON_OPERATION`:
 *   - Set `enhIndex` to `ENHANCEMENT_OFF_OPERATION`.
 *   - Call `perform_Enhancement_mode()` and `perform_Enhancement()` to disable enhancements.
 *   - Update the display to show "OFF".
 *
 * After toggling the enhancement state, the function calls `print_ENHmode()` and 
 * `print_ENHstatus()` to ensure the current mode and status are accurately reflected on the display.
 *
 * @param[in] None This function operates on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies global state variables.
 * @dependency Relies on global variables such as `enhIndex` and various display update functions 
 * including `UTFT_setFont()`, `UTFT_setColor__rgb()`, `UTFT_setBackColor__rgb()`, and 
 * `UTFT_print_No_Deg()`.
 * @risk The function assumes that `enhIndex` will always be valid, and any unexpected value may
 * lead to inconsistent states or behavior. Proper validation or error handling is recommended.
 * @req TFT_ENH_SW: This function provides the c code to apply enhancement ON/OFF & show on TFT menu. 
 */
 
void enhancement_switch_functionality(void)
{
    delete_screen(); 
    write_enhancement_tft();
    write_sharpness_tft();
    write_sharpness_level_on_tft();
    if (enh_index == ENHANCEMENT_OFF_OPERATION)
    {
        enh_index = ENHANCEMENT_ON_OPERATION;
        perform_enhancement_mode();
        perform_enhancement();
        UTFT_setFont(big_font);
        UTFT_setColor__rgb(   FLORAL_WHITE);
        UTFT_setBackColor__rgb(BLACK);
        UTFT_print_No_Deg("                               ", display_val_70, display_val_120);
        UTFT_print_No_Deg(" ON", display_val_130, display_val_120);
    }
    else
    {
        enh_index = ENHANCEMENT_OFF_OPERATION;
        perform_enhancement_mode();
        perform_enhancement();
        UTFT_setFont(big_font);
        UTFT_setColor__rgb( FLORAL_WHITE);
        UTFT_setBackColor__rgb(BLACK);
        UTFT_print_No_Deg("                               ", display_val_70,
                          display_val_120);
        UTFT_print_No_Deg("OFF", display_val_130, display_val_120);
    }
    print_enhancement_mode();
    print_enhancement_status();
    return;

}

/**
 * @brief Updates the TFT display based on the current state.
 * @details This function handles the rendering of various elements on the TFT display
 * according to the value of `tftStat`, which indicates the current screen or submenu state.
 * It uses a switch statement to determine the appropriate actions to take for each state,
 * including drawing shapes, updating profiles, and displaying various levels and statuses.
 *
 * - For `TFT_HOMESCREEN`: 
 *   - Calls functions to write surgical mode, profile string, saturation level, and zoom status.
 *   - Draws a round rectangle to represent the home screen.
 *
 * - For `TFT_SUBMENU_PROFILE`: 
 *   - Draws a round rectangle to indicate the profile submenu.
 *
 * - For `TFT_SUBMENU_SATURATION`: 
 *   - Draws a round rectangle for the saturation submenu.
 *
 * - For `TFT_SUBMENU_ZOOM`: 
 *   - Draws a round rectangle for the zoom submenu.
 *
 * - For `TFT_SUBMENU_ENHANCEMENT`: 
 *   - Calls functions to update enhancement settings and sharpness levels.
 *   - Draws a round rectangle to indicate the enhancement submenu.
 *
 * - For `TFT_SUBMENU_SHARPNESS`: 
 *   - Draws a round rectangle for the sharpness submenu.
 *
 * - For `TFT_SUBMENU_FACTORY_RESET`: 
 *   - Draws a round rectangle and displays factory reset options, including the exit menu.
 *
 * - For `TFT_EXIT_MENU`: 
 *   - Draws a round rectangle to indicate the exit menu.
 *
 * The default case does nothing, effectively ignoring unexpected values of `tftStat`.
 *
 * @param[in] None This function operates on global variables and does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the display based on 
 * the current state.
 * @dependency Relies on the global variable `tftStat` and various display update functions such 
 * as `WriteSurgicalMode_TFT()`, `WriteProfileStringonTFT()`, `DrawRoundRectangle_TFT()`, 
 * and others.
 * @risk If `tftStat` contains an unexpected value, the default case may lead to no action being 
 * performed, which could result in an inconsistent display. Proper validation of `tftStat` is recommended.
 * @req UI_DSPLY_SW: Software shall display current parameter,current parameter settings, mode of surgery profile on screen for CCU.
 * -    UI_CONFISETTINGS_MIRR_LCD_SW: the HMI software shall update the settings selected via Digital Display  Monitor on CCU LCD display. 
 * -    UI_DSPLY_EXIT_SW : On pressing Menu navigator button on ccu  "EXIT" will appear as a last menu option in a rectangular box with green border.
 */
 
static inline void update_tft(void)
{
    switch (tft_state)
    {
        case TFT_HOMESCREEN:
        {
            write_surgical_mode_tft();
            write_profile_string_on_tft();
            write_saturation_level_tft();
            draw_saturation_status_tft();
            write_zoom_tft();
            draw_zoom_status_tft();
            draw_round_rectangle_tft(draw_round_rect_val_zero);
            break;
        }

        case TFT_SUBMENU_PROFILE:
        {
            draw_round_rectangle_tft(draw_round_rect_val_one);
            break;
        }

        case TFT_SUBMENU_SATURATION:
        {
            draw_round_rectangle_tft(draw_round_rect_val_two);
            break;
        }

        case TFT_SUBMENU_ZOOM:
        {
            draw_round_rectangle_tft(draw_round_rect_val_three);
            break;
        }

        case TFT_SUBMENU_ENHANCEMENT:
        {
            write_enhancement_tft();
            write_enhmode_on_tft();
            write_sharpness_tft();
            write_sharpness_level_on_tft();
            draw_round_rectangle_tft(draw_round_rect_val_two);
            break;
        }

        case TFT_SUBMENU_SHARPNESS:
        {
            draw_round_rectangle_tft(draw_round_rect_val_three);
            break;
        }
        
        case TFT_SUBMENU_FACTORY_RESET:
        {
            draw_round_rectangle_tft(draw_round_rect_val_two);
            write_factory_reset_tft(); 
            draw_factory_reset_status_tft();
            write_exit_menu_tft();
            break;
        }
        
        case TFT_EXIT_MENU:
        {
            draw_round_rectangle_tft(draw_round_rect_val_three);
            break;
        }

        default:
        {
            break;
        }
    }

    return;
}

/**
 * @brief Draws the home screen for the TFT display.
 * @details This function initializes and renders the home screen layout on the TFT display.
 * It sets the background color to black and fills the entire display area. After setting 
 * the background, it calls several functions to write and display various elements relevant 
 * to the surgical mode, profile, saturation level, and zoom status.
 *
 * - Sets the drawing color to BLACK.
 * - Fills the entire display area (0,0) to (319,239) with the background color.
 * - Calls `WriteSurgicalMode_TFT()` to display the current surgical mode.
 * - Calls `WriteProfileStringonTFT()` to show the active profile string.
 * - Calls `WriteSaturationLevel_TFT()` to display the current saturation level.
 * - Calls `DrawSaturationStatus_TFT()` to visually represent the saturation status.
 * - Calls `WriteZoom_TFT()` to show the current zoom settings.
 * - Calls `DrawZoomStatus_TFT()` to indicate the zoom status visually.
 *
 * This function effectively sets up the main interface for user interaction.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display update functions such as `UTFT_setColor__rgb()`, `UTFT_fillRect()`, 
 * `WriteSurgicalMode_TFT()`, `WriteProfileStringonTFT()`, `WriteSaturationLevel_TFT()`, 
 * and others.
 * @risk No error handling is present; if any of the drawing functions fail, the display may not 
 * render as intended. Proper error handling for display functions is recommended.
 * @req TFT_HOME_SW: This function provides the c code to draw home screen on TFT in camera ccu
 */
 
 
 /* LDRA_EXCLUDE 76 D
 <justification start>
 MISRA 76 D violation Procedure is not called or referenced in code analysed is justified here as this function is part of main().
 <justification end>
 Author: Neeraj Gupta
 Reviewer: Gurpreet kohli
*/
void draw_home_screen(void)
{
    UTFT_setColor__rgb(BLACK);
    UTFT_fillRect(display_val_0, display_val_0, display_val_320, display_val_240);
    write_surgical_mode_tft();
    write_profile_string_on_tft();
    write_saturation_level_tft();
    draw_saturation_status_tft();
    write_zoom_tft();
    draw_zoom_status_tft();
    return;
}

/**
 * @brief Draws the LED brightness level on the TFT display.
 * @details This function sets up the visual representation of the current LED brightness
 * setting on a TFT display. It utilizes a font and colors for optimal visibility and 
 * displays the intensity value based on the variable `led_intensity`. Each possible value
 * corresponds to a specific case that prints the respective brightness level.
 *
 * - Sets the font to a larger size using `UTFT_setFont(big_font)` for better readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for contrast.
 * - Clears a specific area of the display to ensure it starts with a blank slate by calling
 *   `UTFT_print_No_Deg()` with a blank string.
 * - A switch-case structure determines which brightness value to display based on the current
 *   `led_intensity` value.
 * - Each case prints a specific brightness value ranging from 00 to 100, formatted with two 
 *   leading spaces, to the designated display coordinates using `UTFT_print_No_Deg()`.
 * - The default case serves as a placeholder for error handling; it could log an error or manage
 *   unexpected values, though currently does nothing.
 *
 * This function effectively provides the user with a visual indication of the LED brightness level.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()`.
 * @risk Limited error handling is present; unexpected `led_intensity` values are not managed 
 * directly, potentially leading to confusion. Additional error handling could be beneficial.
 * @req TFT_BRIGHTNESS_DISPLAY: This function provides the C code to display the LED brightness
 * level on the TFT in the lighting control system.
 */


void draw_ls_brightness_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("                               ", display_val_70, display_val_210);

    switch (led_intensity)
    {
        case value_zero:
        {
            UTFT_print_No_Deg(" 00", display_val_130, display_val_210);
            break;
        }

        case value_five:
        {
            UTFT_print_No_Deg(" 05", display_val_130, display_val_210);
            break;
        }

        case value_ten:
        {
            UTFT_print_No_Deg(" 10", display_val_130, display_val_210);
            break;
        }

        case value_fifteen:
        {
            UTFT_print_No_Deg(" 15", display_val_130, display_val_210);
            break;
        }

        case value_twenty:
        {
            UTFT_print_No_Deg(" 20", display_val_130, display_val_210);
            break;
        }

        case value_twenty_five:
        {
            UTFT_print_No_Deg(" 25", display_val_130, display_val_210);
            break;
        }

        case value_thirty:
        {
            UTFT_print_No_Deg(" 30", display_val_130, display_val_210);
            break;
        }

        case value_thirty_five:
        {
            UTFT_print_No_Deg(" 35", display_val_130, display_val_210);
            break;
        }

        case value_forty:
        {
            UTFT_print_No_Deg(" 40", display_val_130, display_val_210);
            break;
        }

        case value_forty_five:
        {
            UTFT_print_No_Deg(" 45", display_val_130, display_val_210);
            break;
        }

        case value_fifty:
        {
            UTFT_print_No_Deg(" 50", display_val_130, display_val_210);
            break;
        }

        case value_fifty_five:
        {
            UTFT_print_No_Deg(" 55", display_val_130, display_val_210);
            break;
        }

        case value_sixty:
        {
            UTFT_print_No_Deg(" 60", display_val_130, display_val_210);
            break;
        }

        case value_sixty_five:
        {
            UTFT_print_No_Deg(" 65", display_val_130, display_val_210);
            break;
        }

        case value_seventy:
        {
            UTFT_print_No_Deg(" 70", display_val_130, display_val_210);
            break;
        }

        case value_seventy_five:
        {
            UTFT_print_No_Deg(" 75", display_val_130, display_val_210);
            break;
        }

        case value_eighty:
        {
            UTFT_print_No_Deg(" 80", display_val_130, display_val_210);
            break;
        }

        case value_eighty_five:
        {
            UTFT_print_No_Deg(" 85", display_val_130, display_val_210);
            break;
        }

        case value_ninety:
        {
            UTFT_print_No_Deg(" 90", display_val_130, display_val_210);
            break;
        }

        case value_ninety_five:
        {
            UTFT_print_No_Deg(" 95", display_val_130, display_val_210);
            break;
        }

        case value_one_hundred:
        {
            UTFT_print_No_Deg("100", display_val_130, display_val_210);
            break;
        }

        default:
        {
            // Log error or handle unexpected value
            break;
        }
    }

    return;
}

/**
 * @brief Draws the zoom status on the TFT display.
 * @details This function visually represents the current zoom setting on a TFT display.
 * It sets the font and colors for optimal visibility and displays the zoom option based on 
 * the variable `zoom_index`. Each defined zoom option corresponds to a specific case that 
 * prints the respective zoom level.
 *
 * - Sets the font to a larger size using `UTFT_setFont(big_font)` for enhanced readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for contrast.
 * - Clears a specific area of the display to ensure it starts with a blank slate by calling 
 *   `UTFT_print_No_Deg()` with a blank string.
 * - A switch-case structure determines which zoom option to display based on the current 
 *   `zoom_index` value.
 * - Each case prints a specific zoom status, such as "ZOOM OFF" or "ZOOM 2.0", to the 
 *   designated display coordinates using `UTFT_print_No_Deg()`.
 * - The default case serves as a placeholder for error handling; it could log an error or 
 *   manage unexpected values, though currently does nothing.
 *
 * This function effectively provides the user with a visual indication of the current zoom 
 * level in the system.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()`.
 * @risk Limited error handling is present; unexpected `zoom_index` values are not managed 
 * directly, potentially leading to confusion. Additional error handling could be beneficial.
 * @req TFT_ZOOM_STATUS_DISPLAY: This function provides the C code to display the zoom status
 * on the TFT in the camera control unit.
 */


void draw_zoom_status_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("                               ", display_val_60, display_val_210);

    switch (zoom_index)
    {
        case ZOOM_OPTION1:
        {
            UTFT_print_No_Deg("ZOOM OFF", display_val_85, display_val_210);
            break;
        }

        case ZOOM_OPTION2:
        {
            UTFT_print_No_Deg("ZOOM 1.5", display_val_85, display_val_210);
            break;
        }

        case ZOOM_OPTION3:
        {
            UTFT_print_No_Deg("ZOOM 2.0", display_val_85, display_val_210);
            break;
        }

        case ZOOM_OPTION4:
        {
            UTFT_print_No_Deg("ZOOM 2.5", display_val_85, display_val_210);
            break;
        }

        default:
        {
            // In case of an invalid value
            // Log error or handle unexpected value
            break;
        }
    }

    return;
}

/**
 * @brief Renders the "Saturation Level" label on the TFT display.
 * @details This function configures the display properties to render the saturation level 
 * label effectively. It sets the appropriate font, text color, and background color, 
 * followed by printing the label at a specified location on the TFT screen.
 *
 * - Utilizes `BigFont` to enhance the label's readability.
 * - Sets the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "Saturation Level" at the coordinates (35, 92) to indicate the section.
 *
 * This function aims to visually represent the saturation level section for the user on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()` for rendering.
 * @risk There is no error handling implemented; should any of the display functions fail, the 
 * label may not be rendered correctly. It is advisable to implement error handling for display functions.
 * @req TFT_SATURATION_LEVEL_DISPLAY: This function provides the C code to display the saturation 
 * level label on the TFT in the camera control unit.
 */
  
void write_saturation_level_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb( FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("Saturation Level", display_val_35, display_val_92);
    return;
}

 /**
 * @brief Displays the "Sharpness" label on the TFT display.
 * @details This function configures the display properties for rendering the sharpness label. 
 * It first fills a rectangular area to create a clean background, sets the font and colors, 
 * and finally prints the "Sharpness" label at a specified position on the TFT screen.
 *
 * - Sets the drawing color to BLACK to ensure the rectangle blends with the background.
 * - Fills a rectangular area defined by the coordinates (display_val_20, display_val_171) 
 *   to (display_val_300, display_val_230) to clear previous content.
 * - Sets the font to `big_font` for improved visibility of the label.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "Sharpness" at the coordinates (80, 180) to indicate the section.
 *
 * This function serves to visually identify the sharpness setting section for the user on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setColor__rgb()`, `UTFT_fillRect()`, 
 * `UTFT_setFont()`, `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()` for rendering.
 * @risk There is no error handling implemented; if any of the display functions fail, the label 
 * may not be rendered as intended. It is advisable to implement error handling for display functions.
 * @req TFT_SHARPNESS_DISPLAY: This function provides the C code to display the sharpness label 
 * on the TFT in the camera control unit.
 */
 
 
void write_sharpness_tft(void)
{
    UTFT_setColor__rgb(BLACK);
    UTFT_fillRect(display_val_20, display_val_171, display_val_300,
                  display_val_230);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb( FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("Sharpness", display_val_80, display_val_180);
    return;
}

/**
 * @brief Displays the "EXIT" label on the TFT display.
 * @details This function sets up the display properties for rendering the exit menu label. 
 * It first fills a rectangular area with a solid color to ensure a clean background, then 
 * configures the font and colors, and finally prints the "EXIT" label at a specified position 
 * on the TFT screen.
 *
 * - Sets the drawing color to BLACK to create a cohesive background with the display.
 * - Fills a rectangular area defined by the coordinates (display_val_20, display_val_171) 
 *   to (display_val_300, display_val_230) to clear any previous content.
 * - Sets the font to `big_font` for better visibility of the label.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "EXIT" at the coordinates (120, 180) to indicate the exit action.
 *
 * This function visually indicates the exit option for the user on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setColor__rgb()`, `UTFT_fillRect()`, 
 * `UTFT_setFont()`, `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()` for rendering.
 * @risk There is no error handling implemented; if any of the display functions fail, the label 
 * may not render as intended. It is advisable to implement error handling for display functions.
 * @req TFT_EXIT_MENU_DISPLAY: This function provides the C code to display the exit label 
 * on the TFT in the camera control unit.
 */

static inline void write_exit_menu_tft(void)
{   
    UTFT_setColor__rgb(BLACK);
    UTFT_fillRect(display_val_20, display_val_171, display_val_300, display_val_230);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb( FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("EXIT", display_val_120, display_val_180);
    return;
}

/**
 * @brief Displays the "Enhancement" label on the TFT display.
 * @details This function configures the display properties to render the enhancement label. 
 * It starts by clearing a specific area of the display and then sets the font and colors 
 * before printing the "Enhancement" label at a designated position on the TFT screen.
 *
 * - Clears a section of the display by printing a blank string at the coordinates 
 *   (display_val_20, display_val_92).
 * - Sets the drawing color to BLACK to ensure the subsequent rectangle blends seamlessly with the background.
 * - Fills a rectangular area defined by the coordinates (display_val_20, display_val_171) 
 *   to (display_val_300, display_val_230) to eliminate any previous content.
 * - Sets the font to `big_font` for improved label visibility.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "Enhancement" at the coordinates (74, 92) to indicate the section.
 *
 * This function serves to visually identify the enhancement setting section for the user on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`, `UTFT_setColor__rgb()`, 
 * `UTFT_fillRect()`, `UTFT_setFont()`, `UTFT_setBackColor__rgb()` for rendering.
 * @risk There is no error handling implemented; if any of the display functions fail, the label 
 * may not render as intended. It is advisable to implement error handling for display functions.
 * @req TFT_ENHANCEMENT_DISPLAY: This function provides the C code to display the enhancement label 
 * on the TFT in the camera control unit.
 */

void write_enhancement_tft(void)
{
    UTFT_print_No_Deg("                               ", display_val_20,
                      display_val_92);
    UTFT_setColor__rgb(BLACK);
    UTFT_fillRect(display_val_20, display_val_171, display_val_300,
                  display_val_230);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb( FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("Enhancement", display_val_74, display_val_92);
    return;
}

/**
 * @brief Displays the "Factory Reset" label on the TFT display.
 * @details This function sets up the display properties for rendering the factory reset label. 
 * It first clears a specific area on the display and then configures the font and colors 
 * before printing the "Factory Reset" label at a designated position on the TFT screen.
 *
 * - Clears a section of the display by printing a blank string at the coordinates 
 *   (display_val_20, display_val_92).
 * - Sets the drawing color to BLACK to ensure that the following rectangle blends with the background.
 * - Fills a rectangular area defined by the coordinates (display_val_20, display_val_171) 
 *   to (display_val_300, display_val_230) to remove any previous content.
 * - Sets the font to `big_font` for enhanced visibility of the label.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "Factory Reset" at the coordinates (60, 92) to indicate the section.
 *
 * This function visually identifies the factory reset option for the user on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`, `UTFT_setColor__rgb()`, 
 * `UTFT_fillRect()`, `UTFT_setFont()`, `UTFT_setBackColor__rgb()` for rendering.
 * @risk There is no error handling implemented; if any of the display functions fail, the label 
 * may not render as intended. It is advisable to implement error handling for display functions.
 * @req TFT_FACTORY_RESET_DISPLAY: This function provides the C code to display the factory reset label 
 * on the TFT in the camera control unit.
 */
 
 
void write_factory_reset_tft(void)
{
    UTFT_print_No_Deg("                               ", display_val_20, display_val_92);
    UTFT_setColor__rgb(BLACK);
    UTFT_fillRect(display_val_20, display_val_171, display_val_300, display_val_230);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb( FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("Factory Reset", display_val_60, display_val_92);
    return;     
} 

/**
 * @brief Displays the "ZOOM" label on the TFT display.
 * @details This function configures the display properties for rendering the zoom label. 
 * It starts by clearing a specific area on the display and then sets the font and colors 
 * before printing the "ZOOM" label at a designated position on the TFT screen.
 *
 * - Clears a section of the display by printing a blank string at the coordinates 
 *   (display_val_20, display_val_180).
 * - Sets the font to `big_font` for improved readability of the label.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "ZOOM" at the coordinates (115, 180) to indicate the zoom section.
 *
 * This function serves to visually identify the zoom setting section for the user on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`, `UTFT_setFont()`, 
 * `UTFT_setColor__rgb()`, and `UTFT_setBackColor__rgb()` for rendering.
 * @risk There is no error handling implemented; if any of the display functions fail, the label 
 * may not render as intended. It is advisable to implement error handling for display functions.
 * @req TFT_ZOOM_DISPLAY: This function provides the C code to display the zoom label 
 * on the TFT in the camera control unit.
 */
 
 
void write_zoom_tft(void)
{
    UTFT_print_No_Deg("                    ", display_val_20, display_val_180);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("ZOOM", display_val_115, display_val_180);
    return;
}

/**
 * @brief Displays the "Surgical Mode" label on the TFT display.
 * @details This function sets up the display properties for rendering the surgical mode label. 
 * It begins by filling specific rectangular areas with colors to create a clean background, 
 * then configures the font and colors before printing the "Surgical Mode" label at a designated position 
 * on the TFT screen.
 *
 * - Sets the drawing color to SILVER and fills a rectangle defined by the coordinates 
 *   (display_val_8, display_val_70) to (display_val_315, display_val_72) to create a header area.
 * - Fills another rectangle with the same color defined by the coordinates 
 *   (display_val_8, display_val_155) to (display_val_315, display_val_157) for additional formatting.
 * - Sets the font to `big_font` for enhanced readability of the label.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "Surgical Mode" at the coordinates (60, 12) to indicate the section.
 * - Changes the font to `arial_bold` and sets the text color to KHAKI and background to DARK_SLATE_GRAY,
 *   preparing for potential subsequent text rendering (though no additional text is rendered in this function).
 *
 * This function visually identifies the surgical mode section for the user on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setColor__rgb()`, `UTFT_fillRect()`, 
 * `UTFT_setFont()`, and `UTFT_print_No_Deg()` for rendering.
 * @risk There is no error handling implemented; if any of the display functions fail, the label 
 * may not render as intended. It is advisable to implement error handling for display functions.
 * @req TFT_SURGICAL_MODE_DISPLAY: This function provides the C code to display the surgical mode label 
 * on the TFT in the camera control unit.
 */

void write_surgical_mode_tft(void)
{
    UTFT_setColor__rgb(SILVER);
    UTFT_fillRect(display_val_8, display_val_70, display_val_315, display_val_72);
    UTFT_fillRect(display_val_8, display_val_155, display_val_315, display_val_157);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb( FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("Surgical Mode", display_val_60, display_val_12);
    UTFT_setFont(arial_bold);
    UTFT_setColor__rgb( KHAKI);
    UTFT_setBackColor__rgb(DARK_SLATE_GRAY);
    return;
}


/**
 * @brief Draws round rectangles on the TFT display based on the specified index.
 * @details This function uses the provided index to determine which round rectangles 
 * to draw and their respective colors. It utilizes a switch-case structure to handle 
 * different cases, each corresponding to a specific index value. The function draws 
 * three round rectangles, changing their colors according to the active index.
 *
 * - For each case, the function sets the drawing color using `UTFT_setColor__rgb()`
 *   before calling `UTFT_drawRoundRect()` to draw the rectangles.
 * - The first rectangle is always drawn at the coordinates (display_val_35, display_val_10) 
 *   to (display_val_290, display_val_30).
 * - The second rectangle is drawn at the coordinates (display_val_35, display_val_90) 
 *   to (display_val_290, display_val_110).
 * - The third rectangle is drawn at (display_val_35, display_val_175) 
 *   to (display_val_290, display_val_200).
 * - The color of the rectangles varies based on the active index:
 *   - `value_one`: The first rectangle is LIME_GREEN, the second and third are BLACK.
 *   - `value_two`: The second rectangle is LIME_GREEN, the first and third are BLACK.
 *   - `value_three`: The third rectangle is LIME_GREEN, the first and second are BLACK.
 *   - `value_zero`: All rectangles are drawn in BLACK.
 * - The default case serves as a placeholder for error handling; it could log an error or 
 *   manage unexpected values, though currently does nothing.
 *
 * This function effectively provides visual feedback through colored round rectangles 
 * based on the specified index.
 *
 * @param[in] index An integer value that determines which round rectangles to draw 
 * and their colors.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setColor__rgb()` and `UTFT_drawRoundRect()`.
 * @risk There is no error handling for invalid index values beyond the default case; 
 * if an unexpected index is passed, it may not render as intended. Additional error handling 
 * could be beneficial.
 * @req TFT_ROUND_RECTANGLE_DISPLAY: This function provides the C code to draw round rectangles 
 * on the TFT in the camera control unit.
 */ 
 
 
void draw_round_rectangle_tft(const uint8_t index)
{
    switch (index)
    {
        case value_one:
        {
            UTFT_setColor__rgb(LIME_GREEN);
            UTFT_drawRoundRect(display_val_35, display_val_10, display_val_290, display_val_30);

            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_90, display_val_290, display_val_110);
            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_175, display_val_290, display_val_200);
            break;
        }

        case value_two:
        {
            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_10, display_val_290, display_val_30);

            UTFT_setColor__rgb(LIME_GREEN);
            UTFT_drawRoundRect(display_val_35, display_val_90, display_val_290, display_val_110);
            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_175, display_val_290, display_val_200);
            break;
        }

        case value_three:
        {
            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_10, display_val_290, display_val_30);

            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_90, display_val_290, display_val_110);
            UTFT_setColor__rgb(LIME_GREEN);
            UTFT_drawRoundRect(display_val_35, display_val_175, display_val_290, display_val_200);
            break;
        }

        case value_zero:
        {
            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_10, display_val_290, display_val_30);

            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_90, display_val_290, display_val_110);
            UTFT_setColor__rgb(BLACK);
            UTFT_drawRoundRect(display_val_35, display_val_175, display_val_290, display_val_200);
            break;
        }

        default:
        {
            // In case of an invalid value
            // Log error or handle unexpected value
            break;
        }
    }

    return;
}

/**
 * @brief Displays the enhancement mode on the TFT display.
 * @details This function configures the display properties for rendering the current 
 * enhancement mode based on the value of `enhmode_index`. It first sets up the font, 
 * text color, and background color, and then prints the appropriate enhancement mode label 
 * at a specified position on the TFT screen.
 *
 * - Sets the font to `big_font` for improved readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Clears a section of the display by printing a blank string at the coordinates 
 *   (display_val_70, display_val_120) to ensure a clean background.
 * - A switch-case structure determines which enhancement mode to display based on the 
 *   current `enhmode_index` value:
 *     - `ENHANCE_RED`: Displays "Red" at the coordinates (130, 120).
 *     - `ENHANCE_YELLOW`: Displays "Yellow" at the coordinates (110, 120).
 *     - `ENHANCE_RED_YELLOW`: Displays "R & Y" at the coordinates (110, 120).
 * - The default case does nothing and could serve as a placeholder for future error handling.
 *
 * This function effectively provides the user with a visual indication of the current 
 * enhancement mode on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()`.
 * @risk There is no error handling for unexpected `enhmode_index` values; if an invalid 
 * index is encountered, it may result in no output. Implementing additional error handling 
 * could enhance robustness.
 * @req TFT_ENH_MODE_DISPLAY: This function provides the C code to display the enhancement mode 
 * on the TFT in the camera control unit.
 */
 
void write_enhmode_on_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);

    UTFT_print_No_Deg("                               ", display_val_70, display_val_120);

    switch (enhmode_index)
    {
        case ENHANCE_RED:
        {
            UTFT_print_No_Deg("Red", display_val_130, display_val_120);
            break;
        }

        case ENHANCE_YELLOW:
        {
            UTFT_print_No_Deg("Yellow", display_val_110, display_val_120);
            break;
        }

        case ENHANCE_RED_YELLOW:
        {
            UTFT_print_No_Deg("R & Y", display_val_110, display_val_120);
            break;
        }

        default:
        {
            break;
        }
    }

    return;
}

/**
 * @brief Displays the sharpness level on the TFT display.
 * @details This function sets up the display properties to render the current sharpness level, 
 * adjusting the output based on the value of `shp_index`. It first configures the font, text color, 
 * and background color, then clears a section of the display before printing the appropriate sharpness 
 * level label at a designated position on the TFT screen.
 *
 * - Sets the font to `big_font` for enhanced readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Clears a specific area of the display by printing a blank string at the coordinates 
 *   (display_val_60, display_val_210) to ensure a clean background.
 * - Checks if `profile_index` equals `PROFILE5`; if true, sets `shp_index` to `SHARPNESSOFF`.
 * - A switch-case structure determines which sharpness level to display based on the 
 *   current `shp_index` value:
 *     - `SHARPNESSOFF`: Displays "OFF" at the coordinates (120, 210).
 *     - `SOFT`: Displays "SOFT" at the coordinates (115, 210).
 *     - `SHARP`: Displays "SHARP" at the coordinates (110, 210).
 *     - `SHARPEST`: Displays "SHARPEST" at the coordinates (85, 210).
 * - The default case serves as a placeholder for error handling; it could log an error or 
 *   manage unexpected values, though currently does nothing.
 *
 * This function provides the user with a visual indication of the current sharpness level 
 * on the display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()`.
 * @risk There is no error handling for unexpected `shp_index` values; if an invalid 
 * index is encountered, it may lead to no output. Implementing additional error handling 
 * could enhance robustness.
 * @req TFT_SHARPNESS_LEVEL_DISPLAY: This function provides the C code to display the sharpness level 
 * on the TFT in the camera control unit.
 */


void write_sharpness_level_on_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);

    UTFT_print_No_Deg("                               ", display_val_60, display_val_210);

    if (profile_index == PROFILE5) 
    {
        shp_index = SHARPNESSOFF;          
    }
    
    switch (shp_index)
    {
        case SHARPNESSOFF:
        {
            UTFT_print_No_Deg("OFF", display_val_120, display_val_210);
            break;
        }

        case SOFT:
        {
            UTFT_print_No_Deg("SOFT", display_val_115, display_val_210);
            break;
        }

        case SHARP:
        {
            UTFT_print_No_Deg("SHARP", display_val_110, display_val_210);
            break;
        }

        case SHARPEST:
        {
            UTFT_print_No_Deg("SHARPEST", display_val_85, display_val_210);
            break;
        }

        default:
        {
            // Log error or handle unexpected value
            break;
        }
    }

    return;
}

/**
 * @brief Draws the saturation status on the TFT display.
 * @details This function configures the display properties to render the saturation status 
 * based on the current saturation level indicated by `stu_index`. It first sets the font, 
 * text color, and background color, then clears a section of the display before determining 
 * whether to draw a low or high saturation status indicator.
 *
 * - Sets the font to `big_font` for improved readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Clears a specific area of the display by printing a blank string at the coordinates 
 *   (display_val_10, display_val_120) to ensure a clean background.
 * - Checks if `stu_index` is less than or equal to `COLORLEVEL16`:
 *     - If true, calls `draw_saturation_status_low()` to render a low saturation status indicator.
 *     - If false, calls `draw_saturation_status_high()` to render a high saturation status indicator.
 *
 * This function provides a visual representation of the current saturation status on the display,
 * adapting the output based on the saturation level.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, `UTFT_print_No_Deg()`, `draw_saturation_status_low()`, 
 * and `draw_saturation_status_high()`.
 * @risk There is no error handling for unexpected values in `stu_index`; if an invalid 
 * index is encountered, it may lead to incorrect rendering. Implementing additional error 
 * handling could enhance robustness.
 * @req TFT_SATURATION_STATUS_DISPLAY: This function provides the C code to display the saturation 
 * status on the TFT in the camera control unit.
 */


void draw_saturation_status_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("                               ", display_val_10, display_val_120);
    if (stu_index <= COLORLEVEL16) 
    {
        draw_saturation_status_low();
    }
    else 
    {
        draw_saturation_status_high();
    }
}


/**
 * @brief Draws the low saturation status on the TFT display.
 * @details This function displays the current low saturation level based on the value of 
 * `stu_index`. It utilizes a switch-case structure to map the saturation index to its 
 * corresponding representation, printing the format "XX/34" for each color level.
 *
 * - Uses a switch-case to determine the current value of `stu_index`.
 * - Each case corresponds to a specific color level (from COLORLEVEL0 to COLORLEVEL16), 
 *   printing the saturation status at the coordinates (display_val_110, display_val_120).
 * - The output format is "XX/34", where XX represents the current color level.
 * - The default case is a placeholder for any unexpected values; currently, it does nothing.
 *
 * This function effectively communicates the current low saturation status to the user 
 * through the TFT display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`.
 * @risk There is no error handling for unexpected values in `stu_index`; if an invalid 
 * index is encountered, no output will be generated. Implementing additional error 
 * handling could improve robustness.
 * @req TFT_LOW_SATURATION_STATUS_DISPLAY: This function provides the C code to display 
 * the low saturation status on the TFT in the camera control unit.
 */



void draw_saturation_status_low(void)
{
    switch (stu_index)
    {
        case COLORLEVEL0:
        {
            UTFT_print_No_Deg("00/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL1:
        {
            UTFT_print_No_Deg("01/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL2:
        {
            UTFT_print_No_Deg("02/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL3:
        {
            UTFT_print_No_Deg("03/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL4:
        {
            UTFT_print_No_Deg("04/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL5:
        {
            UTFT_print_No_Deg("05/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL6:
        {
            UTFT_print_No_Deg("06/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL7:
        {
            UTFT_print_No_Deg("07/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL8:
        {
            UTFT_print_No_Deg("08/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL9:
        {
            UTFT_print_No_Deg("09/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL10:
        {
            UTFT_print_No_Deg("10/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL11:
        {
            UTFT_print_No_Deg("11/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL12:
        {
            UTFT_print_No_Deg("12/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL13:
        {
            UTFT_print_No_Deg("13/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL14:
        {
            UTFT_print_No_Deg("14/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL15:
        {
            UTFT_print_No_Deg("15/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL16:
        {
            UTFT_print_No_Deg("16/34", display_val_110, display_val_120);
            break;
        }
        default:
        {
            break;
        }
    }
    return;
}


/**
 * @brief Draws the high saturation status on the TFT display.
 * @details This function displays the current high saturation level based on the value of 
 * `stu_index`. It uses a switch-case structure to map the saturation index to its 
 * corresponding representation, printing the format "XX/34" for each color level from 
 * COLORLEVEL17 to COLORLEVEL34.
 *
 * - Uses a switch-case to determine the current value of `stu_index`.
 * - Each case corresponds to a specific color level (from COLORLEVEL17 to COLORLEVEL34), 
 *   printing the saturation status at the coordinates (display_val_110, display_val_120).
 * - The output format is "XX/34", where XX represents the current color level.
 * - The default case is a placeholder for any unexpected values; currently, it does nothing.
 *
 * This function effectively communicates the current high saturation status to the user 
 * through the TFT display.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function directly modifies the TFT display.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`.
 * @risk There is no error handling for unexpected values in `stu_index`; if an invalid 
 * index is encountered, no output will be generated. Implementing additional error 
 * handling could improve robustness.
 * @req TFT_HIGH_SATURATION_STATUS_DISPLAY: This function provides the C code to display 
 * the high saturation status on the TFT in the camera control unit.
 */
 

void draw_saturation_status_high(void)
{
    switch (stu_index)
    {
        case COLORLEVEL17:
        {
            UTFT_print_No_Deg("17/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL18:
        {
            UTFT_print_No_Deg("18/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL19:
        {
            UTFT_print_No_Deg("19/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL20:
        {
            UTFT_print_No_Deg("20/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL21:
        {
            UTFT_print_No_Deg("21/34", display_val_110, display_val_120);
            break;
        }

        case COLORLEVEL22:
        {
            UTFT_print_No_Deg("22/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL23:
        {
            UTFT_print_No_Deg("23/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL24:
        {
            UTFT_print_No_Deg("24/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL25:
        {
            UTFT_print_No_Deg("25/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL26:
        {
            UTFT_print_No_Deg("26/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL27:
        {
            UTFT_print_No_Deg("27/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL28:
        {
            UTFT_print_No_Deg("28/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL29:
        {
            UTFT_print_No_Deg("29/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL30:
        {
            UTFT_print_No_Deg("30/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL31:
        {
            UTFT_print_No_Deg("31/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL32:
        {
            UTFT_print_No_Deg("32/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL33:
        {
            UTFT_print_No_Deg("33/34", display_val_110, display_val_120);
            break;
        }
        case COLORLEVEL34:
        {
            UTFT_print_No_Deg("34/34", display_val_110, display_val_120);
            break;
        }
        default:
        {
            break;
        }
    }
    return;
}

/**
 * @brief Displays the "WHITE BALANCE" label on the TFT display.
 * @details This function sets up the display properties for rendering the white balance label.
 * It clears specific areas of the display and configures the font, text color, and background 
 * color before printing the label at designated coordinates.
 *
 * - Clears the area at coordinates (display_val_20, display_val_12) and (display_val_20, display_val_45) 
 *   to ensure a clean slate for the label.
 * - Sets the font to `big_font` for enhanced readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the label "WHITE BALANCE" at the coordinates (display_val_60, display_val_12).
 *
 * This function visually indicates the white balance setting on the display for the user.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`, `UTFT_setFont()`, 
 * `UTFT_setColor__rgb()`, and `UTFT_setBackColor__rgb()`.
 * @risk No error handling is present; if any of the display functions fail, the label may not 
 * render as intended. Proper error handling for display functions is recommended.
 * @req TFT_WHITE_BALANCE_DISPLAY: This function provides the C code to display the white 
 * balance label on the TFT in the camera control unit.
 */
 
 
void write_auto_balance_tft(void)
{
    UTFT_print_No_Deg("                    ",  display_val_20, display_val_12);
    UTFT_print_No_Deg("                    ",  display_val_20, display_val_45);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("WHITE BALANCE", display_val_60, display_val_12);
    return;
}

/**
 * @brief Displays the "WB processing...." status on the TFT display.
 * @details This function sets up the display properties for rendering the white balance processing 
 * status message. It clears a specific area of the display and configures the font, text color, 
 * and background color before printing the status message at designated coordinates.
 *
 * - Clears the area at coordinates (display_val_20, display_val_45) to ensure a clean slate 
 *   for the status message.
 * - Sets the font to `big_font` for enhanced readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the status message "WB processing...." at the coordinates (display_val_60, display_val_45).
 *
 * This function visually indicates to the user that the white balance processing is underway.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`, `UTFT_setFont()`, 
 * `UTFT_setColor__rgb()`, and `UTFT_setBackColor__rgb()`.
 * @risk No error handling is present; if any of the display functions fail, the status message may 
 * not render as intended. Proper error handling for display functions is recommended.
 * @req TFT_WB_PROCESSING_DISPLAY: This function provides the C code to display the white balance 
 * processing status on the TFT in the camera control unit.
 */

void write_auto_balance_process_tft(void)
{
    UTFT_print_No_Deg("                    ",  display_val_20, display_val_45);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("WB processing....", display_val_60, display_val_45);
    return;
}

/**
 * @brief Displays the "WB Okay!" status on the TFT display.
 * @details This function sets up the display properties for rendering the confirmation message 
 * indicating successful white balance adjustment. It clears a specific area of the display and 
 * configures the font, text color, and background color before printing the message at designated 
 * coordinates.
 *
 * - Clears the area at coordinates (display_val_20, display_val_45) to ensure a clean slate 
 *   for the confirmation message.
 * - Sets the font to `big_font` for enhanced readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the message "WB Okay!" at the coordinates (display_val_60, display_val_45).
 *
 * This function visually indicates to the user that the white balance adjustment has been successfully 
 * completed.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`, `UTFT_setFont()`, 
 * `UTFT_setColor__rgb()`, and `UTFT_setBackColor__rgb()`.
 * @risk No error handling is present; if any of the display functions fail, the confirmation message 
 * may not render as intended. Proper error handling for display functions is recommended.
 * @req TFT_WB_OKAY_DISPLAY: This function provides the C code to display the white balance confirmation 
 * message on the TFT in the camera control unit.
 */
 
 
void write_auto_balance_wb_okay_tft(void)
{
    UTFT_print_No_Deg("                    ",  display_val_20, display_val_45);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("WB Okay!", display_val_60, display_val_45);
    return;
}

/**
 * @brief Displays the "WB NOT GOOD" status on the TFT display.
 * @details This function sets up the display properties for rendering the warning message 
 * indicating an unsuccessful white balance adjustment. It clears a specific area of the display 
 * and configures the font, text color, and background color before printing the message at designated 
 * coordinates.
 *
 * - Clears the area at coordinates (display_val_20, display_val_45) to ensure a clean slate 
 *   for the warning message.
 * - Sets the font to `big_font` for enhanced readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Prints the message "WB NOT GOOD" at the coordinates (display_val_60, display_val_45).
 *
 * This function visually alerts the user that the white balance adjustment has not been successful.
 *
 * @param[in] None This function does not accept any parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_print_No_Deg()`, `UTFT_setFont()`, 
 * `UTFT_setColor__rgb()`, and `UTFT_setBackColor__rgb()`.
 * @risk No error handling is present; if any of the display functions fail, the warning message 
 * may not render as intended. Proper error handling for display functions is recommended.
 * @req TFT_WB_NOT_GOOD_DISPLAY: This function provides the C code to display the white balance 
 * failure message on the TFT in the camera control unit.
 */
 
 
void write_auto_balance_wb_ng_tft(void)
{
    UTFT_print_No_Deg("                    ",  display_val_20, display_val_45);
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("WB NOT GOOD", display_val_60, display_val_45);
    return;
}

/**
 * @brief Displays the current profile string on the TFT display.
 * @details This function configures the display properties for rendering the active profile 
 * based on the `profile_index`. It sets the font, text color, and background color, then 
 * prints the corresponding profile name at the specified position on the TFT screen.
 *
 * - Sets the font to `big_font` for improved readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Clears a specific area of the display to prepare for the new profile name by calling 
 *   `UTFT_print_No_Deg()` with a blank string.
 * - A switch-case structure determines which profile string to display based on the current 
 *   `profile_index` value.
 * - Each case prints the respective profile name (e.g., "LAP 10", "ENT") at designated 
 *   coordinates using `UTFT_print_No_Deg()`.
 * - The default case serves as a placeholder for error handling, which could log an error or 
 *   manage unexpected values, though it currently does nothing.
 *
 * This function effectively informs the user of the currently active profile on the display.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()`.
 * @risk Limited error handling is present; unexpected `profile_index` values are not managed 
 * directly, potentially leading to confusion. Additional error handling could be beneficial.
 * @req TFT_PROFILE_DISPLAY: This function provides the C code to display the current profile 
 * name on the TFT in the camera control unit.
 */
 
 
 
void write_profile_string_on_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);

    UTFT_print_No_Deg("                               ", display_val_60, display_val_45);

    switch (profile_index)
    {
        case PROFILE1:
        {
            UTFT_print_No_Deg("LAP 10", display_val_110, display_val_45);
            break;
        }

        case PROFILE2:
        {
            UTFT_print_No_Deg("LAP 5", display_val_110, display_val_45);
            break;
        }

        case PROFILE3:
        {
            UTFT_print_No_Deg("ENT", display_val_130, display_val_45);
            break;
        }

        case PROFILE4:
        {
            UTFT_print_No_Deg("GYN/URO", display_val_100, display_val_45);
            break;
        }

        case PROFILE5:
        {
            UTFT_print_No_Deg("FLEX", display_val_130, display_val_45);
            break;
        }

        default:
        {
            // Handle unexpected value of profile_index
            break;
        }
    }

    return;
}


/**
 * @brief Displays the status of the factory reset on the TFT display.
 * @details This function sets up the display properties for rendering the factory reset 
 * status based on the `factory_rst_index`. It configures the font, text color, and 
 * background color, then prepares to display the current factory reset status at a 
 * specified position on the TFT screen.
 *
 * - Sets the font to `big_font` for enhanced readability.
 * - Configures the text color to FLORAL_WHITE and the background color to BLACK for high contrast.
 * - Clears a specific area of the display to prepare for the new status by calling 
 *   `UTFT_print_No_Deg()` with a blank string.
 * - A switch-case structure determines the current factory reset status based on the 
 *   `factory_rst_index` value.
 * - The `YES` and `NO` cases are placeholders for future implementations, currently doing 
 *   nothing.
 * - The default case serves as a placeholder for error handling but currently has no functionality.
 *
 * This function is intended to provide visual feedback regarding the factory reset status 
 * on the display.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_setFont()`, `UTFT_setColor__rgb()`, 
 * `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()`.
 * @risk Limited error handling is present; unexpected `factory_rst_index` values are not managed 
 * directly, potentially leading to confusion. Additional error handling could be beneficial.
 * @req TFT_FACTORY_RESET_STATUS_DISPLAY: This function provides the C code to display the 
 * current factory reset status on the TFT in the camera control unit.
 */



void draw_factory_reset_status_tft(void)
{
    UTFT_setFont(big_font);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);

    UTFT_print_No_Deg("                               ", display_val_60, display_val_120);

    switch (factory_rst_index)
    {
        case NO:
        {
            break;
        }

        case YES:
        {
            break;
        }

        default:
        {
            break;
        }
    }

    return;
}

/**
 * @brief Displays the factory reset screen on the TFT display.
 * @details This function sets up the TFT display to show a message indicating that a 
 * factory reset is currently in progress. It configures the display properties such as 
 * color and font, fills the screen with a background color, and prints status messages 
 * at specified positions.
 *
 * - Sets the background color to BLACK and fills the entire display area to clear any 
 * previous content.
 * - Configures the text color to WHITE for high visibility against the black background.
 * - Sets the font to `groteskbold_16x32` for optimal readability.
 * - Displays the message "FACTORY RESET" at coordinates (45, 50).
 * - Displays "UNDER PROGRESS" at coordinates (45, 100) to indicate the ongoing process.
 * - Displays "PLEASE WAIT..." at coordinates (45, 150) to inform the user of the wait time.
 *
 * This function provides visual feedback to the user during the factory reset process.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_setColor__rgb()`, `UTFT_setBackColor__rgb()`, 
 * `UTFT_fillRect()`, `UTFT_setFont()`, and `UTFT_print_No_Deg()`.
 * @risk No error handling is present; if any display functions fail, the messages may not render as intended. 
 * Proper error handling for display functions is recommended.
 * @req TFT_FACTORY_RESET_SCREEN_DISPLAY: This function provides the C code to display the 
 * factory reset status on the TFT in the camera control unit.
 */

 

void factory_reset_screen(void)
{
    UTFT_setColor__rgb(BLACK);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_fillRect(display_val_0, display_val_0, display_val_320, display_val_240);
    UTFT_setColor__rgb(WHITE);
    UTFT_setFont(groteskbold_16x32);
    UTFT_print_No_Deg("FACTORY RESET", display_val_45, display_val_50); 
    UTFT_print_No_Deg("UNDER PROGRESS", display_val_45, display_val_100);
    UTFT_print_No_Deg("PLEASE WAIT...", display_val_45, display_val_150);
    return;
}

/**
 * @brief Displays a confirmation screen for factory reset.
 * @details This function sets up the TFT display to prompt the user to confirm the 
 * factory reset action. It provides instructions on how to proceed with the reset or 
 * cancel the operation. The screen is cleared before displaying the confirmation 
 * messages, which are shown in a user-friendly format.
 *
 * - Sets the background color to BLACK and fills the entire display area to ensure 
 * any previous content is cleared.
 * - Configures the text color to FLORAL_WHITE for good contrast against the black 
 * background.
 * - Displays instructions to press the arrow keys for either confirming or canceling 
 * the factory reset:
 *   - "<<-PRESS ARROW UP" at (15, 12) for initiating the factory reset.
 *   - "FOR FACTORY RESET" at (15, 45) to clarify the previous instruction.
 *   - "<<-PRESS ARROW DOWN" at (15, 180) for canceling the operation.
 *   - "FOR CANCEL" at (15, 210) to provide further clarity.
 *
 * The function then enters a loop, continuously checking the state of GPIO pins 
 * corresponding to the arrow buttons. If the UP arrow button is pressed, it 
 * executes the factory reset procedure; if the DOWN arrow button is pressed, it 
 * waits before returning to a previous state.
 *
 * This function is essential for user interaction during the factory reset process.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @dependency Relies on display functions such as `UTFT_setColor__rgb()`, 
 * `UTFT_fillRect()`, `UTFT_setBackColor__rgb()`, and `UTFT_print_No_Deg()`.
 * @risk This function contains infinite loop checks that could stall if not properly handled.
 * Proper error handling for GPIO checks is recommended.
 * @req TFT_FACTORY_RESET_CONFIRM_SCREEN: This function provides the C code to 
 * display a confirmation for factory reset on the TFT in the camera control unit.
 */


void factory_reset_confirm_screen(void)
{
    UTFT_setColor__rgb(BLACK);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_fillRect(display_val_0, display_val_0, display_val_320, display_val_240);
    UTFT_setColor__rgb(FLORAL_WHITE);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_print_No_Deg("<<-PRESS ARROW UP", display_val_15, display_val_12);
    UTFT_print_No_Deg(" FOR FACTORY RESET", display_val_15, display_val_45);
    UTFT_print_No_Deg("<<-PRESS ARROW DOWN", display_val_15, display_val_180);
    UTFT_print_No_Deg(" FOR CANCEL", display_val_15, display_val_210);
    
    /* LDRA_EXCLUDE 440 S
     <justification start>
     MISRA 440 S violation is justified here as Cast from integral type to pointer in source detected by LDRA.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    
    /* LDRA_EXCLUDE 28 D
     <justification start>
     MISRA 28 D violation Potentially infinite loop found is justified here as this is necessary to prevent false triggering.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    
    while ((LL_GPIO_IsInputPinSet(port_c_tft, (uint32_t)LL_GPIO_PIN_4) != pin_is_low) && 
           (LL_GPIO_IsInputPinSet(port_b_tft, (uint32_t)LL_GPIO_PIN_0) != pin_is_low))
    {
        // Do nothing......
    }

    /* LDRA_EXCLUDE 440 S
     <justification start>
     MISRA 440 S violation is justified here as Cast from integral type to pointer in source detected by LDRA.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
            
    if ((LL_GPIO_IsInputPinSet(port_c_tft, (uint32_t)LL_GPIO_PIN_4) == pin_is_low))
    {
        factory_reset_screen();
        apply_factory_reset_profile();
        initialization_screen();
        HAL_Delay(delay_time_ms_11000);
        clear_screen();
        feed_camera_status();
        back_switch_functionality();
    }

    /* LDRA_EXCLUDE 440 S
     <justification start>
     MISRA 440 S violation is justified here as Cast from integral type to pointer in source detected by LDRA.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
        
    if ((LL_GPIO_IsInputPinSet(port_b_tft, (uint32_t)LL_GPIO_PIN_0) == pin_is_low))
    {
        HAL_Delay(delay_time_ms_1000);
        clear_screen();
        back_switch_functionality();
    }

    return;
}

/**
 * @brief Clears the entire TFT display screen.
 * @details This function sets the background color to BLACK and fills the entire 
 * display area to effectively clear any previous content. It ensures that the screen 
 * is blank and ready for new information or graphics to be drawn.
 *
 * - Sets the drawing color to BLACK using `UTFT_setColor__rgb()`.
 * - Sets the background color to BLACK using `UTFT_setBackColor__rgb()`.
 * - Fills the rectangle covering the entire display area (from coordinates (0, 0) 
 * to (320, 240)) with the black color using `UTFT_fillRect()`.
 *
 * This function is crucial for initializing the display or preparing it for new 
 * content, ensuring no remnants of previous displays affect the user experience.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies the TFT display directly.
 * @req TFT_CLEAR_SCREEN: This function is part of the graphics utility for the 
 * camera control unit to manage display states.
 */



void clear_screen(void)
{
    UTFT_setColor__rgb(BLACK);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_fillRect(display_val_0, display_val_0, display_val_320, display_val_240);
    return;
}

/**
 * @brief Cycles through the saturation color levels in the submenu.
 * @details This function updates the `stu_index` variable to the next color level 
 * in the saturation menu. It ensures that when the maximum saturation level is 
 * reached (COLORLEVEL34), the index wraps around to COLORLEVEL0. This provides 
 * a seamless cycling effect through the available saturation levels.
 *
 * The saturation levels are defined from COLORLEVEL0 to COLORLEVEL34, and each 
 * case in the switch statement increments the `stu_index` to the next level. 
 * When the maximum level is exceeded, it resets to the first level.
 *
 * - If `stu_index` is COLORLEVEL34, it wraps around to COLORLEVEL0.
 * - The function handles invalid states by resetting `stu_index` to COLORLEVEL0.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies 
 * `stu_index` directly.
 * @req COLORLEVEL_CYCLE: This function is essential for managing saturation 
 * settings in the graphical interface.
 */



void sct_submenu_saturation_isf(void)
{
    switch (stu_index)
    {
        case COLORLEVEL0:
        {
            stu_index = COLORLEVEL1;
            break;
        }
        case COLORLEVEL1:
        {
            stu_index = COLORLEVEL2;
            break;
        }
        case COLORLEVEL2:
        {
            stu_index = COLORLEVEL3;
            break;
        }
        case COLORLEVEL3:
        {
            stu_index = COLORLEVEL4;
            break;
        }
        case COLORLEVEL4:
        {
            stu_index = COLORLEVEL5;
            break;
        }
        case COLORLEVEL5:
        {
            stu_index = COLORLEVEL6;
            break;
        }
        case COLORLEVEL6:
        {
            stu_index = COLORLEVEL7;
            break;
        }
        case COLORLEVEL7:
        {
            stu_index = COLORLEVEL8;
            break;
        }
        case COLORLEVEL8:
        {
            stu_index = COLORLEVEL9;
            break;
        }
        case COLORLEVEL9:
        {
            stu_index = COLORLEVEL10;
            break;
        }
        case COLORLEVEL10:
        {
            stu_index = COLORLEVEL11;
            break;
        }
        case COLORLEVEL11:
        {
            stu_index = COLORLEVEL12;
            break;
        }
        case COLORLEVEL12:
        {
            stu_index = COLORLEVEL13;
            break;
        }
        case COLORLEVEL13:
        {
            stu_index = COLORLEVEL14;
            break;
        }
        case COLORLEVEL14:
        {
            stu_index = COLORLEVEL15;
            break;
        }
        case COLORLEVEL15:
        {
            stu_index = COLORLEVEL16;
            break;
        }
        case COLORLEVEL16:
        {
            stu_index = COLORLEVEL17;
            break;
        }
        case COLORLEVEL17:
        {
            stu_index = COLORLEVEL18;
            break;
        }
        case COLORLEVEL18:
        {
            stu_index = COLORLEVEL19;
            break;
        }
        case COLORLEVEL19:
        {
            stu_index = COLORLEVEL20;
            break;
        }
        case COLORLEVEL20:
        {
            stu_index = COLORLEVEL21;
            break;
        }
        case COLORLEVEL21:
        {
            stu_index = COLORLEVEL22;
            break;
        }
        case COLORLEVEL22:
        {
            stu_index = COLORLEVEL23;
            break;
        }
        case COLORLEVEL23:
        {
            stu_index = COLORLEVEL24;
            break;
        }
        case COLORLEVEL24:
        {
            stu_index = COLORLEVEL25;
            break;
        }
        case COLORLEVEL25:
        {
            stu_index = COLORLEVEL26;
            break;
        }
        case COLORLEVEL26:
        {
            stu_index = COLORLEVEL27;
            break;
        }
        case COLORLEVEL27:
        {
            stu_index = COLORLEVEL28;
            break;
        }
        case COLORLEVEL28:
        {
            stu_index = COLORLEVEL29;
            break;
        }
        case COLORLEVEL29:
        {
            stu_index = COLORLEVEL30;
            break;
        }
        case COLORLEVEL30:
        {
            stu_index = COLORLEVEL31;
            break;
        }
        case COLORLEVEL31:
        {
            stu_index = COLORLEVEL32;
            break;
        }
        case COLORLEVEL32:
        {
            stu_index = COLORLEVEL33;
            break;
        }
        case COLORLEVEL33:
        {
            stu_index = COLORLEVEL34;
            break;
        }
        case COLORLEVEL34:
        {
            stu_index = COLORLEVEL0;
            break;
        }
        default:
        {
            stu_index = COLORLEVEL0;
            break; 
        }
    }
}

/**
 * @brief Cycles through the saturation color levels in reverse order.
 * @details This function updates the `stu_index` variable to the previous color 
 * level in the saturation menu. It allows the user to decrement through the 
 * saturation levels defined from COLORLEVEL0 to COLORLEVEL34. 
 * When the minimum level is reached (COLORLEVEL0), it wraps around to 
 * COLORLEVEL34, creating a seamless cycling effect.
 *
 * The function uses a switch statement to decrement the `stu_index` for each 
 * color level. If `stu_index` is at COLORLEVEL0, it wraps around to COLORLEVEL34.
 *
 * - If `stu_index` is COLORLEVEL0, it wraps around to COLORLEVEL34.
 * - The function also handles invalid states by resetting `stu_index` to 
 * COLORLEVEL0.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies 
 * `stu_index` directly.
 * @req COLORLEVEL_CYCLE: This function is essential for managing saturation 
 * settings in the graphical interface.
 */

void sct_submenu_saturation_dsf(void)
{
    switch (stu_index)
    {
        case COLORLEVEL34:
        {
            stu_index = COLORLEVEL33;
            break;
        }
        case COLORLEVEL33:
        {
            stu_index = COLORLEVEL32;
            break;
        }
        case COLORLEVEL32:
        {
            stu_index = COLORLEVEL31;
            break;
        }
        case COLORLEVEL31:
        {
            stu_index = COLORLEVEL30;
            break;
        }
        case COLORLEVEL30:
        {
            stu_index = COLORLEVEL29;
            break;
        }
        case COLORLEVEL29:
        {
            stu_index = COLORLEVEL28;
            break;
        }
        case COLORLEVEL28:
        {
            stu_index = COLORLEVEL27;
            break;
        }
        case COLORLEVEL27:
        {
            stu_index = COLORLEVEL26;
            break;
        }
        case COLORLEVEL26:
        {
            stu_index = COLORLEVEL25;
            break;
        }
        case COLORLEVEL25:
        {
            stu_index = COLORLEVEL24;
            break;
        }
        case COLORLEVEL24:
        {
            stu_index = COLORLEVEL23;
            break;
        }
        case COLORLEVEL23:
        {
            stu_index = COLORLEVEL22;
            break;
        }
        case COLORLEVEL22:
        {
            stu_index = COLORLEVEL21;
            break;
        }
        case COLORLEVEL21:
        {
            stu_index = COLORLEVEL20;
            break;
        }
        case COLORLEVEL20:
        {
            stu_index = COLORLEVEL19;
            break;
        }
        case COLORLEVEL19:
        {
            stu_index = COLORLEVEL18;
            break;
        }
        case COLORLEVEL18:
        {
            stu_index = COLORLEVEL17;
            break;
        }
        case COLORLEVEL17:
        {
            stu_index = COLORLEVEL16;
            break;
        }
        case COLORLEVEL16:
        {
            stu_index = COLORLEVEL15;
            break;
        }
        case COLORLEVEL15:
        {
            stu_index = COLORLEVEL14;
            break;
        }
        case COLORLEVEL14:
        {
            stu_index = COLORLEVEL13;
            break;
        }
        case COLORLEVEL13:
        {
            stu_index = COLORLEVEL12;
            break;
        }
        case COLORLEVEL12:
        {
            stu_index = COLORLEVEL11;
            break;
        }
        case COLORLEVEL11:
        {
            stu_index = COLORLEVEL10;
            break;
        }
        case COLORLEVEL10:
        {
            stu_index = COLORLEVEL9;
            break;
        }
        case COLORLEVEL9:
        {
            stu_index = COLORLEVEL8;
            break;
        }
        case COLORLEVEL8:
        {
            stu_index = COLORLEVEL7;
            break;
        }
        case COLORLEVEL7:
        {
            stu_index = COLORLEVEL6;
            break;
        }
        case COLORLEVEL6:
        {
            stu_index = COLORLEVEL5;
            break;
        }
        case COLORLEVEL5:
        {
            stu_index = COLORLEVEL4;
            break;
        }
        case COLORLEVEL4:
        {
            stu_index = COLORLEVEL3;
            break;
        }
        case COLORLEVEL3:
        {
            stu_index = COLORLEVEL2;
            break;
        }
        case COLORLEVEL2:
        {
            stu_index = COLORLEVEL1;
            break;
        }
        case COLORLEVEL1:
        {
            stu_index = COLORLEVEL0;
            break;
        }
        case COLORLEVEL0:
        {
            stu_index = COLORLEVEL34;
            break;
        }
        default:
        {
            stu_index = COLORLEVEL0;
            break;
        }
    }
}

/**
 * @brief Cycles through the profile settings in a specific order.
 * @details This function updates the `profile_index` variable to the next 
 * profile setting. It allows the user to increment through the profiles defined 
 * from PROFILE1 to PROFILE5. When the maximum profile (PROFILE5) is reached, 
 * it wraps around to PROFILE1, creating a seamless cycling effect.
 *
 * The function uses a switch statement to increment the `profile_index` for 
 * each profile. If `profile_index` is at PROFILE5, it wraps around to 
 * PROFILE1. This function ensures that an invalid state resets the index to 
 * PROFILE1.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies 
 * `profile_index` directly.
 * @req PROFILE_CYCLE: This function is essential for managing profile settings 
 * in the graphical interface.
 */


void sct_submenu_profile_isf(void)
{
    switch (profile_index)
    {
        case PROFILE1:
        {
            profile_index = PROFILE2;
            break;
        }
        case PROFILE2:
        {
            profile_index = PROFILE3;
            break;
        }
        case PROFILE3:
        {
            profile_index = PROFILE4;
            break;
        }
        case PROFILE4:
        {
            profile_index = PROFILE5;
            break;
        }
        case PROFILE5:
        {
            profile_index = PROFILE1;
            break;
        }
        default:
        {
            profile_index = PROFILE1;
            break; 
        }
    }
}

/**
 * @brief Cycles through the zoom settings in a specific order.
 * @details This function updates the `zoom_index` variable to the next zoom 
 * option defined from ZOOM_OPTION1 to ZOOM_OPTION4. When the maximum zoom 
 * option (ZOOM_OPTION4) is reached, it wraps around to ZOOM_OPTION1, allowing 
 * for continuous cycling through the zoom settings.
 *
 * The function uses a switch statement to increment the `zoom_index` for each 
 * zoom option. If the `zoom_index` is at ZOOM_OPTION4, it wraps around to 
 * ZOOM_OPTION1. This ensures that an invalid state does not affect the cycling 
 * of zoom options.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies 
 * `zoom_index` directly.
 * @req ZOOM_CYCLE: This function is essential for managing zoom settings 
 * within the graphical interface.
 */


void sct_submenu_zoom_isf(void)
{
    switch (zoom_index)
    {
        case ZOOM_OPTION1:
        {
            zoom_index = ZOOM_OPTION2;
            break;
        }
        case ZOOM_OPTION2:
        {
            zoom_index = ZOOM_OPTION3;
            break;
        }
        case ZOOM_OPTION3:
        {
            zoom_index = ZOOM_OPTION4;
            break;
        }
        case ZOOM_OPTION4:
        {
            zoom_index = ZOOM_OPTION1;
            break;
        }
        default:
        {
            break; 
        }
    }
}

/**
 * @brief Cycles through the enhancement modes.
 * @details This function updates the `enhmode_index` to the next enhancement 
 * setting defined as ENHANCE_RED, ENHANCE_YELLOW, and ENHANCE_RED_YELLOW. 
 * When the last enhancement mode (ENHANCE_RED_YELLOW) is reached, it wraps 
 * around to the first mode (ENHANCE_RED), allowing continuous cycling through 
 * the enhancement options.
 *
 * The function employs a switch statement to update the `enhmode_index` based 
 * on the current enhancement mode. If the `enhmode_index` is in an unexpected 
 * state, it defaults to ENHANCE_RED.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies 
 * `enhmode_index` directly.
 * @req ENHANCEMENT_CYCLE: This function is essential for managing enhancement 
 * settings within the graphical interface.
 */

    
void sct_submenu_enhancement_isf(void)
{
    switch (enhmode_index)
    {
        case ENHANCE_RED:
        {
            enhmode_index = ENHANCE_YELLOW;
            break;
        }
        case ENHANCE_YELLOW:
        {
            enhmode_index = ENHANCE_RED_YELLOW;
            break;
        }
        case ENHANCE_RED_YELLOW:
        {
            enhmode_index = ENHANCE_RED;
            break;
        }
        default:
        {
            enhmode_index = ENHANCE_RED;
            break; 
        }
    }
}


/**
 * @brief Cycles through the sharpness settings.
 * @details This function updates the `shp_index` to the next sharpness level, 
 * defined as SHARPNESSOFF, SOFT, SHARP, and SHARPEST. When the last setting 
 * (SHARPEST) is reached, it wraps around to the first setting (SHARPNESSOFF), 
 * allowing continuous cycling through the sharpness options.
 *
 * The function uses a switch statement to determine the current sharpness level 
 * and updates `shp_index` accordingly. If the `shp_index` is in an unexpected 
 * state, it defaults to SHARPNESSOFF.
 *
 * @param[in] None This function does not accept parameters.
 * @param[out] None No output parameters are produced; the function modifies 
 * `shp_index` directly.
 * @req SHARPNESS_CYCLE: This function is essential for managing sharpness 
 * settings within the graphical interface.
 */


void sct_submenu_sharpness_isf(void)
{
    switch (shp_index)
    {
        case SHARPNESSOFF:
        {
            shp_index = SOFT;
            break;
        }
        case SOFT:
        {
            shp_index = SHARP;
            break;
        }
        case SHARP:
        {
            shp_index = SHARPEST;
            break;
        }
        case SHARPEST:
        {
            shp_index = SHARPNESSOFF;
            break;
        }
        default:
        {
            shp_index = SHARPNESSOFF;
            break; 
        }
    }
}
