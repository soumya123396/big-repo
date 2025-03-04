/* USER CODE BEGIN Header */
/** 
 * @file    print_on_screen_support.c
 * @brief   This file provides the c code for Prominent Functions to print menu on surgical monitor:
 *          print_onScreen,PrintColumn,DeleteColumn,DeleteScreen,detect_ls_command,detect_command_serial_receive,
 *          show_MainMenu,point_toOption,deletepoint_toOption,scroll_throughMenu,DeleteSelection,perform_Enhancement,
 *          show_zoomLevel,show_saturationLevel,show_PROFstatus,show_sharpnessLevel,show_enhancementLevel,
 *          show_enhancementMode,perform_profileStatus,perform_WhiteBalance,perform_saturationLevel,
 *          perform_zoomLevel,perform_sharpnessLevel,perform_Enhancement_mode,perform_Factory_Reset,print_PROFstatus,    
 *          print_WBstatus,print_SHPstatus,print_ENHstatus,print_ENHmode,print_FRZstatus,print_ZOOMstatus,print_STUstatus,
 *          Ask_profStat,Ask_enhModeStat,Ask_enhStat,Ask_wbStat,Ask_stuStat,Ask_shpStat,Ask_zmStat,Ask_allStatuses,          
 *          show_lsbrightnesLevel,increase_LSbrightness,decrease_LSbrightness,Apply_Factory_Reset_Profile  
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
#include "usart.h"
#include <stdbool.h>
#include "strings_for_camera.h"
#include "camera_menu_support.h"
#include "display_tft_support.h"
#include "print_on_screen_support.h"
#include "serial_receive_support.h"

static const int32_t row_1 = 1;
static const int32_t row_2 = 2;
static const int32_t row_3 = 3;
static const int32_t column_1 = 1;
static const int32_t delete_col_val_1  = 1;

static const int32_t delete_sel_val_1  = 1;
static const int32_t delete_sel_val_2  = 2;
static const int32_t delete_sel_val_3  = 3;
static const int32_t delete_sel_val_5  = 5;
static const int32_t delete_sel_val_10 = 10;

static const uint8_t val_zero = 0U;
static const uint8_t val_one = 1U;
static const uint8_t val_two = 2U;
static const uint8_t val_three = 3U;
static const uint8_t val_five = 5U;
static const uint8_t val_ten = 10U;
static const uint8_t val_fifteen = 15U;
static const uint8_t val_twenty = 20U;
static const uint8_t val_twenty_five = 25U;
static const uint8_t val_thirty = 30U;
static const uint8_t val_thirty_five = 35U;
static const uint8_t val_forty = 40U;
static const uint8_t val_forty_five = 45U;
static const uint8_t val_fifty = 50U;
static const uint8_t val_fifty_five = 55U;
static const uint8_t val_sixty = 60U;
static const uint8_t val_sixty_five = 65U;
static const uint8_t val_seventy = 70U;
static const uint8_t val_seventy_five = 75U;
static const uint8_t val_eighty = 80U;
static const uint8_t val_eighty_five = 85U;
static const uint8_t val_ninety = 90U;
static const uint8_t val_ninety_five = 95U;
static const uint8_t val_one_hundred = 100U;

static size_t const null_value = 0U;
static const uint8_t max_attempts = 11U;

static const uint32_t ll_delay_ms_750 = 750U;
static const uint32_t ll_delay_ms_1000 = 1000U;
static const uint32_t delay_time_50_ms = 50U;
static const uint32_t delay_time_350_ms = 350U;
static const uint32_t delay_time_500_ms = 500U;
static const uint32_t delay_time_1000_ms = 1000U;
static const uint32_t delay_time_3000_ms = 3000U;
static const uint32_t delay_time_7000_ms = 7000U;

/* LDRA_EXCLUDE 26 D
   <justification start>
   MISRA 26 D violation Variable should be defined once in only one file is justified here as this variable "index_rec" is used in multiple files.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
uint32_t index_rec = val_zero;

/* LDRA_EXCLUDE 26 D
   <justification start>
   MISRA 26 D violation Variable should be defined once in only one file is justified here as this variable "ls_index_rec" is used in multiple files.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
uint32_t ls_index_rec = val_zero;

/* LDRA_EXCLUDE 26 D
   <justification start>
   MISRA 26 D violation Variable should be defined once in only one file is justified here as this variable "led_intensity" is used in multiple files.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
uint32_t led_intensity = val_zero;

/* LDRA_EXCLUDE 26 D
   <justification start>
   MISRA 26 D violation Variable should be defined once in only one file is justified here as this variable "buffer_to_receive_via_usart" is used in multiple files.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
CHAR buffer_to_receive_via_usart[USART_BUFFER_SIZE] = {0};

/* LDRA_EXCLUDE 26 D
   <justification start>
   MISRA 26 D violation Variable should be defined once in only one file is justified here as this variable "buffer_to_receive_via_ls" is used in multiple files.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
uint8_t buffer_to_receive_via_ls[LS_BUFFER_SIZE] = {0};

/**
 * @brief Increases the brightness of the light source.
 * @details Sends a command to increase the light intensity to the light source. This function is triggered by pressing the 'ARROW UP' button on the camera head.
 * @dependency Relies on the `print_onScreen` functions for visual feedback.
 * @req INC_LS_SW: This function requires increases the brightness of the light source.
 */

void increase_ls_brightness(void)
{
    Serial_UART2Send("*1");
    return;
}

/**
 * @brief Decreases the brightness of the light source.
 * @details Sends a command to decrease the light intensity to the light source. This function is triggered by pressing the 'ARROW DOWN' button on the camera head.
 * @dependency Relies on the `print_onScreen` functions for visual feedback.
 * @req DEC_LS_SW: This function requires decreases the brightness of the light source. 
 */

void decrease_ls_brightness(void)
{
    Serial_UART2Send("*2");
    return;
}

 /**
 * @brief Controls the positioning of the navigation arrows in the surgical monitor's menu.
 * @details This function manages the display of navigation arrows (`>>`) within the menu shown on the surgical monitor. It responds to user interactions, specifically the 'ARROW UP' and 'ARROW DOWN' button presses on the camera head, by moving the arrows to indicate the currently selected menu option. Depending on the current menu state (`mainMenuIndex`), the function updates the position of the arrows and modifies the menu items' visual state.
 * 
 * The function handles the following menu options:
 * - **WHITEBALANCE_OPTION:** Removes the arrows from columns 1, lines 7 and 3, and places them on column 1, line 2.
 * - **SHARPNESS_OPTION:** Removes the arrows from columns 1, lines 2 and 4, and places them on column 1, line 3.
 * - **PROFILE_OPTION:** Removes the arrows from columns 1, lines 3 and 5, and places them on column 1, line 4.
 * - **ENHANCEMENT_OPTION:** Removes the arrows from various columns and lines, including 3->line 4, 4->line 4, 1->line 4, 1->line 6, and places them on column 1, line 5.
 * - **ZOOM_OPTION:** Removes the arrows from column 1, lines 5 and 7, and places them on column 1, line 6.
 * - **SATURATION_OPTION:** Removes the arrows from column 1, lines 6 and 2, and places them on column 1, line 7.
 * - **WBCONFIRM_OPTION:** Removes the arrows from column 1, line 2, and column 3, line 2; then places them on column 2, line 2. Additionally, displays "Confirm" and "Cancel" options on the monitor.
 * - **WBCANCEL_OPTION:** Removes the arrows from column 2, line 2, and places them on column 3, line 2.
 * - **SHARPNESS_LEVEL:** Adjusts arrows and text at column 3, line 3, displaying the sharpness level.
 * - **PROFILE_SELECTION:** Updates arrows and selection text for profile options on column 3, line 4.
 * - **ENHANCEMENT_SELECTION:** Modifies arrows and displays the enhancement mode on column 3, line 5.
 * - **ENHANCEMENT_ON:** Updates the arrows and displays "ENH ON" and "ENH OFF" states on column 3, line 5.
 * - **ENHANCEMENT_OFF:** Similar to `ENHANCEMENT_ON`, but moves the arrows to the "ENH OFF" option.
 * - **ZOOM_LEVEL:** Adjusts arrows and displays the zoom level on column 3, line 6.
 * - **SATURATION_LEVEL:** Updates the arrows and displays the saturation level on column 3, line 7.
 * - **LS_BRIGHTNESS_LEVEL:** Adjusts brightness settings on column 3, line 10 and may clear specific lines based on the `menuStat` being `HOMESCREEN`.
 * 
 * @dependency Relies on the `print_onScreen` function to update the display with the new arrow positions and text.
 * @risk No specific risks identified.
 * @req UI_CONFIG_MIRR_MONITOR_SW: the HMI software shall mirror the settings selected via CCU LCD display on Digital Display Monitor in case the menu is left open on display monitor.
 **/
 
void scroll_through_menu(void)
{
    if (menu_state != HOMESCREEN)
    {
        switch (main_menu_index)
        {
            case WHITEBALANCE_OPTION:
            {
                white_balance_option_function();
                break;
            }
            case SHARPNESS_OPTION:
            {
                sharpness_option_function();
                break;
            }
            case PROFILE_OPTION:
            {
                profile_option_function();
                break;
            }
            case ENHANCEMENT_OPTION:
            {
                enhancement_option_function();
                break;
            }
            case ZOOM_OPTION:
            {
                zoom_option_function();
                break;
            }
            case SATURATION_OPTION:
            {
                saturation_option_function();
                break;
            }
            case GAIN_OPTION:
            {
                break;
            }
            case GAINICG_OPTION:
            {
                break;
            }
            case LS_BRIGHTNESS_OPTION:
            {
                ls_brightness_option_function();
                break;
            }
            case WBCONFIRM_OPTION:
            {
                wb_confirm_option_function();
                break;
            }
            case WBCANCEL_OPTION:
            {
                wb_cancel_option_function();
                break;
            }
            case SHARPNESS_LEVEL:
            {
                sharpness_level_function();
                break;
            }
            case PROFILE_SELECTION:
            {
                profile_selection_function();
                break;
            }
            case ENHANCEMENT_SELECTION:
            {
                enhancement_selection_function();
                break;
            }
            case ENHANCEMENT_ON:
            {
                enhancement_on_function();
                break;
            }
            case ENHANCEMENT_OFF:
            {
                enhancement_off_function();
                break;
            }
            case ZOOM_LEVEL:
            {
                /* Update display for zoom level option */
                delete_point_to_option(PointToC1Line6Address);
                point_to_option(PointToC3Line6Address);
                print_on_screen(Column2Line6Address, Write_Level);
                show_zoom_level();
                break;
            }
            case SATURATION_LEVEL:
            {
                /* Update display for saturation level option */
                delete_point_to_option(PointToC1Line7Address);
                point_to_option(PointToC3Line7Address);
                print_on_screen(Column2Line7Address, Write_Level);
                show_saturation_level();
                break;
            }
            case GAIN_LEVEL:
            {
                /* No operation defined for gain level option */
                break;
            }
            case GAINICG_LEVEL:
            {
                /* No operation defined for gain ICG level option */
                break;
            }
            case LS_BRIGHTNESS_LEVEL:
            {
                /* Update display for LS brightness level option */
                delete_selection(delete_sel_val_10, delete_sel_val_3);
                delete_point_to_option(PointToC1Line10Address);
                point_to_option(PointToC3Line10Address);
                show_ls_brightnes_level();
                break;
            }
            case CHIPMODE_SELECTION:
            {
                /* No operation defined for chip mode selection option */
                break;
            }
            default:
            {
                /* Handle unexpected values */
                break;
            }
        }
    }
    else
    {
        /* Clear specific selections and columns if on HOMESCREEN */
        if (menu_state == IN_MAINMENU)
        {
            delete_selection(delete_sel_val_1, delete_sel_val_2);
            delete_selection(delete_sel_val_1, delete_sel_val_3);         
        }  
    }
    return;
}

/**
 * @brief Displays the current enhancement mode status on the screen.
 * @details Checks the `enhmodeIndex` value and displays the corresponding enhancement mode (Red, Yellow, or Red-Yellow) using the `print_onScreen` function.
 * @dependency Relies on the `print_onScreen` function to display the enhancement mode status.
 * @req SH_ENH_MODE_SW: This function provides c code to print enhancement mode on Column3Line5Address.  
 */
 
static inline void show_enhancement_mode(void)
{
    /* Check the enhancement mode index and display the corresponding enhancement mode status */
    switch (enhmode_index)
    {
        case ENHANCE_RED:
        {
            /* Display Red Enhancement */
            print_on_screen(Column3Line5Address, Write_Red_Enhanced);
            break;
        }

        case ENHANCE_YELLOW:
        {
            /* Display Yellow Enhancement */
            print_on_screen(Column3Line5Address, Write_Yellow_Enhanced);
            break;
        }

        case ENHANCE_RED_YELLOW:
        {
            /* Display Red-Yellow Enhancement */
            print_on_screen(Column3Line5Address, Write_RedYellow_Enhanced);
            break;
        }

        default:
        {
            /* Handle unexpected enhancement mode index */
            /* Optional: Print a default or error message */
            break;
        }
    }

    return;
}

/**
 * @brief Displays the current profile status on the screen.
 * @details Checks the `profIndex` value and displays the corresponding profile (Profile 1 to Profile 5) using the `print_onScreen` function.
 * @dependency Relies on the `print_onScreen` function to display the profile status.
 * @req SH_PRF_SW: This function provides c code to print surgical mode on Column3Line4Address.
 */
 
static inline void show_profile_status(void)
{
    /* Check the profile index and display the corresponding profile status */
    switch (profile_index)
    {
        case PROFILE1:
        {
            /* Display Profile 1 */
            print_on_screen(Column3Line4Address, Write_Profile_1);
            break;
        }

        case PROFILE2:
        {
            /* Display Profile 2 */
            print_on_screen(Column3Line4Address, Write_Profile_2);
            break;
        }

        case PROFILE3:
        {
            /* Display Profile 3 */
            print_on_screen(Column3Line4Address, Write_Profile_3);
            break;
        }

        case PROFILE4:
        {
            /* Display Profile 4 */
            print_on_screen(Column3Line4Address, Write_Profile_4);
            break;
        }

        case PROFILE5:
        {
            /* Display Profile 5 */
            print_on_screen(Column3Line4Address, Write_Profile_5);
            break;
        }

        default:
        {
            /* Handle unexpected profile index */
            /* Optional: Print a default or error message */
            break;
        }
    }

    return;
}


/**
 * @brief Displays the current sharpness level on the screen.
 * @details Checks the `shpIndex` value and displays the corresponding sharpness level (Off, Soft, Sharp, or Sharpest) using the `print_onScreen` function.
 * @dependency Relies on the `print_onScreen` function to display the sharpness level.
 * @req SH_SRP_LVL_SW: This function provides c code to print sharpness on Column3Line3Address.
 **/
 
static inline void show_sharpness_level(void)
{
    if (profile_index == PROFILE5)
    {
        shp_index = SHARPNESSOFF;          
    }
    /* Check the sharpness index and display the corresponding sharpness level */
    switch (shp_index)
    {
        case SHARPNESSOFF:
        {
            /* Display Sharpness Off */
            print_on_screen(Column3Line3Address, Write_SharpnessOff);
            break;
        }

        case SOFT:
        {
            /* Display Soft Sharpness */
            print_on_screen(Column3Line3Address, Write_Soft);
            break;
        }

        case SHARP:
        {
            /* Display Sharp Sharpness */
            print_on_screen(Column3Line3Address, Write_Sharp);
            break;
        }

        case SHARPEST:
        {
            /* Display Sharpest Sharpness */
            print_on_screen(Column3Line3Address, Write_Sharpest);
            break;
        }

        default:
        {
            /* Handle unexpected sharpness index values */
            /* Optional: Implement default behavior or error handling */
            break;
        }
    }

    return;
}


/**
 * @brief Displays the current zoom level on the screen.
 * @details Checks the `zmIndex` value and displays the corresponding zoom level (0 to 3) using the `print_onScreen` function.
 * @dependency Relies on the `print_onScreen` function to display the zoom level.
 * @req SH_ZM_SW: This function provides c code to print zoom on Column3Line6Address.
 */
 
static inline void show_zoom_level(void)
{
    /* Check the zoom index and display the corresponding zoom level */
    switch (zoom_index)
    {
        case ZOOM_OPTION1:
        {
            /* Display Zoom Level 0 */
            print_on_screen(Column3Line6Address, Write_Zoom_0);
            break;
        }

        case ZOOM_OPTION2:
        {
            /* Display Zoom Level 1 */
            print_on_screen(Column3Line6Address, Write_Zoom_1);
            break;
        }

        case ZOOM_OPTION3:
        {
            /* Display Zoom Level 2 */
            print_on_screen(Column3Line6Address, Write_Zoom_2);
            break;
        }

        case ZOOM_OPTION4:
        {
            /* Display Zoom Level 3 */
            print_on_screen(Column3Line6Address, Write_Zoom_3);
            break;
        }

        default:
        {
            /* Handle unexpected zoom index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}


/**
 * @brief Displays the current saturation level on the screen.
 * @details Checks the `stuIndex` value and displays the corresponding saturation level (0 to 34) using the `print_onScreen` function.
 * @dependency Relies on the `print_onScreen` function to display the saturation level.
 * @req SH_STU_LVL_SW: This function provides c code to print saturation on Column3Line7Address.
 **/
 
static inline void show_saturation_level(void)
{
    switch (stu_index)
    {
        case COLORLEVEL0:
        {
            print_on_screen(Column3Line7Address, Write_collevel0);
            break;
        }
        case COLORLEVEL1:
        {
            print_on_screen(Column3Line7Address, Write_collevel1);
            break;
        }
        case COLORLEVEL2:
        {
            print_on_screen(Column3Line7Address, Write_collevel2);
            break;
        }
        case COLORLEVEL3:
        {
            print_on_screen(Column3Line7Address, Write_collevel3);
            break;
        }
        case COLORLEVEL4:
        {
            print_on_screen(Column3Line7Address, Write_collevel4);
            break;
        }
        case COLORLEVEL5:
        {
            print_on_screen(Column3Line7Address, Write_collevel5);
            break;
        }
        case COLORLEVEL6:
        {
            print_on_screen(Column3Line7Address, Write_collevel6);
            break;
        }
        case COLORLEVEL7:
        {
            print_on_screen(Column3Line7Address, Write_collevel7);
            break;
        }
        case COLORLEVEL8:
        {
            print_on_screen(Column3Line7Address, Write_collevel8);
            break;
        }
        case COLORLEVEL9:
        {
            print_on_screen(Column3Line7Address, Write_collevel9);
            break;
        }
        case COLORLEVEL10:
        {
            print_on_screen(Column3Line7Address, Write_collevel10);
            break;
        }
        case COLORLEVEL11:
        {
            print_on_screen(Column3Line7Address, Write_collevel11);
            break;
        }
        case COLORLEVEL12:
        {
            print_on_screen(Column3Line7Address, Write_collevel12);
            break;
        }
        case COLORLEVEL13:
        {
            print_on_screen(Column3Line7Address, Write_collevel13);
            break;
        }
        case COLORLEVEL14:
        {
            print_on_screen(Column3Line7Address, Write_collevel14);
            break;
        }
        case COLORLEVEL15:
        {
            print_on_screen(Column3Line7Address, Write_collevel15);
            break;
        }
        case COLORLEVEL16:
        {
            print_on_screen(Column3Line7Address, Write_collevel16);
            break;
        }
        case COLORLEVEL17:
        {
            print_on_screen(Column3Line7Address, Write_collevel17);
            break;
        }
        case COLORLEVEL18:
        {
            print_on_screen(Column3Line7Address, Write_collevel18);
            break;
        }
        case COLORLEVEL19:
        {
            print_on_screen(Column3Line7Address, Write_collevel19);
            break;
        }
        case COLORLEVEL20:
        {
            print_on_screen(Column3Line7Address, Write_collevel20);
            break;
        }
        case COLORLEVEL21:
        {
            print_on_screen(Column3Line7Address, Write_collevel21);
            break;
        }
        case COLORLEVEL22:
        {
            print_on_screen(Column3Line7Address, Write_collevel22);
            break;
        }
        case COLORLEVEL23:
        {
            print_on_screen(Column3Line7Address, Write_collevel23);
            break;
        }
        case COLORLEVEL24:
        {
            print_on_screen(Column3Line7Address, Write_collevel24);
            break;
        }
        case COLORLEVEL25:
        {
            print_on_screen(Column3Line7Address, Write_collevel25);
            break;
        }
        case COLORLEVEL26:
        {
            print_on_screen(Column3Line7Address, Write_collevel26);
            break;
        }
        case COLORLEVEL27:
        {
            print_on_screen(Column3Line7Address, Write_collevel27);
            break;
        }
        case COLORLEVEL28:
        {
            print_on_screen(Column3Line7Address, Write_collevel28);
            break;
        }
        case COLORLEVEL29:
        {
            print_on_screen(Column3Line7Address, Write_collevel29);
            break;
        }
        case COLORLEVEL30:
        {
            print_on_screen(Column3Line7Address, Write_collevel30);
            break;
        }
        case COLORLEVEL31:
        {
            print_on_screen(Column3Line7Address, Write_collevel31);
            break;
        }
        case COLORLEVEL32:
        {
            print_on_screen(Column3Line7Address, Write_collevel32);
            break;
        }
        case COLORLEVEL33:
        {
            print_on_screen(Column3Line7Address, Write_collevel33);
            break;
        }

        case COLORLEVEL34:
        {
            print_on_screen(Column3Line7Address, Write_collevel34);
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
 * @brief Displays the current light source brightness level on the screen.
 * @details Checks the `led_intensity` value and displays the corresponding brightness level (0 to 100) using the `print_onScreen` function.
 * @dependency Relies on the `print_onScreen` function to display the brightness level.
 * @todo Consider adding error handling for unexpected `led_intensity` values, such as printing an error message or taking corrective action.
 * @req SH_LED_LVL_SW: This function provides c code to print saturation on Column3Line10Address.
 */
 
 
static inline void show_ls_brightnes_level(void)
{
    /* Check the led intensity level index and display the corresponding level */
    switch (led_intensity)
    {
        case val_zero:
        {
            /* Display led intensity level 0 */
            print_on_screen(Column3Line10Address, Write_Level_0);
            break;
        }

        case val_five:
        {
            /* Display led intensity level 05 */
            print_on_screen(Column3Line10Address, Write_Level_1);
            break;
        }

        case val_ten:
        {
            /* Display led intensity level 10 */
            print_on_screen(Column3Line10Address, Write_Level_2);
            break;
        }

        case val_fifteen:
        {
            /* Display led intensity level 15 */
            print_on_screen(Column3Line10Address, Write_Level_3);
            break;
        }

        case val_twenty:
        {
            /* Display led intensity level 20 */
            print_on_screen(Column3Line10Address, Write_Level_4);
            break;
        }

        case val_twenty_five:
        {
            /* Display led intensity level 25 */
            print_on_screen(Column3Line10Address, Write_Level_5);
            break;
        }

        case val_thirty:
        {
            /* Display led intensity level 30 */
            print_on_screen(Column3Line10Address, Write_Level_6);
            break;
        }

        case val_thirty_five:
        {
            /* Display led intensity level 35 */
            print_on_screen(Column3Line10Address, Write_Level_7);
            break;
        }

        case val_forty:
        {
            /* Display led intensity level 40 */
            print_on_screen(Column3Line10Address, Write_Level_8);
            break;
        }

        case val_forty_five:
        {
            /* Display led intensity level 45 */
            print_on_screen(Column3Line10Address, Write_Level_9);
            break;
        }

        case val_fifty:
        {
            /* Display led intensity level 50 */
            print_on_screen(Column3Line10Address, Write_Level_10);
            break;
        }

        case val_fifty_five:
        {
            /* Display led intensity level 55 */
            print_on_screen(Column3Line10Address, Write_Level_11);
            break;
        }

        case val_sixty:
        {
            /* Display led intensity level 60 */
            print_on_screen(Column3Line10Address, Write_Level_12);
            break;
        }

        case val_sixty_five:
        {
            /* Display led intensity level 65 */
            print_on_screen(Column3Line10Address, Write_Level_13);
            break;
        }

        case val_seventy:
        {
            /* Display led intensity level 70 */
            print_on_screen(Column3Line10Address, Write_Level_14);
            break;
        }

        case val_seventy_five:
        {
            /* Display led intensity level 75 */
            print_on_screen(Column3Line10Address, Write_Level_15);
            break;
        }

        case val_eighty:
        {
            /* Display led intensity level 80 */
            print_on_screen(Column3Line10Address, Write_Level_16);
            break;
        }

        case val_eighty_five:
        {
            /* Display led intensity level 85 */
            print_on_screen(Column3Line10Address, Write_Level_17);
            break;
        }

        case val_ninety:
        {
            /* Display led intensity level 90 */
            print_on_screen(Column3Line10Address, Write_Level_18);
            break;
        }

        case val_ninety_five:
        {
            /* Display led intensity level 95 */
            print_on_screen(Column3Line10Address, Write_Level_19);
            break;
        }

        case val_one_hundred:
        {
            /* Display led intensity level 100 */
            print_on_screen(Column3Line10Address, Write_Level_20);
            break;
        }

        default:
        {
            /* Handle unexpected led intensity level index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}

/**
 * @brief Draws a double arrow (>>) on the surgical monitor.
 * @details Draws the ">>" symbol at the specified address on the surgical monitor.
 * @param Address The memory address where the arrow should be drawn.
 * @dependency Relies on the `print_onScreen` function to display the arrow.
 * @req PT_OPTION_SW: This function provides c code to print double arrow (>>) on designated address. 
 */
 
static inline void point_to_option(constcharptr address)
{
    print_on_screen(address, Write_pointertoAddress);
    return;
}

/**
 * @brief Deletes two characters from the surgical monitor.
 * @details This function serves as an interface-level operation that removes two characters from the surgical monitor at the specified memory address provided by the user.
 * 
 * The function performs the following actions:
 * 1. **Character Deletion:** Removes two characters at the given address.
 * 2. **N/A:** No additional steps are involved.
 * 
 * @param[in] Address A pointer to the memory location in the surgical monitor from which two characters will be deleted.
 * @note This function is dependent on the `print_onScreen` function for proper execution.
 * @dependency This function relies on the `print_onScreen` function for its operation.
 * @risk No specific risks are associated with this function.
 * @req DL_OPTION_SW: This function provides c code to delete double arrow (>>) on designated address. 
 **/

static inline void delete_point_to_option(constcharptr address)
{
    print_on_screen(address, Delete2Characters);
    return;
}


/**
 * @brief Prints the white balance status to the surgical monitor.
 * @details This interface-level function displays the current white balance status on the surgical monitor. 
 * It checks the value of the `wbIndex` variable and prints the corresponding white balance status.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Evaluates the `wbIndex` variable to determine the current white balance.
 * 2. **Output:** Prints the white balance status to the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function is dependent on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the white balance status.
 * @risk No specific risks are associated with this function.
 * @req PT_WB_SW: This function provides c code to print white balance on C2Line1Address.
 **/
 
static inline void print_wb_status(void)
{
    /* Check the white balance level index and display the corresponding level */
    switch (wb_index)
    {
        case WBGOOD:
        {
            /* Display white balance good on screen */
            print_on_screen(PointToC2Line1Address, Write_WBOKAY);
            break;
        }

        case WBNOTGOOD:
        {
            /* Display white balance not good on screen */
            print_on_screen(PointToC2Line1Address, Write_WBNOTGOOD);
            break;
        }

        case WBINPROCESS:
        {
            /* Display white balance in process on screen */
            print_on_screen(PointToC2Line1Address, Write_WBINPROCESS);
            break;
        }

        default:
        {
            /* Handle unexpected white balance level index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}
/**
 * @brief Prints the sharpness status to the surgical monitor.
 * @details This interface-level function displays the current sharpness status on the surgical monitor. 
 * It checks the value of the `shpIndex` variable and prints the corresponding sharpness status.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Evaluates the `shpIndex` variable to determine the current sharpness.
 * 2. **Output:** Prints the sharpness status to the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function is dependent on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the sharpness status.
 * @risk No specific risks are associated with this function.
 * @req PT_SHP_SW: This function provides c code to print sharpness on C2Line1Address.
 **/
 
static inline void print_shp_status(void)
{
    if (profile_index == PROFILE5)
    {
        shp_index = SHARPNESSOFF;          
    }
    /* Check the Sharpness level index and display the corresponding level */
    switch (shp_index)
    {
        case SHARPNESSOFF:
        {
            /* Display Sharpness Off */
            print_on_screen(PointToC2Line1Address, Write_SharpnessOff);
            break;
        }

        case SOFT:
        {
            /* Display Soft Sharpness */
            print_on_screen(PointToC2Line1Address, Write_Soft);
            break;
        }

        case SHARP:
        {
            /* Display Sharp Sharpness */
            print_on_screen(PointToC2Line1Address, Write_Sharp);
            break;
        }

        case SHARPEST:
        {
            /* Display Sharpest Sharpness */
            print_on_screen(PointToC2Line1Address, Write_Sharpest);
            break;
        }

        default:
        {
            /* Handle unexpected Sharpness level index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}

/**
 * @brief Prints the enhancement mode status to the surgical monitor.
 * @details This interface-level function displays the current enhancement mode status on the surgical monitor. 
 * It evaluates the value of the `enhmodeIndex` variable and prints the corresponding enhancement mode.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `enhmodeIndex` variable to determine the current enhancement mode.
 * 2. **Output:** Displays the enhancement mode status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the enhancement mode status.
 * @risk No specific risks are associated with this function.
 * @req PT_ENH_MODE_SW: This function provides c code to print enhancement mode on C2Line1Address.
 **/
 
void print_enhancement_mode(void)
{
    /* Check the enhancement level index and display the corresponding level */
    switch (enhmode_index)
    {
        case ENHANCE_RED:
        {
            /* Display enhancement level RED */
            print_on_screen(PointToC2Line1Address, Write_Red_Enhanced);
            break;
        }

        case ENHANCE_YELLOW:
        {
            /* Display enhancement level YELLOW */
            print_on_screen(PointToC2Line1Address, Write_Yellow_Enhanced);
            break;
        }

        case ENHANCE_RED_YELLOW:
        {
            /* Display enhancement level RED & YELLOW */
            print_on_screen(PointToC2Line1Address, Write_RedYellow_Enhanced);
            break;
        }

        default:
        {
            /* Handle unexpected enhancement level index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}

/**
 * @brief Prints the enhancement ON/OFF status to the surgical monitor.
 * @details This interface-level function displays the current enhancement ON/OFF status on the surgical monitor. 
 * It evaluates the value of the `enhIndex` variable and prints the corresponding enhancement status.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `enhIndex` variable to determine whether enhancement is ON or OFF.
 * 2. **Output:** Displays the enhancement ON/OFF status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the enhancement status.
 * @risk No specific risks are associated with this function.
 * @req PT_ENH_SW: This function provides c code to print enhancement ON/OFF on C2Line1Address.
 **/
 
void print_enhancement_status(void)
{
    /* Check the enhancement level index and display the corresponding level */
    switch (enh_index)
    {
        case ENHANCEMENT_ON_OPERATION:
        {
            /* Display enhancement level ON */
            print_on_screen(PointToC3Line1Address, Write_ENH_ON);
            break;
        }

        case ENHANCEMENT_OFF_OPERATION:
        {
            /* Display enhancement level OFF */
            print_on_screen(PointToC3Line1Address, Write_ENH_OFF);
            break;
        }

        default:
        {
            /* Handle unexpected enhancement level index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}

/**
 * @brief Prints the video frame freeze/unfreeze status to the surgical monitor.
 * @details This interface-level function displays the current video frame freeze/unfreeze status on the surgical monitor. 
 * It evaluates the value of the `frzNfrzStat` variable and prints the corresponding freeze/unfreeze status.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `frzNfrzStat` variable to determine if the video frame is frozen or unfrozen.
 * 2. **Output:** Displays the video frame freeze/unfreeze status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the video frame status.
 * @req PT_FRZ_SW: This function provides c code to print freeze/unfreeze on C2Line1Address.
 **/
 
void print_freeze_status(void)
{
    /* Check the freeze/unfreeze level index and display the corresponding level */
    switch (frznotfrz_status)
    {
        case val_one:
        {
            /* Display freeze on screen */
            print_on_screen(PointToC2Line1Address, Write_frz);
            break;
        }

        case val_zero:
        {
            /* Display unfreeze on screen */
            print_on_screen(PointToC2Line1Address, Write_nfrz);
            break;
        }

        default:
        {
            /* Handle unexpected freeze index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}

/**
 * @brief Prints the zoom level status to the surgical monitor.
 * @details This interface-level function displays the current zoom level status on the surgical monitor. 
 * It evaluates the value of the `zmIndex` variable and prints the corresponding zoom level.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `zmIndex` variable to determine the current zoom level.
 * 2. **Output:** Displays the zoom level status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the zoom level status.
 * @req PT_ZM_SW: This function provides c code to print zoom level on C2Line1Address.
 **/
 
static inline void print_zoom_status(void)
{
    /* Check the zoom level index and display the corresponding level */
    switch (zoom_index)
    {
        case ZOOM_OPTION1:
        {
            /* Display zoom level 1 */
            print_on_screen(PointToC2Line1Address, Write_Zoom_0);
            break;
        }

        case ZOOM_OPTION2:
        {
            /* Display zoom level 2 */
            print_on_screen(PointToC2Line1Address, Write_Zoom_1);
            break;
        }

        case ZOOM_OPTION3:
        {
            /* Display zoom level 3 */
            print_on_screen(PointToC2Line1Address, Write_Zoom_2);
            break;
        }

        case ZOOM_OPTION4:
        {
            /* Display zoom level 4 */
            print_on_screen(PointToC2Line1Address, Write_Zoom_3);
            break;
        }

        default:
        {
            /* Handle unexpected zoom level index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }

    return;
}

/**
 * @brief Prints the saturation level status at address column 2, Line 1 to the surgical monitor.
 * @details This interface-level function displays the current saturation level at address column 2, Line 1 on the surgical monitor. 
 * It evaluates the value of the `stuIndex` variable and prints the saturation level after the 'SELECT' button is pressed on the camera head.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `stuIndex` variable to determine the current saturation level.
 * 2. **Output:** Displays the saturation level status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the saturation level status.
 * @risk No specific risks are associated with this function.
 * @req PT_STU_SW: This function provides c code to print saturation level on C2Line1Address.
 **/

static inline void print_saturation_status(void)
{
    if (stu_index <= COLORLEVEL16) 
    {
        print_saturation_status_low();
    }
    else 
    {
        print_saturation_status_high();
    }
}

/**
 * @brief Prints the saturation level status at address column 2, Line 1 to the surgical monitor.
 * @details This interface-level function displays the current saturation level at address column 2, Line 1 on the surgical monitor. 
 * It evaluates the value of the `stuIndex` variable and prints the saturation level after the 'SELECT' button is pressed on the camera head.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `stuIndex` variable to determine the current saturation level.
 * 2. **Output:** Displays the saturation level status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the saturation level status.
 * @risk No specific risks are associated with this function.
 * @req PT_STU_LOW_SW: This function provides c code to print saturation level on C2Line1Address.
 **/

void print_saturation_status_low(void)
{
    switch (stu_index)
    {
        case COLORLEVEL0:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel0);
            break;
        }
        case COLORLEVEL1:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel1);
            break;
        }
        case COLORLEVEL2:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel2);
            break;
        }
        case COLORLEVEL3:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel3);
            break;
        }
        case COLORLEVEL4:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel4);
            break;
        }
        case COLORLEVEL5:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel5);
            break;
        }
        case COLORLEVEL6:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel6);
            break;
        }
        case COLORLEVEL7:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel7);
            break;
        }
        case COLORLEVEL8:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel8);
            break;
        }
        case COLORLEVEL9:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel9);
            break;
        }
        case COLORLEVEL10:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel10);
            break;
        }
        case COLORLEVEL11:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel11);
            break;
        }
        case COLORLEVEL12:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel12);
            break;
        }
        case COLORLEVEL13:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel13);
            break;
        }
        case COLORLEVEL14:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel14);
            break;
        }
        case COLORLEVEL15:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel15);
            break;
        }
        case COLORLEVEL16:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel16);
            break;
        }
        default:
        {
            break;
        }
    }
}

/**
 * @brief Prints the saturation level status at address column 2, Line 1 to the surgical monitor.
 * @details This interface-level function displays the current saturation level at address column 2, Line 1 on the surgical monitor. 
 * It evaluates the value of the `stuIndex` variable and prints the saturation level after the 'SELECT' button is pressed on the camera head.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `stuIndex` variable to determine the current saturation level.
 * 2. **Output:** Displays the saturation level status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the saturation level status.
 * @risk No specific risks are associated with this function.
 * @req PT_STU_HIGH_SW: This function provides c code to print saturation level on C2Line1Address.
 **/

void print_saturation_status_high(void)
{
    switch (stu_index)
    {
        case COLORLEVEL17:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel17);
            break;
        }
        case COLORLEVEL18:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel18);
            break;
        }
        case COLORLEVEL19:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel19);
            break;
        }
        case COLORLEVEL20:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel20);
            break;
        }
        case COLORLEVEL21:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel21);
            break;
        }
        case COLORLEVEL22:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel22);
            break;
        }
        case COLORLEVEL23:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel23);
            break;
        }
        case COLORLEVEL24:
        {

            print_on_screen(PointToC2Line1Address, Write_collevel24);
            break;
        }
        case COLORLEVEL25:
        {

            print_on_screen(PointToC2Line1Address, Write_collevel25);
            break;
        }
        case COLORLEVEL26:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel26);
            break;
        }
        case COLORLEVEL27:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel27);
            break;
        }
        case COLORLEVEL28:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel28);
            break;
        }
        case COLORLEVEL29:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel29);
            break;
        }
        case COLORLEVEL30:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel30);
            break;
        }
        case COLORLEVEL31:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel31);
            break;
        }
        case COLORLEVEL32:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel32);
            break;
        }
        case COLORLEVEL33:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel33);
            break;
        }
        case COLORLEVEL34:
        {
            print_on_screen(PointToC2Line1Address, Write_collevel34);
            break;
        }
        default:
        {
            break;
        }
    }
}

/**
 * @brief Prints the surgical profile status to the surgical monitor.
 * @details This interface-level function displays the current surgical profile status on the surgical monitor. 
 * It evaluates the value of the `profIndex` variable and prints the corresponding surgical profile.
 * 
 * The function performs the following actions:
 * 1. **Status Check:** Assesses the `profIndex` variable to determine the current surgical profile.
 * 2. **Output:** Displays the surgical profile status on the surgical monitor.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `print_onScreen` function for output operations.
 * @dependency This function relies on the `print_onScreen` function to display the surgical profile status.
 * @risk No specific risks are associated with this function.
 * @req PT_PROF_SW: This function provides c code to print surgical profile on C2Line1Address.
 **/
 
static inline void print_profile_status(void) 
{
    switch (profile_index)
    {
        case PROFILE1:
        {
            /* Display PROFILE 1 */
            print_on_screen(PointToC2Line1Address, Write_Profile_1);
            break;
        }

        case PROFILE2:
        {
            /* Display PROFILE 2 */
            print_on_screen(PointToC2Line1Address, Write_Profile_2);
            break;
        }

        case PROFILE3:
        {
            /* Display PROFILE 3 */
            print_on_screen(PointToC2Line1Address, Write_Profile_3);
            break;
        }

        case PROFILE4:
        {
            /* Display PROFILE 4 */
            print_on_screen(PointToC2Line1Address, Write_Profile_4);
            break;
        }

        case PROFILE5:
        {
            /* Display PROFILE 5 */
            print_on_screen(PointToC2Line1Address, Write_Profile_5);
            break;
        }

        default:
        {
            /* Handle unexpected profile_index values */
            /* Optional: Implement error handling or default behavior */
            break;
        }
    }
    return;
}

/**
 * @brief Displays the main menu on the surgical monitor.
 * @details This interface-level function prints the main menu on the surgical monitor. 
 * It follows these steps to display the menu:
 * 1. **Clear Screen:** Uses the `DeleteSelection` function to remove text from rows 1, 2, and 3 on the surgical screen.
 * 2. **Print Menu Header:** Sends a print command to column 2, line address to display `MENU` on the surgical monitor.
 * 3. **Print Options:** Selects column 1 and prints the parameter options: `White balance`, `Sharpness`, `Profile`, `Enhancement`, `Zoom`, and `Saturation` on the surgical screen.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `DeleteSelection`, `print_onScreen`, and `PrintColumn` functions for its operations.
 * @dependency This function relies on the `DeleteSelection`, `print_onScreen`, and `PrintColumn` functions to display the main menu.
 * @risk No specific risks are associated with this function.
 * @req PT_MENU_SW: This function provides c code to print main menu on the surgical monitor at C2Line1Address.
 **/
 
void show_main_menu(void)
{
    delete_selection(row_1, row_3);
    delete_selection(row_1, row_2);

    print_on_screen(PointToC2Line1Address, Write_Menu);

    print_column(column_1, Write_WB, Write_Sharpness, Write_Profile, Write_Enhncment, Write_Zoom, Write_Sturation);
    
    return;
}

 /**
 * @brief Applies white balance to the CAMERA CCU.
 * @details This interface-level function executes the white balance adjustment on the CAMERA CCU through the following steps:
 * 1. **Display Message:** Prints `White balance processing` on the surgical screen.
 * 2. **Send Command:** Sends the white balance command to the camera CCU FPGA.
 * 3. **Set Status:** Sets `wbIndex` to `WBINPROCESS` and displays `White balance processing` on the 3.2-inch TFT screen of the camera CCU.
 * 4. **Adjustment Delay:** Introduces a delay for white balance adjustment.
 * 5. **Status Polling:** Polls for white balance status up to 10 times, with a 500-millisecond interval for each iteration. The following conditions are checked:
 *    - If not updated after the maximum attempts, sets the status to not good.
 *    - Breaks the loop if the white balance process is complete.
 * 6. **Check Status:** Evaluates whether `wbIndex` is good or not good and prints the corresponding white balance status on the surgical monitor.
 * 7. **Display Result (Good):** If `wbIndex` is good, prints `White balance OK` on the 3.2-inch TFT screen of the camera CCU.
 * 8. **Display Result (Not Good):** If `wbIndex` is not good, prints `White balance not good` on the 3.2-inch TFT screen of the camera CCU.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the following functions for its operations: 
 * `Serial_CameraSend`, `print_onScreen`, `WriteAutoBalance_TFT`, 
 * `print_WBstatus`, `WriteAutoBalanceprocess_TFT`, 
 * `WriteAutoBalanceWB_Okay_TFT`, and `WriteAutoBalanceWB_NG_TFT`.
 * @dependency This function relies on multiple functions for executing the white balance adjustment.
 * @risk No specific risks are associated with this function.
 * @req APP_WB_SW: This function provides c code for application of white balance to the camera CCU. 
 **/
 
void perform_white_balance(void)
{
    print_on_screen(PointToC2Line1Address, Write_WB);

    Serial_CameraSend(Apply_whitebalance);

    wb_index = WBINPROCESS;
    write_auto_balance_tft();
    LL_mDelay(delay_time_1000_ms);

    if (wb_index == WBINPROCESS)
    {
        for (uint8_t attempt = val_zero; attempt <= max_attempts; attempt++)
        {
            Serial_CameraSend(Ask_WBstatus);
            print_wb_status();
            write_auto_balance_process_tft();
            LL_mDelay(delay_time_500_ms);

            if (attempt >= max_attempts)
            {
                wb_index = WBNOTGOOD;
                break;
            }
            if (wb_index != WBINPROCESS)
            {
                break;
            }
        }
    }

    if ((wb_index == WBGOOD) || (wb_index == WBNOTGOOD))
    {
        print_wb_status();
        if (wb_index == WBGOOD)
        {
            write_auto_balance_wb_okay_tft();
        }
        else
        {
            write_auto_balance_wb_ng_tft();
        }
    }
    LL_mDelay(delay_time_3000_ms);
    return;
}


/**
 * @brief Sets the sharpness level index in the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `shpIndex` for the selected PROFILE number and configures the sharpness in the CAMERA CCU EEPROM. 
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM to separately configure Enhancement ON/OFF for each surgical PROFILE.
 * If `tftStat` equals `TFT_SUBMENU_SHARPNESS`, it calls and executes `print_SHPstatus` to display the sharpness level on the surgical screen.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` and `print_SHPstatus` functions for its operations.
 * @dependency This function relies on the `Serial_CameraSend` and `print_SHPstatus` functions for configuring sharpness levels.
 * @risk No specific risks are associated with this function.
 * @req The HMI software shall support Sharpness from OFF to SHARPEST on incremental basis and viceversa.
 * -    On increment from SHARPNESS to shall loop back to OFF .On reducing from OFF it shall again loop to SHARPNESS.
 * -    UI_SRGCL_CONFIG_SHRP_SW:The software shall provide the means to change the sharpness of image from SOFT/SHARP/SHARPEST. 
 * -    It will extract the tell back of success of failure of this command.
 * -    UI_SRGCL_CONFIG_SHRP_SW:the HMI software shall support Sharpness from OFF to SHARPEST on incremental basis and viceversa.
 * -    On increment from SHARPNESS to shall loop back to OFF .On reducing from OFF it shall again loop to SHARPEST.
 **/

void perform_sharpness_level(void)
{
    if (profile_index == PROFILE1)
    {
        switch (shp_index)
        {
            case SHARPNESSOFF:
            {
                Serial_CameraSend(Apply_Sharpness_Off_Profile1_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Off_Profile1_RAM);
                break;
            }
            case SOFT:
            {
                Serial_CameraSend(Apply_Sharpness_Soft_Profile1_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Soft_Profile1_RAM);
                break;
            }
            case SHARP:
            {
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile1_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile1_RAM);
                break;
            }
            case SHARPEST:
            {
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile1_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile1_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE2)
    {
        switch (shp_index)
        {
            case SHARPNESSOFF:
            {
                Serial_CameraSend(Apply_Sharpness_Off_Profile2_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Off_Profile2_RAM);
                break;
            }
            case SOFT:
            {
                Serial_CameraSend(Apply_Sharpness_Soft_Profile2_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Soft_Profile2_RAM);
                break;
            }
            case SHARP:
            {
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile2_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile2_RAM);
                break;
            }
            case SHARPEST:
            {
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile2_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile2_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE3)
    {
        switch (shp_index)
        {
            case SHARPNESSOFF:
            {
                Serial_CameraSend(Apply_Sharpness_Off_Profile3_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Off_Profile3_RAM);
                break;
            }
            case SOFT:
            {
                Serial_CameraSend(Apply_Sharpness_Soft_Profile3_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Soft_Profile3_RAM);
                break;
            }
            case SHARP:
            {
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile3_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile3_RAM);
                break;
            }
            case SHARPEST:
            {
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile3_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile3_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE4)
    {
        switch (shp_index)
        {
            case SHARPNESSOFF:
            {
                Serial_CameraSend(Apply_Sharpness_Off_Profile4_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Off_Profile4_RAM);
                break;
            }
            case SOFT:
            {
                Serial_CameraSend(Apply_Sharpness_Soft_Profile4_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Soft_Profile4_RAM);
                break;
            }
            case SHARP:
            {
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile4_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharp_Profile4_RAM);
                break;
            }
            case SHARPEST:
            {
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile4_EEPROM);
                Serial_CameraSend(Apply_Sharpness_Sharpest_Profile4_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE5)
    {
        Serial_CameraSend(Apply_Sharpness_Off_Profile5_EEPROM);
        Serial_CameraSend(Apply_Sharpness_Off_Profile5_RAM);
    }
    if (tft_state == TFT_SUBMENU_SHARPNESS)
    {
        print_shp_status();
    }
    return;
}

/**
 * @brief Sets the enhancement index in the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `enhIndex` for the selected PROFILE number and configures the Enhancement ON/OFF in the CAMERA CCU EEPROM. 
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM to separately configure Enhancement ON/OFF for each surgical PROFILE.
 * It checks if `menuStat` equals `SUBMENU_ENHANCEMENT_MODE`, `SUBMENU_ENHANCEMENT_SWITCH`, or if `tftStat` equals `TFT_SUBMENU_ENHANCEMENT`. 
 * If any of these conditions are met, it calls and executes `print_ENHmode` and `print_ENHstatus` to display the enhancement level on the surgical screen.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend`, `print_ENHmode`, and `print_ENHstatus` functions for its operations.
 * @dependency This function relies on the `Serial_CameraSend`, `print_ENHmode`, and `print_ENHstatus` functions for configuring enhancement levels.
 * @risk No specific risks are associated with this function.
 * @req  UI_SRGCL_CONFIG_ENH_SW(P49,P50):HMI Software shall provide a toggle function (On/Off) for color enhancement.
 **/

void perform_enhancement(void)
{
    if (profile_index == PROFILE1)
    {
        switch (enh_index)
        {
            case ENHANCEMENT_ON_OPERATION:
            {
                /* Apply ENHANCEMENT ON Command */
                Serial_CameraSend(Apply_Enhancement_ON_Profile1_EEPROM);
                Serial_CameraSend(Apply_Enhancement_ON_Profile1_RAM);
                break;
            }
            case ENHANCEMENT_OFF_OPERATION:
            {
                /* Apply ENHANCEMENT OFF Command */
                Serial_CameraSend(Apply_Enhancement_OFF_Profile1_EEPROM);
                Serial_CameraSend(Apply_Enhancement_OFF_Profile1_RAM);
                break;
            }
            default:
            {
                break;
            }
        } 
    }
    
    if (profile_index == PROFILE2)
    {  
        switch (enh_index)
        {
            case ENHANCEMENT_ON_OPERATION:
            {
                /* Apply ENHANCEMENT ON Command */
                Serial_CameraSend(Apply_Enhancement_ON_Profile2_EEPROM);
                Serial_CameraSend(Apply_Enhancement_ON_Profile2_RAM);
                break;
            }
            case ENHANCEMENT_OFF_OPERATION:
            {
                /* Apply ENHANCEMENT OFF Command */
                Serial_CameraSend(Apply_Enhancement_OFF_Profile2_EEPROM);
                Serial_CameraSend(Apply_Enhancement_OFF_Profile2_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }    

    if (profile_index == PROFILE3)
    {  
        switch (enh_index)
        {
            case ENHANCEMENT_ON_OPERATION:
            {
                /* Apply ENHANCEMENT ON Command */
                Serial_CameraSend(Apply_Enhancement_ON_Profile3_EEPROM);
                Serial_CameraSend(Apply_Enhancement_ON_Profile3_RAM);
                break;
            }
            case ENHANCEMENT_OFF_OPERATION:
            {
                /* Apply ENHANCEMENT OFF Command */
                Serial_CameraSend(Apply_Enhancement_OFF_Profile3_EEPROM);
                Serial_CameraSend(Apply_Enhancement_OFF_Profile3_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    
    if (profile_index == PROFILE4)
    {   
        switch (enh_index)
        {
            case ENHANCEMENT_ON_OPERATION:
            {
                /* Apply ENHANCEMENT ON Command */
                Serial_CameraSend(Apply_Enhancement_ON_Profile4_EEPROM);
                Serial_CameraSend(Apply_Enhancement_ON_Profile4_RAM);
                break;
            }
            case ENHANCEMENT_OFF_OPERATION:
            {
                /* Apply ENHANCEMENT OFF Command */
                Serial_CameraSend(Apply_Enhancement_OFF_Profile4_EEPROM);
                Serial_CameraSend(Apply_Enhancement_OFF_Profile4_RAM);
                break;
            }
            default:
            {
                break;
            }
        } 
    }

    if (profile_index == PROFILE5)
    {   
        switch (enh_index)
        {
            case ENHANCEMENT_ON_OPERATION:
            {
                /* Apply ENHANCEMENT ON Command */
                Serial_CameraSend(Apply_Enhancement_ON_Profile5_EEPROM);
                Serial_CameraSend(Apply_Enhancement_ON_Profile5_RAM);
                break;
            }
            case ENHANCEMENT_OFF_OPERATION:
            {
                /* Apply ENHANCEMENT OFF Command */
                Serial_CameraSend(Apply_Enhancement_OFF_Profile5_EEPROM);
                Serial_CameraSend(Apply_Enhancement_OFF_Profile5_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }

    if ((menu_state == SUBMENU_ENHANCEMENT_MODE) ||
        (menu_state == SUBMENU_ENHANCEMENT_SWITCH) ||
        (tft_state == TFT_SUBMENU_ENHANCEMENT))
    {
        print_enhancement_mode();
        print_enhancement_status();
    }
    
    return;
}

/**
 * @brief Sets the enhancement mode index in the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `enhmodeIndex` for the selected PROFILE number and configures the level of Enhancement in the CAMERA CCU EEPROM. 
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM to separately configure the Enhancement level for each surgical PROFILE.
 * It checks if `menuStat` equals `SUBMENU_ENHANCEMENT_MODE`, `SUBMENU_ENHANCEMENT_SWITCH`, or if `tftStat` equals `TFT_SUBMENU_ENHANCEMENT`. 
 * If any of these conditions are met, it calls and executes `print_ENHmode` and `print_ENHstatus` to display the enhancement level on the surgical screen.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend`, `print_ENHmode`, and `print_ENHstatus` functions for its operations.
 * @dependency This function relies on the `Serial_CameraSend`, `print_ENHmode`, and `print_ENHstatus` functions for configuring enhancement modes.
 * @risk No specific risks are associated with this function.
 * @req The HMI software shall support enhancement from RED to YELLOW on incremental basis and viceversa.
 * -    On increment from YELLOW to shall loop back to RED.On reducing from RED it shall again loop to YELLOW.
 * -    UI_SRGCL_CONFIG_ENH_SW:The software shall provide the means to change the enhancement of image from RED,RED & YELLOW,YELLOW. 
 * -                           It will extract the tell back of success or failure of this command.
 * -    UI_SRGCL_CONFIG_ENH_SW:The HMI software shall support enhancement from RED to YELLOW on incremental basis and viceversa.
 * -                           On increment from YELLOW shall loop back to RED.On reducing from RED it shall again loop to YELLOW.
 * -    UI_SRGCL_CONFIG_ENH_SW(P49,P50):On user request, HMI shall cycle through Red Only, Yellow Only, and Red & Yellow color enhancement modes.          
 * -    UI_SRGCL_CONFIG_ENH_SW(P49,P50):The Image Control Board shall provide color enhancement modes.
 * - 
 **/

void perform_enhancement_mode(void)
{
    if (profile_index == PROFILE1)
    {  
        switch (enhmode_index)
        {
            case ENHANCE_RED:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Profile1_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Profile1_RAM);
                break;
            }
            case ENHANCE_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile1_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile1_RAM);
                break;
            }
            case ENHANCE_RED_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile1_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile1_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE2)
    {  
        switch (enhmode_index)
        {
            case ENHANCE_RED:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Profile2_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Profile2_RAM);
                break;
            }
            case ENHANCE_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile2_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile2_RAM);
                break;
            }
            case ENHANCE_RED_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile2_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile2_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE3)
    {  
        switch (enhmode_index)
        {
            case ENHANCE_RED:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Profile3_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Profile3_RAM);
                break;
            }
            case ENHANCE_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile3_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile3_RAM);
                break;
            }
            case ENHANCE_RED_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile3_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile3_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE4)
    {  
        switch (enhmode_index)
        {
            case ENHANCE_RED:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Profile4_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Profile4_RAM);
                break;
            }
            case ENHANCE_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile4_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile4_RAM);
                break;
            }
            case ENHANCE_RED_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile4_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile4_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (profile_index == PROFILE5)
    {  
        switch (enhmode_index)
        {
            case ENHANCE_RED:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Profile5_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Profile5_RAM);
                break;
            }
            case ENHANCE_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile5_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Yellow_Profile5_RAM);
                break;
            }
            case ENHANCE_RED_YELLOW:
            {
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile5_EEPROM);
                Serial_CameraSend(Apply_Enhancement_Red_Yellow_Profile5_RAM);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if ((menu_state == SUBMENU_ENHANCEMENT_MODE) ||
        (menu_state == SUBMENU_ENHANCEMENT_SWITCH) ||
        (tft_state == TFT_SUBMENU_ENHANCEMENT))
    {
        print_enhancement_mode();
        print_enhancement_status();
    }
    return;
}

/**
 * @brief Sets the saturation index in the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `stuIndex` for the selected PROFILE number and configures the level of saturation in the CAMERA CCU EEPROM. 
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM to separately configure the saturation level for each surgical PROFILE.
 * It checks if `tftStat` equals `TFT_SUBMENU_SATURATION`. If this condition is met, it calls and executes `print_STUstatus` to display the saturation level on the surgical screen.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` and `print_STUstatus` functions for its operations.
 * @dependency This function relies on the `Serial_CameraSend` and `print_STUstatus` functions for configuring saturation levels.
 * @risk No specific risks are associated with this function.
 * @req The HMI software shall support saturation from 0 to 34 on incremental basis and viceversa.
 * -    On increment from 34 to shall loop back to 0. On reducing from 0 it shall again loop to 34.
 * -    UI_SRGCL_CONFIG_SAT_SW: The software shall provide the means to change the levels of this parameter from 0 to 34.
 * -                            It will extract the tell back of success or failure of this command.
 * -    UI_SRGCL_CONFIG_SAT_SW: The HMI software shall support saturation from 0 to 34 on incremental basis and viceversa.
 * -                            on increment from 34 to shall loop back to 0. On reducing from 0 it shall again loop to 34.  
 * -    UI_SRGCL_CONFIG_SAT_SW(P45, P46):HMI software shall support a color saturation level adjustable from 0 to 34 in a circular manner.
 * -    Note: On reducing from 0 it shall loop to 34 and on increament from 34 to shall loop back to 0 
 * -    UI_SRGCL_CONFIG_SAT_SW(P45,P46): The Camera Control Module (Image Control Board) shall provide color saturation adjustment. 
 * - 
 **/

void perform_saturation_level(void)
{
    if (profile_index == PROFILE1) 
    {       
        per_sat_lev_on_prof_one();
    }
    if (profile_index == PROFILE2) 
    {       
        per_sat_lev_on_prof_two();
    }
    if (profile_index == PROFILE3)
    {
        per_sat_lev_on_prof_three();
    }
    if (profile_index == PROFILE4)
    {       
        per_sat_lev_on_prof_four();
    }
    if (profile_index == PROFILE5)
    {
        per_sat_lev_on_prof_five();
    }
    if (tft_state == TFT_SUBMENU_SATURATION)
    {
        print_saturation_status();
    }
    return;
}

/**
 * @brief Applies the zoom level to the CAMERA CCU EEPROM.
 * @details This interface-level function checks the `zmIndex` for the selected option and applies the zoom in the CAMERA CCU EEPROM. 
 * It then calls the `print_ZOOMstatus` function to display the zoom option status on the surgical monitor. 
 * After that, it checks if `mainMenuIndex` equals `ZOOM_LEVEL` and prints `show_MainMenu` on the surgical monitor, as this gets erased when the zoom command is executed.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend`, `print_ZOOMstatus`, and `show_MainMenu` functions for its operations.
 * @dependency This function relies on the `Serial_CameraSend`, `print_ZOOMstatus`, and `show_MainMenu` functions for configuring zoom levels.
 * @risk No specific risks are associated with this function.
 * @req  The HMI software shall support saturation from ZOOM OFF to ZOOM 2.5 on incremental basis and viceversa.On increment from ZOOM 2.5 to shall loop back to  ZOOM OFF. 
 * -     On reducing from  ZOOM OFF it shall again loop to ZOOM 2.5.
 * -     UI_SRGCL_CONFIG_ZOOM_SW:The software shall provide the means to change the zooming of image from 1.5/2.0/2.5.
 * -     It will extract the tell back of success or failure of this command.
 * -     UI_SRGCL_CONFIG_ZOOM_SW:the HMI software shall support saturation from ZOOM OFF to ZOOM 2.5 on incremental basis and viceversa.
 * -     On increment from ZOOM 2.5 to shall loop back to  ZOOM OFF.On reducing from  ZOOM OFF it shall again loop to ZOOM 2.5.
 * 
 **/
 
void perform_zoom_level(void)
{
    switch (zoom_index)
    {
        case ZOOM_OPTION1:
        {
            /* Apply Zoom off command */
            Serial_CameraSend(Apply_zoomOff);
            break;
        }

        case ZOOM_OPTION2:
        {
            /* Apply Zoom level 1 command */
            Serial_CameraSend(Apply_zoomlevel2);
            break;
        }

        case ZOOM_OPTION3:
        {
            /* Apply Zoom level 2 command */
            Serial_CameraSend(Apply_zoomlevel3);
            break;
        }

        case ZOOM_OPTION4:
        {
            /* Apply Zoom level 3 command */
            Serial_CameraSend(Apply_zoomlevel4);
            break;
        }

        default:
        {
            /* Handle unexpected value for zoom_index */
            /* MISRA-C requires all possible cases to be handled, and BARR-C emphasizes robustness */
            /* This prevents the case where zoom_index could have an unexpected value */
            break;
        }
    }

    print_zoom_status();

    /* Check if 'main_menu_index == ZOOM_LEVEL' after successful operation */
    if (main_menu_index == ZOOM_LEVEL)
    {
        /* If yes, then print main menu on surgical monitor since it gets erased when command gets executed */
        LL_mDelay(delay_time_50_ms);
        show_main_menu();
    }

    return;
}


/**
 * @brief Applies the surgical profile to the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `profIndex` for the selected PROFILE number and applies the surgical profile in the CAMERA CCU EEPROM. 
 * It then queries the status of all parameters applied using the `Ask_stuStat`, `Ask_enhStat`, `Ask_enhModeStat`, and `Ask_shpStat` functions. 
 * After that, it checks if `mainMenuIndex` equals `PROFILE_SELECTION` and prints `show_MainMenu` on the surgical monitor, as this gets erased when the profile command is executed.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend`, `Ask_stuStat`, `Ask_enhStat`, `Ask_enhModeStat`, and `Ask_shpStat` functions for its operations.
 * @dependency This function relies on the `Serial_CameraSend`, `Ask_stuStat`, `Ask_enhStat`, `Ask_enhModeStat`, and `Ask_shpStat` functions for configuring the surgical profile.
 * @risk No specific risks are associated with this function.
 * @req  UI_MENUSTNGS_DSPLY_SW: The software shall control the inputs given by "Image Control Board" to camera head for getting the image of tissue to Digital Display Monitor 
 *                               as per surgery profile selected by user.  
 * -     UI_SRGCL_CONFIG_SW: The software shall provide means to change the configuration of this parameter such as LAP-10/LAP-5/ENT/GYN or URO/FLEX. 
 * -                         It will extract the tell back of success or failure of this command.    
 * -     UI_SRGCL_CONFIG_SW: the HMI software shall support changing predefined surgical profiles from LAP 10 to LAP5 to ENT to URO/GYN to FLEX on incremental basis.
 * -                         On increment from FLEX to shall loop back to Lap 10. On reducing from LAP10 it shall again loop to FLEX.  
 * -    "UI_SRGCL_CONFIG_SW(P43, P59):HMI Software shall support following 5 predefined user profiles,
 * -     1) ""LAP 10"" - Represents profile for Laproscopic Surgery with 10 mm endoscope 
 * -     2) ""LAP 5""  - Represents profile for Laproscopic Surgery with 5 mm endoscope 
 * -     3) ""ENT"" - Represents profile for Ear, Nose or Throat Surgery with 2.7 mm endoscope
 * -     4) ""GYN/URO"" - Represents profile for Gynac or Urology surgery with ureteroscope.  
 * -     5) ""FLEX"" - Represents profile for flexible surgery."
 * -     UI_CSTM_PROFILE_SW(P43, P59, P60): HMI Software shall allow user to create custom profile with following configurable parameters: 
 * -                                        1) Color Saturation Level: Range 0 -34
 * -                                        2) Enhancement: ON / OFF
 * -                                        3) Sharpness: OFF (0x00), SOFT (0x04), SHARP (0x02), SHARPEST 0x01)
 * -    "UI_CONFIG_SUPP_SW(P43): HMI Software shall,
 * -                             1) Support creation custom profile and storage of selected user profiles.
 * -                             2) Provide a set of predefined user profiles.
 * -                             3) Allow creation of custom user profiles with configurable parameters.
 * -                             4) Enable modification of selected user profile configurations." 
 * -    UI_PREDEF_SETT_CHNG_SW:HMI Software shall allow modification of selected predefined user profile settings.
 * -    UI_PREDEF_SETT_CHNG_SW:HMI software shall discard any modifications made to a preconfigured user profile when switching to or from a other preconfigured profile.
 **/
void perform_profile_status(void)
{
    switch (profile_index)
    {
        case PROFILE1:
        {
            /* Apply Profile 1 command */
            Serial_CameraSend(Apply_Profile1);
            Serial_CameraSend(MOIRE_OFF);
            break;
        }

        case PROFILE2:
        {
            /* Apply Profile 2 command */
            Serial_CameraSend(Apply_Profile2);
            Serial_CameraSend(MOIRE_OFF);
            break;
        }

        case PROFILE3:
        {
            /* Apply Profile 3 command */
            Serial_CameraSend(Apply_Profile3);
            Serial_CameraSend(MOIRE_OFF);
            break;
        }

        case PROFILE4:
        {
            /* Apply Profile 4 command */
            Serial_CameraSend(Apply_Profile4);
            Serial_CameraSend(MOIRE_OFF);
            break;
        }

        case PROFILE5:
        {
            /* Apply Profile 5 command */
            Serial_CameraSend(Apply_Profile5);
            Serial_CameraSend(MOIRE_ON);
            break;
        }

        default:
        {
            /* Handle unexpected value for profile_index */
            /* Log error or handle unexpected value */
            break;
        }
    }
    
    LL_mDelay(delay_time_50_ms);
    ask_saturation_status();  
    LL_mDelay(delay_time_50_ms);
    ask_enhancement_status();
    LL_mDelay(delay_time_50_ms);
    ask_enhancement_mode_status();
    LL_mDelay(delay_time_50_ms);    
    ask_shp_status();
    LL_mDelay(delay_time_50_ms);
       
    //check if 'mainMenuIndex == PROFILE_SELECTION' after successful operation
    if (main_menu_index == PROFILE_SELECTION)
    {
        /* If yes, then print main menu on surgical monitor since gets erase when command gets executed */
        show_main_menu();
    }
    
      
    if (tft_state == TFT_SUBMENU_PROFILE)
    {
        draw_saturation_status_tft();
        print_profile_status();
    }
    
    return;
}

 /**
 * @brief Performs a factory reset for all five surgical profiles.
 * @details This interface-level function sends factory reset commands to the camera CCU in the following steps:
 * 1. **Surgical Profile 1:**
 *    - `Apply_Saturation_Factory_Reset_Profile1`: Resets the saturation level.
 *    - `Apply_Sharpness_Factory_Reset_Profile1`: Resets the sharpness level.
 *    - `Apply_Enhancement_Factory_Reset_Profile1`: Resets the enhancement ON/OFF level.
 *    - `Apply_Enhancement_Red_Factory_Reset_Profile1`: Resets the enhancement mode red level.
 * 2. **Surgical Profile 2:**
 *    - `Apply_Saturation_Factory_Reset_Profile2`: Resets the saturation level.
 *    - `Apply_Sharpness_Factory_Reset_Profile2`: Resets the sharpness level.
 *    - `Apply_Enhancement_Factory_Reset_Profile2`: Resets the enhancement ON/OFF level.
 *    - `Apply_Enhancement_Red_Factory_Reset_Profile2`: Resets the enhancement mode red level.
 * 3. **Surgical Profile 3:**
 *    - `Apply_Saturation_Factory_Reset_Profile3`: Resets the saturation level.
 *    - `Apply_Sharpness_Factory_Reset_Profile3`: Resets the sharpness level.
 *    - `Apply_Enhancement_Factory_Reset_Profile3`: Resets the enhancement ON/OFF level.
 *    - `Apply_Enhancement_Yellow_Factory_Reset_Profile3`: Resets the enhancement mode yellow level.
 * 4. **Surgical Profile 4:**
 *    - `Apply_Saturation_Factory_Reset_Profile4`: Resets the saturation level.
 *    - `Apply_Sharpness_Factory_Reset_Profile4`: Resets the sharpness level.
 *    - `Apply_Enhancement_Factory_Reset_Profile4`: Resets the enhancement ON/OFF level.
 *    - `Apply_Enhancement_Red_Yellow_Factory_Reset_Profile4`: Resets the enhancement mode red and yellow levels.
 * 5. **Surgical Profile 5:**
 *    - `Apply_Saturation_Factory_Reset_Profile5`: Resets the saturation level.
 *    - `Apply_Sharpness_Factory_Reset_Profile5`: Resets the sharpness level.
 *    - `Apply_Enhancement_Factory_Reset_Profile5`: Resets the enhancement ON/OFF level.
 *    - `Apply_Enhancement_Red_Yellow_Factory_Reset_Profile5`: Resets the enhancement mode red and yellow levels.
 * 6. Finally, it sets `profile_index` to `PROFILE1`, applies `PROFILE1` to the camera CCU, and includes blocking delays of 350 milliseconds and 12 seconds for camera operations.
 * 7. The function then calls `Apply_Restart_Camera` to restart the camera head and the camera CCU.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend`, `HAL_Delay`, and `perform_profileStatus` functions for its operations.
 * @dependency This function relies on the `Serial_CameraSend`, `HAL_Delay`, and `perform_profileStatus` functions for resetting profiles and managing the camera.
 * @risk No specific risks are associated with this function.
 * @req UI_SRGCL_CONFIG_LAP10_SW(P43, P59, P60):On Selection of "LAP 10" Profile,HMI software shall set:
 * -                                             1) Color Saturation Level: 19
 * -                                             2) Enhancement: OFF
 * -                                             3) Sharpness: SHARPEST (0x01)
 * -    UI_SRGCL_CONFIG_LAP5_SW(P43, P59, P60) :On Selection of "LAP 5" Profile,HMI software shall set:
 * -                                            1) Color Saturation Level: 19
 * -                                            2) Enhancement: OFF
 * -                                            3) Sharpness: SHARPEST (0x01)
 * -     UI_SRGCL_CONFIG_ENT_SW(P43, P59, P60) :On Selection of "ENT" Profile, HMI software shall set:
 * -                                            1) Color Saturation Level: 18
 * -                                            2) Enhancement: OFF
 * -                                            3) Sharpness: SHARP (0x02)
 * -     UI_SRGCL_CONFIG_GYN/URO_SW(P43, P59, P60): On Selection of "GYN/URO" Profile, HMI software shall set:
 * -                                            1) Color Saturation Level: 26
 * -                                            2) Enhancement: ON
 * -                                            3) Sharpness: SHARP (0x02)  
 * -     UI_SRGCL_CONFIG_FLEX_SW(P43, P59, P60):On Selection of "FLEX" Profile, HMI software shall set:
 * -                                            1) Color Saturation Level: 26
 * -                                            2) Enhancement: ON
 * -                                            3) Sharpness: SOFT (0x03)
 **/

void apply_factory_reset_profile(void)
{
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile1);
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile1_RAM);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile1);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile1_RAM);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile1);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile1_RAM);
    Serial_CameraSend(Apply_Enhancement_Red_Factory_Reset_Profile1);
    Serial_CameraSend(Apply_Enhancement_Red_Factory_Reset_Profile1_RAM);
    HAL_Delay(delay_time_350_ms);
    
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile2);
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile2_RAM);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile2);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile2_RAM);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile2);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile2_RAM);
    Serial_CameraSend(Apply_Enhancement_Red_Factory_Reset_Profile2);
    Serial_CameraSend(Apply_Enhancement_Red_Factory_Reset_Profile2_RAM);
    HAL_Delay(delay_time_350_ms);
    
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile3);
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile3_RAM); 
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile3);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile3_RAM);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile3);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile3_RAM);
    Serial_CameraSend(Apply_Enhancement_Yellow_Factory_Reset_Profile3);
    Serial_CameraSend(Apply_Enhancement_Yellow_Factory_Reset_Profile3_RAM);
    HAL_Delay(delay_time_350_ms);
    
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile4);
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile4_RAM);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile4);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile4_RAM);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile4);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile4_RAM);
    Serial_CameraSend(Apply_Enhancement_Red_Yellow_Factory_Reset_Profile4);
    Serial_CameraSend(Apply_Enhancement_Red_Yellow_Factory_Reset_Profile4_RAM);
    HAL_Delay(delay_time_350_ms);
    
       
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile5);
    Serial_CameraSend(Apply_Saturation_Factory_Reset_Profile5_RAM);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile5);
    Serial_CameraSend(Apply_Sharpness_Factory_Reset_Profile5_RAM);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile5);
    Serial_CameraSend(Apply_Enhancement_Factory_Reset_Profile5_RAM);
    Serial_CameraSend(Apply_Enhancement_Red_Yellow_Factory_Reset_Profile5);
    Serial_CameraSend(Apply_Enhancement_Red_Yellow_Factory_Reset_Profile5_RAM);
    HAL_Delay(delay_time_350_ms);
    
    profile_index = PROFILE1;  
    perform_profile_status();
    HAL_Delay(delay_time_350_ms); 
    Serial_CameraSend(Apply_Restart_Camera);
    HAL_Delay(delay_time_7000_ms);
    return;
}

 /**
 * @brief Performs a factory reset based on user input (YES/NO).
 * @details This interface-level function checks the `factoryrstIndex` variable to determine whether to proceed with a factory reset. 
 * If the user selects YES, it executes the following steps:
 * 1. **Display Factory Reset Screen:** Calls `factory_reset_screen` to display the factory reset screen on the 3.2-inch TFT of the camera CCU.
 * 2. **Apply Factory Reset to Profiles:** Calls `Apply_Factory_Reset_Profile` to execute a series of predefined commands that reset all five surgical profiles.
 * 3. **Display Initialization Screen:** Calls `InitializationScreen` to show the initialization screen on the 3.2-inch TFT.
 * 4. **clear_screen:** Calls `Clear_Screen` to clear the display.
 * 5. **Feed Camera Status:** Calls `feed_camera_status` to gather parameter levels required for all five surgical profiles.
 * 6. **Default Screen Display:** Calls `backSwitch_functionality` to paint the default screen on the 3.2-inch TFT after the factory reset.
 * 7. **Delay Execution:** Calls `HAL_Delay` to provide necessary blocking delays for smooth execution of tasks.
 * 
 * If the user selects NO, the function executes these steps:
 * 1. **Delay Execution:** Calls `HAL_Delay` to provide necessary blocking delays.
 * 2. **Default Screen Display:** Calls `backSwitch_functionality` to show the default screen on the 3.2-inch TFT without performing a factory reset.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `backSwitch_functionality`, `factory_reset_screen`, `InitializationScreen`, `HAL_Delay`, `clear_screen`, and `feed_camera_status` functions for its operations.
 * @dependency This function relies on the specified functions to manage the factory reset process and user interface interactions.
 * @risk No specific risks are associated with this function.
 * @req "UI_SRGCL_MODE_RESET_SW: Following appears on after the reset:
                                 WB>> Confirm   Cancel.
                                 Sharpness Level   >>Soft
                                 Profile Selection >> Lap10mm
                                 Enhancement  Selection >>ENH R
                                 Zoom Level >> Off
                                 Saturation Level Color >> 20/34"
 **/

void perform_factory_reset(void)
{
    switch (factory_rst_index)
    {
        case NO:
        {
            HAL_Delay(delay_time_1000_ms);
            factory_reset_confirm_screen();
            break;
        }

        case YES:
        {
            HAL_Delay(delay_time_1000_ms);
            factory_reset_confirm_screen();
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
 * @brief Requests the surgical profile from the CAMERA CCU EEPROM.
 * @details This interface-level function retrieves the surgical profile data stored in the CAMERA CCU EEPROM.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` function to communicate with the CAMERA CCU.
 * @dependency This function relies on the `Serial_CameraSend` function for data retrieval.
 * @risk No specific risks are associated with this function.
 * @req RQ_PROF_STAT: This function provides the c code to request the surgical profile from the CAMERA CCU EEPROM.   
 **/

void ask_profile_status(void)
{
    Serial_CameraSend(Ask_PROFstatus);
    return;
}

/**
 * @brief Requests the current enhancement ON/OFF status from the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `profIndex` for the selected PROFILE number and retrieves the current enhancement ON/OFF status from the CAMERA CCU EEPROM.
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM for configuring the enhancement ON/OFF status separately for each surgical profile.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` function to communicate with the CAMERA CCU.
 * @dependency This function relies on the `Serial_CameraSend` function for data retrieval.
 * @risk No specific risks are associated with this function.
 * @req RQ_ENH_STAT: This function provides the c code to request the enhancement ON/OFF status based on profile from the CAMERA CCU EEPROM. 
 **/


void ask_enhancement_status(void)
{
    if (profile_index == PROFILE1)
    {   
        Serial_CameraSend(Ask_Profile1_Enhancement_EEPROM);
    }

    if (profile_index == PROFILE2)
    {   
        Serial_CameraSend(Ask_Profile2_Enhancement_EEPROM);
    }

    if (profile_index == PROFILE3)
    {   
        Serial_CameraSend(Ask_Profile3_Enhancement_EEPROM);
    }

    if (profile_index == PROFILE4)
    {   
        Serial_CameraSend(Ask_Profile4_Enhancement_EEPROM);
    }

    if (profile_index == PROFILE5)
    {   
        Serial_CameraSend(Ask_Profile5_Enhancement_EEPROM);
    }

    return;
}


/**
 * @brief Requests the level of saturation from the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `profIndex` for the selected PROFILE number and retrieves the saturation level from the CAMERA CCU EEPROM.
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM for configuring the saturation level separately for each surgical profile.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` function to communicate with the CAMERA CCU.
 * @dependency This function relies on the `Serial_CameraSend` function for data retrieval.
 * @risk No specific risks are associated with this function.
 * @req RQ_ENH_MODE_STAT: This function provides the c code to request the enhancement mode status based on profile from the CAMERA CCU EEPROM.
 **/

void ask_enhancement_mode_status(void)
{
    if (profile_index == PROFILE1)
    {   
        Serial_CameraSend(Ask_Profile1_Enhancement_MODE_EEPROM);
    }

    if (profile_index == PROFILE2)
    {   
        Serial_CameraSend(Ask_Profile2_Enhancement_MODE_EEPROM);
    }

    if (profile_index == PROFILE3)
    {   
        Serial_CameraSend(Ask_Profile3_Enhancement_MODE_EEPROM);
    }

    if (profile_index == PROFILE4)
    {   
        Serial_CameraSend(Ask_Profile4_Enhancement_MODE_EEPROM);
    }

    if (profile_index == PROFILE5)
    {   
        Serial_CameraSend(Ask_Profile5_Enhancement_MODE_EEPROM);
    }

    return;
}


/**
 * @brief Requests the level of zoom from the CAMERA CCU EEPROM.
 * @details This interface-level function retrieves the current zoom level data stored in the CAMERA CCU EEPROM.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` function to communicate with the CAMERA CCU.
 * @dependency This function relies on the `Serial_CameraSend` function for data retrieval.
 * @risk No specific risks are associated with this function.
 * @req RQ_WB_STAT: This function provides the c code to request the white balance status based from the CAMERA CCU EEPROM.
 **/

void ask_white_balance_status(void)
{
    Serial_CameraSend(Ask_WBstatus);
    return;
}

/**
 * @brief Requests the current zoom level from the CAMERA CCU EEPROM.
 * @details This interface-level function retrieves the zoom level data stored in the CAMERA CCU EEPROM.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` function for communication with the CAMERA CCU.
 * @dependency This function relies on the `Serial_CameraSend` function for data retrieval.
 * @risk No specific risks are associated with this function.
 * @req RQ_ZM_STAT: This function provides the c code to request the zoom status based from the CAMERA CCU EEPROM.
 **/

void ask_zoom_status(void)
{
    Serial_CameraSend(Ask_ZoomStatus);
    return;
}

/**
 * @brief Requests the saturation level from the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `profIndex` for the selected PROFILE number and retrieves the saturation level from the CAMERA CCU EEPROM.
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM for configuring the saturation level separately for each surgical profile.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` function to communicate with the CAMERA CCU.
 * @dependency This function relies on the `Serial_CameraSend` function for data retrieval.
 * @risk No specific risks are associated with this function.
 * @req RQ_STU_STAT: This function provides the c code to request the saturation status based on profile from the CAMERA CCU EEPROM.
 **/

void ask_saturation_status(void)
{
    if (profile_index == PROFILE1)
    {   
        Serial_CameraSend(Ask_Profile1_Saturation_EEPROM);
    }

    if (profile_index == PROFILE2)
    {   
        Serial_CameraSend(Ask_Profile2_Saturation_EEPROM);
    }

    if (profile_index == PROFILE3)
    {   
        Serial_CameraSend(Ask_Profile3_Saturation_EEPROM);
    }

    if (profile_index == PROFILE4)
    {   
        Serial_CameraSend(Ask_Profile4_Saturation_EEPROM);
    }

    if (profile_index == PROFILE5)
    {   
        Serial_CameraSend(Ask_Profile5_Saturation_EEPROM);
    }

    return;
}

/**
 * @brief Requests the sharpness level from the CAMERA CCU EEPROM based on the selected profile.
 * @details This interface-level function checks the `profIndex` for the selected PROFILE number and retrieves the sharpness level from the CAMERA CCU EEPROM.
 * Note that there is a dedicated memory location in the CAMERA CCU EEPROM for configuring sharpness separately for each surgical profile.
 * 
 * @param[in] N/A No input parameters are required for this function.
 * @note This function depends on the `Serial_CameraSend` function to communicate with the CAMERA CCU.
 * @dependency This function relies on the `Serial_CameraSend` function for data retrieval.
 * @risk No specific risks are associated with this function.
 * @req RQ_SRP_STAT: This function provides the c code to request the sharpness status based on profile from the CAMERA CCU EEPROM.
 **/

void ask_shp_status(void)
{
    if (profile_index == PROFILE1)
    {   
        Serial_CameraSend(Ask_Profile1_Sharpness_EEPROM);
    }

    if (profile_index == PROFILE2)
    {   
        Serial_CameraSend(Ask_Profile2_Sharpness_EEPROM);
    }

    if (profile_index == PROFILE3)
    {   
        Serial_CameraSend(Ask_Profile3_Sharpness_EEPROM);
    }

    if (profile_index == PROFILE4)
    {   
        Serial_CameraSend(Ask_Profile4_Sharpness_EEPROM);
    }

    if (profile_index == PROFILE5)
    {   
        Serial_CameraSend(Ask_Profile5_Sharpness_EEPROM);
    }

    return;
}

/**
 * @brief Deletes selected characters from the display based on the specified row and column numbers.
 * @details This interface-level function is called by the `check_HomeMenuStatus` and `show_MainMenu` functions. 
 * It checks the `columnNumber` and `rowNumber` variables and deletes the predefined number of characters according to the selected values.
 * 
 * @param[in] rowNumber The row number from which characters will be deleted.
 * @param[in] columnNumber The column number indicating how many characters to delete.
 * @note This function relies on the `print_onScreen` functions for display operations.
 * @dependency Depends on the `print_onScreen` functions for execution.
 * @risk No specific risks are associated with this function.
 * @req DL_CHR_SW: This function provides c code for delete selected characters from the display based on the specified row and column numbers.
 **/

void delete_selection(const int32_t row_number, const int32_t column_number)
{
    switch (column_number)
    {
        case 1:
        {
            delete_selection_column1(row_number);
            break;
        }     
        case 2:
        {
            delete_selection_column2(row_number);
            break;
        }   
        case 3:
        {
            delete_selection_column3(row_number);
            break;
        }   
        case 4:
        {
            delete_selection_column4(row_number);
            break;
        }  
        case 5:
        {
            delete_selection_column5(row_number);
            break;
        }   
        default:
        {
            break;
        } 
    }
}

/**
 * @brief Deletes characters from the specified column based on the input column number.
 * @details This application-level function is called by the `Front_ButtonLongPressFunctionality` function. 
 * It checks the `columnNumber` variable and deletes a predefined number of characters according to the selected value.
 * 
 * @param[in] columnNumber The column number from which characters will be deleted.
 * @note This function relies on the `print_onScreen` functions for display operations.
 * @dependency Depends on the `print_onScreen` functions for execution.
 * @risk No specific risks are associated with this function.
 * @req DL_DC_SW: This provides c code for deletes characters from the specified column based on the input column number.
 **/
 
void delete_column(const int32_t column_number)
{
    switch (column_number)
    {
        case 1:
        {
            print_on_screen(PointToC1Line1Address, Delete14Characters);
            print_on_screen(PointToC1Line2Address, Delete14Characters);
            print_on_screen(PointToC1Line3Address, Delete14Characters);
            print_on_screen(PointToC1Line4Address, Delete14Characters);
            print_on_screen(PointToC1Line5Address, Delete14Characters);
            print_on_screen(PointToC1Line6Address, Delete14Characters);
            print_on_screen(PointToC1Line7Address, Delete14Characters);
            print_on_screen(PointToC1Line8Address, Delete14Characters);
            print_on_screen(PointToC1Line9Address, Delete14Characters);
            print_on_screen(PointToC1Line10Address, Delete14Characters);
            break;
        }
        case 2:
        {
            print_on_screen(PointToC2Line1Address, Delete12Characters);
            print_on_screen(PointToC2Line2Address, Delete12Characters);
            print_on_screen(PointToC2Line3Address, Delete12Characters);
            print_on_screen(PointToC2Line4Address, Delete12Characters);
            print_on_screen(PointToC2Line5Address, Delete12Characters);
            print_on_screen(PointToC2Line6Address, Delete12Characters);
            print_on_screen(PointToC2Line7Address, Delete12Characters);
            print_on_screen(PointToC2Line8Address, Delete12Characters);
            print_on_screen(PointToC2Line9Address, Delete12Characters);
            print_on_screen(PointToC2Line10Address, Delete12Characters);
            break;
        }
        case 3:
        {
            print_on_screen(PointToC3Line1Address, Delete12Characters);
            print_on_screen(PointToC3Line2Address, Delete12Characters);
            print_on_screen(PointToC3Line3Address, Delete12Characters);
            print_on_screen(PointToC3Line4Address, Delete12Characters);
            print_on_screen(PointToC3Line5Address, Delete12Characters);
            print_on_screen(PointToC3Line6Address, Delete12Characters);
            print_on_screen(PointToC3Line7Address, Delete12Characters);
            print_on_screen(PointToC3Line8Address, Delete12Characters);
            break;
        }
        case 4:
        {
            print_on_screen(PointToC4Line1Address, Delete12Characters);
            print_on_screen(PointToC4Line2Address, Delete12Characters);
            print_on_screen(PointToC4Line3Address, Delete12Characters);
            print_on_screen(PointToC4Line4Address, Delete12Characters);
            print_on_screen(PointToC4Line5Address, Delete12Characters);
            print_on_screen(PointToC4Line6Address, Delete12Characters);
            print_on_screen(PointToC4Line7Address, Delete12Characters);
            print_on_screen(PointToC4Line8Address, Delete12Characters);
            break;
        }
        case 5:
        {
            print_on_screen(PointToC5Line1Address, Delete11Characters);
            print_on_screen(PointToC5Line2Address, Delete11Characters);
            print_on_screen(PointToC5Line3Address, Delete11Characters);
            print_on_screen(PointToC5Line4Address, Delete11Characters);
            print_on_screen(PointToC5Line5Address, Delete11Characters);
            print_on_screen(PointToC5Line6Address, Delete11Characters);
            print_on_screen(PointToC5Line7Address, Delete11Characters);
            print_on_screen(PointToC5Line8Address, Delete11Characters);
            break;
        }
        default:
        {
            // In case has an invalid value
            // Log error or handle unexpected value
            break;
        }
    }
    return;
}

/**
 * @brief Clears the entire menu from the surgical monitor.
 * @details This application-level function is called by `check_SelectionStatus`, `SW6_LongPressFunctionality`, and `update_ScreenUseTimer` to remove all displayed items from the screen.
 * 
 * @param[in] N/A No input parameters required.
 * @param[out] N/A No output parameters produced.
 * @dependency Relies on the `print_onScreen` functions for proper execution.
 * @risk No specific risks associated with this function.
 * @req CLR_MENU_SR_SW: This provides the c code to clear entire menu from the surgical monitor.
 **/
 
void delete_screen(void)
{
    print_on_screen(PointToMidScreenL1Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line1Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL2Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line2Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL3Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line3Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL4Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line4Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL5Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line5Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL6Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line6Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL7Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line7Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL8Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line8Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL9Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line9Address,
                    Delete28Characters);
    print_on_screen(PointToMidScreenL10Address,
                    Delete28Characters);
    print_on_screen(PointToC1Line10Address,
                    Delete28Characters);
    return;
}

/**
 * @brief Displays menu elements in specified columns on the surgical monitor.
 * @details This application-level function, called by `show_MainMenu`, uses the `columnNumber` to determine the layout of menu items across different columns, utilizing a switch case for implementation.
 * 
 * @param[in] columnNumber The index of the column to display.
 * @param[in] C1 Pointer to the first menu item.
 * @param[in] C2 Pointer to the second menu item.
 * @param[in] C3 Pointer to the third menu item.
 * @param[in] C4 Pointer to the fourth menu item.
 * @param[in] C5 Pointer to the fifth menu item.
 * @param[in] C6 Pointer to the sixth menu item.
 * @param[out] N/A No output parameters produced.
 * @dependency Relies on the `print_onScreen` functions for display functionality.
 * @risk No specific risks associated with this function.
 * @req DL_MENU_SW: This provides c code to display menu elements in specified columns on the surgical monitor.
 **/
 
static inline void print_column(const int32_t column_number, constcharptr c1, constcharptr c2,
                                constcharptr c3, constcharptr c4, constcharptr c5, constcharptr c6)
{
    switch (column_number)
    {
        case 1:
        {
            print_on_screen(Column1Line2Address, c1);
            print_on_screen(Column1Line3Address, c2);
            print_on_screen(Column1Line4Address, c3);
            print_on_screen(Column1Line5Address, c4);
            print_on_screen(Column1Line6Address, c5);
            print_on_screen(Column1Line7Address, c6);
            break;
        }

        case 2:
        {
            print_on_screen(Column2Line2Address, c1);
            print_on_screen(Column2Line3Address, c2);
            print_on_screen(Column2Line4Address, c3);
            print_on_screen(Column2Line5Address, c4);
            print_on_screen(Column2Line6Address, c5);
            print_on_screen(Column2Line7Address, c6);
            break;
        }

        case 3:
        {
            print_on_screen(Column3Line2Address, c1);
            print_on_screen(Column3Line3Address, c2);
            print_on_screen(Column3Line4Address, c3);
            print_on_screen(Column3Line5Address, c4);
            print_on_screen(Column3Line6Address, c5);
            print_on_screen(Column3Line7Address, c6);
            break;
        }

        case 4:
        {
            print_on_screen(Column4Line2Address, c1);
            print_on_screen(Column4Line3Address, c2);
            print_on_screen(Column4Line4Address, c3);
            print_on_screen(Column4Line5Address, c4);
            print_on_screen(Column4Line6Address, c5);
            print_on_screen(Column4Line7Address, c6);
            break;
        }

        case 5:
        {
            print_on_screen(Column5Line2Address, c1);
            print_on_screen(Column5Line3Address, c2);
            print_on_screen(Column5Line4Address, c3);
            print_on_screen(Column5Line5Address, c4);
            print_on_screen(Column5Line6Address, c5);
            print_on_screen(Column5Line7Address, c6);
            break;
        }

        default:
        {
            // Do Nothing
            break;
        }
    }

    return;
}

/**
 * @brief Sends a message to be displayed on the surgical monitor.
 * @details This interface-level function, called by `scroll_throughMenu`, `PrintColumn`, `point_toOption`, and `deletepoint_toOption`, 
 *  takes the address of the target column and line, along with the message to be printed.
 * 
 * @param[in] Address Pointer to the address of the target column and line.
 * @param[in] Message Pointer to the message to be displayed on the monitor.
 * @param[out] N/A No output parameters produced.
 * @dependency Relies on the `Serial_CameraSend` functions for communication with the display.
 * @risk No specific risks associated with this function.
 * @req PS_MESS_SW: This provides c code for sends a message to be displayed on the surgical monitor.
 **/
 
static inline void print_on_screen(constcharptr address, constcharptr message)
{
    Serial_CameraSend(address);
    Serial_CameraSend(message);
    return;
}

/**
 * @brief Manages the enhancement selection process in the user interface.
 * @details This function is responsible for updating the enhancement selection
 *  by deleting obsolete options, displaying the current selection message,
 *  and focusing on the relevant enhancement mode. It is typically called when 
 *  a user navigates through options related to image enhancement.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on several helper functions:
 *  - `delete_point_to_option` for removing options.
 *  - `print_on_screen` for displaying messages on the monitor.
 *  - `delete_selection` for managing previous selections.
 *  - `show_enhancement_mode` for indicating the current enhancement mode.
 *  - `point_to_option` for setting focus on specific options.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line5Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_ENH_SEL_FUNC: This function updates the enhancement selection
 *  in the user interface based on user actions.
 */


void enhancement_selection_function(void)
{
    delete_point_to_option(PointToC1Line5Address);
    delete_point_to_option(PointToC3Line5Address);
    delete_point_to_option(PointToC4Line5Address);
    print_on_screen(Column2Line5Address, Write_Selection);
    delete_selection(delete_sel_val_5, delete_sel_val_3);
    show_enhancement_mode();
    point_to_option(PointToC3Line5Address);
}

/**
 * @brief Activates the enhancement mode in the user interface.
 * @details This function manages the display and selection of options when 
 *  the enhancement feature is turned on. It cleans up obsolete selections, 
 *  updates the display to inform the user about the current state, and sets 
 *  the focus on the relevant option.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on several helper functions:
 *  - `delete_point_to_option` for removing points of interest from the UI.
 *  - `delete_selection` for managing previous selections.
 *  - `print_on_screen` for displaying messages on the monitor.
 *  - `point_to_option` for setting focus on specific options.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line5Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_ENH_ON_FUNC: This function handles the activation of the enhancement mode
 *  in the user interface.
 */

void enhancement_on_function(void)
{
    delete_point_to_option(PointToC1Line5Address);
    delete_point_to_option(PointToC4Line5Address);
    delete_selection(delete_sel_val_5, delete_sel_val_2);
    print_on_screen(Column3Line5Address, Write_ENH_ON);
    print_on_screen(Column4Line5Address, Write_ENH_OFF);
    point_to_option(PointToC3Line5Address);
}

/**
 * @brief Deactivates the enhancement mode in the user interface.
 * @details This function manages the display and selection of options when 
 *  the enhancement feature is turned off. It removes obsolete selections, 
 *  updates the display to reflect the current state, and sets focus on the 
 *  relevant option.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on several helper functions:
 *  - `delete_point_to_option` for removing points of interest from the UI.
 *  - `delete_selection` for managing previous selections.
 *  - `print_on_screen` for displaying messages on the monitor.
 *  - `point_to_option` for setting focus on specific options.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line5Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_ENH_OFF_FUNC: This function handles the deactivation of the enhancement mode
 *  in the user interface.
 */


void enhancement_off_function(void)
{
    delete_point_to_option(PointToC1Line5Address);
    delete_point_to_option(PointToC3Line5Address);
    delete_selection(delete_sel_val_5, delete_sel_val_2);
    print_on_screen(Column3Line5Address, Write_ENH_ON);
    print_on_screen(Column4Line5Address, Write_ENH_OFF);
    point_to_option(PointToC4Line5Address);
}

/**
 * @brief Manages the selection of the white balance option in the user interface.
 * @details This function handles the adjustments related to the white balance
 *  feature. It updates the display by removing certain options and setting 
 *  focus on the relevant selection for user interaction.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line7Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_WB_OPTION_FUNC: This function handles the user interface
 *  selection related to the white balance feature.
 */

void white_balance_option_function(void)
{
    delete_point_to_option(PointToC1Line7Address);
    point_to_option(PointToC1Line2Address);
    delete_point_to_option(PointToC1Line3Address);
} 

/**
 * @brief Manages the selection of the sharpness option in the user interface.
 * @details This function handles the adjustments related to the sharpness 
 *  feature. It updates the display by removing certain options and setting 
 *  focus on the relevant selection for user interaction.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line2Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_SHARP_OPTION_FUNC: This function handles the user interface
 *  selection related to the sharpness feature.
 */
 
void sharpness_option_function(void)
{
    delete_point_to_option(PointToC1Line2Address);
    point_to_option(PointToC1Line3Address);
    delete_point_to_option(PointToC1Line4Address);
} 

/**
 * @brief Manages the selection of the profile option in the user interface.
 * @details This function handles the adjustments related to the profile feature. 
 *  It updates the display by removing certain options and setting focus 
 *  on the relevant selection for user interaction.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line3Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_PROFILE_OPTION_FUNC: This function handles the user interface
 *  selection related to the profile feature.
 */

void profile_option_function(void)
{
    delete_point_to_option(PointToC1Line3Address);
    point_to_option(PointToC1Line4Address);
    delete_point_to_option(PointToC1Line5Address);
}

/**
 * @brief Manages the selection of the enhancement option in the user interface.
 * @details This function handles the adjustments related to the enhancement feature. 
 *  It updates the display by removing certain options and setting focus 
 *  on the relevant selection for user interaction.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC3Line4Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_ENHANCEMENT_OPTION_FUNC: This function handles the user interface
 *  selection related to the enhancement feature.
 */

void enhancement_option_function(void)
{
    delete_point_to_option(PointToC3Line4Address);
    delete_point_to_option(PointToC4Line4Address);
    delete_point_to_option(PointToC1Line4Address);
    point_to_option(PointToC1Line5Address);
    delete_point_to_option(PointToC1Line6Address);
}

/**
 * @brief Manages the selection of the zoom option in the user interface.
 * @details This function handles the adjustments related to the zoom feature. 
 *  It updates the display by removing certain options and setting focus 
 *  on the relevant selection for user interaction.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line5Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_ZOOM_OPTION_FUNC: This function handles the user interface
 *  selection related to the zoom feature.
 */


void zoom_option_function(void)
{
    delete_point_to_option(PointToC1Line5Address);
    point_to_option(PointToC1Line6Address);
    delete_point_to_option(PointToC1Line7Address);
}

/**
 * @brief Manages the selection of the saturation option in the user interface.
 * @details This function handles the adjustments related to the saturation feature. 
 *  It updates the display by removing certain options and setting focus 
 *  on the relevant selection for user interaction.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line6Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_SATURATION_OPTION_FUNC: This function handles the user interface
 *  selection related to the saturation feature.
 */

void saturation_option_function(void)
{
    delete_point_to_option(PointToC1Line6Address);
    point_to_option(PointToC1Line7Address);
    delete_point_to_option(PointToC1Line2Address);    
}

/**
 * @brief Manages the selection of the brightness option in the user interface.
 * @details This function handles the adjustments related to the brightness feature. 
 *  It updates the display by removing certain options and setting focus 
 *  on the relevant selection for user interaction.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line9Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_BRIGHTNESS_OPTION_FUNC: This function handles the user interface
 *  selection related to the brightness feature.
 */

void ls_brightness_option_function(void)
{
    delete_point_to_option(PointToC1Line9Address);
    point_to_option(PointToC1Line10Address);
    delete_point_to_option(PointToC1Line2Address);
}

/**
 * @brief Manages the confirmation options for white balance adjustments in the user interface.
 * @details This function handles the display and selection of confirmation and cancellation
 *  options related to white balance settings. It updates the display by removing certain 
 *  options and setting focus on the confirmation choice.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option`, `point_to_option`, 
 *  and `print_on_screen` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line2Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_WB_CONFIRM_OPTION_FUNC: This function handles the user interface
 *  selection for confirming or canceling white balance adjustments.
 */

void wb_confirm_option_function(void)
{
    delete_point_to_option(PointToC1Line2Address);
    delete_point_to_option(PointToC3Line2Address);
    point_to_option(PointToC2Line2Address);
    print_on_screen(Column2Line2Address, Write_Confirm);
    print_on_screen(Column3Line2Address, Write_Cancel);
}

/**
 * @brief Manages the cancellation options for white balance adjustments in the user interface.
 * @details This function handles the display and selection of cancellation options 
 *  related to white balance settings. It updates the display by removing the 
 *  confirmation option and setting focus on the cancellation choice.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option` and 
 *  `point_to_option` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC2Line2Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_WB_CANCEL_OPTION_FUNC: This function handles the user interface
 *  selection for canceling white balance adjustments.
 */

void wb_cancel_option_function(void)
{
    delete_point_to_option(PointToC2Line2Address);
    point_to_option(PointToC3Line2Address);
}

/**
 * @brief Manages the display and selection of sharpness levels in the user interface.
 * @details This function handles the adjustments related to sharpness levels. 
 *  It updates the display by removing certain options, setting focus on the 
 *  relevant selection, and displaying the current sharpness level.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option`, `point_to_option`, 
 *  `print_on_screen`, and `show_sharpness_level` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line3Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_SHARPNESS_LEVEL_FUNC: This function handles the user interface
 *  selection related to sharpness levels.
 */
 
void sharpness_level_function(void)
{
    delete_point_to_option(PointToC1Line3Address);
    point_to_option(PointToC3Line3Address);
    print_on_screen(Column2Line3Address, Write_Level);
    show_sharpness_level();
}

/**
 * @brief Manages the selection of profile settings in the user interface.
 * @details This function handles the adjustments related to profile selection. 
 *  It updates the display by removing certain options, setting focus on the 
 *  relevant selection, and showing the current profile status.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `delete_point_to_option`, `point_to_option`, 
 *  `print_on_screen`, and `show_profile_status` functions to manage UI elements.
 * @risk There is a potential risk of dereferencing invalid memory addresses 
 *  if the pointers (e.g., PointToC1Line4Address, etc.) are not valid or if
 *  the functions do not handle errors correctly.
 * @req PS_PROFILE_SELECTION_FUNC: This function handles the user interface
 *  selection related to profiles.
 */
 
void profile_selection_function(void)
{
    delete_point_to_option(PointToC1Line4Address);
    point_to_option(PointToC3Line4Address);
    print_on_screen(Column2Line4Address, Write_Selection);
    show_profile_status();
}

/**
 * @brief Adjusts the saturation level based on the current profile index for profile one.
 * @details This function determines whether to apply a low or high saturation level 
 *  adjustment to profile one based on the current saturation level index. 
 *  It calls the appropriate function to handle the adjustment based on the 
 *  index comparison with the predefined constant COLORLEVEL16.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `per_sat_lev_on_prof_one_low` 
 *  and `per_sat_lev_on_prof_one_high` functions to apply the respective adjustments.
 * @risk There is a potential risk of using an invalid `stu_index` if it 
 *  is not properly initialized or validated, which could lead to unintended behavior.
 * @req PS_PER_SAT_LEV_ON_PROF_ONE: This function adjusts the saturation level 
 *  based on the profile settings for profile one.
 */


void per_sat_lev_on_prof_one(void)
{
    if (stu_index <= COLORLEVEL16) 
    {
        per_sat_lev_on_prof_one_low();
    }
    else 
    {
        per_sat_lev_on_prof_one_high();
    }
}

/**
 * @brief Applies the low saturation level adjustments for profile one.
 * @details This function sends the appropriate saturation level commands to the camera 
 *  based on the current saturation level index (stu_index). It utilizes a switch statement 
 *  to determine the correct saturation level, sending corresponding commands for both 
 *  EEPROM and RAM storage.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `Serial_CameraSend` function to communicate 
 *  with the camera system for applying saturation levels.
 * @risk There is a potential risk of using an invalid `stu_index` if it 
 *  is not properly initialized or validated, which could lead to unintended behavior.
 * @req PS_PER_SAT_LEV_ON_PROF_ONE_LOW: This function applies low saturation levels 
 *  for profile one based on the saturation index.
 */

void per_sat_lev_on_prof_one_low(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL0: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile1_RAM);
            break;
        }
        case COLORLEVEL1: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile1_RAM);
            break;
        }
        case COLORLEVEL2: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile1_RAM);
            break;
        }
        case COLORLEVEL3: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile1_RAM);
            break;
        }
        case COLORLEVEL4: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile1_RAM);
            break;
        }
        case COLORLEVEL5: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile1_RAM);
            break;
        }
        case COLORLEVEL6: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile1_RAM);
            break;
        }
        case COLORLEVEL7: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile1_RAM);
            break;
        }
        case COLORLEVEL8: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile1_RAM);
            break;
        }
        case COLORLEVEL9: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile1_RAM);
            break;
        }
        case COLORLEVEL10: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile1_RAM);
            break;
        }
        case COLORLEVEL11: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile1_RAM);
            break;
        }
        case COLORLEVEL12: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile1_RAM);
            break;
        }
        case COLORLEVEL13: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile1_RAM);
            break;
        }
        case COLORLEVEL14: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile1_RAM);
            break;
        }
        case COLORLEVEL15: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile1_RAM);
            break;
        }
        case COLORLEVEL16: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile1_RAM);
            break;
        }
        default:
        {
            break;
        }
    }
}

/**
 * @brief Applies the high saturation level adjustments for profile one.
 * @details This function sends the appropriate saturation level commands to the camera 
 *  based on the current saturation level index (stu_index) for higher saturation levels. 
 *  It utilizes a switch statement to determine the correct saturation level, sending 
 *  corresponding commands for both EEPROM and RAM storage.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `Serial_CameraSend` function to communicate 
 *  with the camera system for applying saturation levels.
 * @risk There is a potential risk of using an invalid `stu_index` if it 
 *  is not properly initialized or validated, which could lead to unintended behavior.
 * @req PS_PER_SAT_LEV_ON_PROF_ONE_HIGH: This function applies high saturation levels 
 *  for profile one based on the saturation index.
 */
 
void per_sat_lev_on_prof_one_high(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL17: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile1_RAM);
            break;
        }
        case COLORLEVEL18: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile1_RAM);
            break;
        }
        case COLORLEVEL19: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile1_RAM);
            break;
        }
        case COLORLEVEL20: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile1_RAM);
            break;
        }
        case COLORLEVEL21: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile1_RAM);
            break;
        }
        case COLORLEVEL22: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile1_RAM);
            break;
        }
        case COLORLEVEL23: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile1_RAM);
            break;
        }
        case COLORLEVEL24: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile1_RAM);
            break;
        }
        case COLORLEVEL25: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile1_RAM);
            break;
        }
        case COLORLEVEL26: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile1_RAM);
            break;
        }
        case COLORLEVEL27: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile1_RAM);
            break;
        }
        case COLORLEVEL28: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile1_RAM);
            break;
        }
        case COLORLEVEL29: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile1_RAM);
            break;
        }
        case COLORLEVEL30: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile1_RAM);
            break;
        }
        case COLORLEVEL31: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile1_RAM);
            break;
        }
        case COLORLEVEL32: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile1_RAM);
            break;
        }
        case COLORLEVEL33: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile1_RAM);
            break;
        }
        case COLORLEVEL34: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile1_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile1_RAM);
            break;
        }
        default:
        {
            break;
        }
    }
}

/**
 * @brief Adjusts the saturation level based on the current profile index for profile two.
 * @details This function determines whether to apply a low or high saturation level 
 *  adjustment to profile two based on the current saturation level index. 
 *  It calls the appropriate function to handle the adjustment based on the 
 *  index comparison with the predefined constant COLORLEVEL16.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `per_sat_lev_on_prof_two_low` 
 *  and `per_sat_lev_on_prof_two_high` functions to apply the respective adjustments.
 * @risk There is a potential risk of using an invalid `stu_index` if it 
 *  is not properly initialized or validated, which could lead to unintended behavior.
 * @req PS_PER_SAT_LEV_ON_PROF_TWO: This function adjusts the saturation level 
 *  based on the profile settings for profile two.
 */
 
void per_sat_lev_on_prof_two(void)
{
    if (stu_index <= COLORLEVEL16) 
    {
        per_sat_lev_on_prof_two_low();
    }
    else 
    {
        per_sat_lev_on_prof_two_high();
    }
}

/**
 * @brief Applies the low saturation level adjustments for profile two.
 * @details This function sends the appropriate saturation level commands to the camera 
 *  based on the current saturation level index (stu_index) for lower saturation levels. 
 *  It utilizes a switch statement to determine the correct saturation level, sending 
 *  corresponding commands for both EEPROM and RAM storage.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `Serial_CameraSend` function to communicate 
 *  with the camera system for applying saturation levels.
 * @risk There is a potential risk of using an invalid `stu_index` if it 
 *  is not properly initialized or validated, which could lead to unintended behavior.
 * @req PS_PER_SAT_LEV_ON_PROF_TWO_LOW: This function applies low saturation levels 
 *  for profile two based on the saturation index.
 */
 
void per_sat_lev_on_prof_two_low(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL0: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile2_RAM);
            break;
        }
        case COLORLEVEL1: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile2_RAM);
            break;
        }
        case COLORLEVEL2: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile2_RAM); 
            break;
        }
        case COLORLEVEL3: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile2_RAM);
            break;
        }
        case COLORLEVEL4: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile2_RAM); 
            break;
        }
        case COLORLEVEL5: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile2_RAM);
            break;
        }
        case COLORLEVEL6: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile2_RAM);
            break;
        }
        case COLORLEVEL7: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile2_RAM);
            break;
        }
        case COLORLEVEL8: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile2_RAM);
            break;
        }
        case COLORLEVEL9: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile2_RAM);
            break;
        }
        case COLORLEVEL10: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile2_RAM);
            break;
        }
        case COLORLEVEL11: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile2_RAM);
            break;
        }
        case COLORLEVEL12: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile2_RAM);
            break;
        }
        case COLORLEVEL13: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile2_RAM);
            break;
        }
        case COLORLEVEL14: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile2_RAM);
            break;
        }
        case COLORLEVEL15: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile2_RAM);
            break;
        }
        case COLORLEVEL16: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile2_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Applies the high saturation level adjustments for profile two.
 * @details This function sends the appropriate saturation level commands to the camera 
 *  based on the current saturation level index (stu_index) for higher saturation levels. 
 *  It utilizes a switch statement to determine the correct saturation level, sending 
 *  corresponding commands for both EEPROM and RAM storage.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the `Serial_CameraSend` function to communicate 
 *  with the camera system for applying saturation levels.
 * @risk There is a potential risk of using an invalid `stu_index` if it 
 *  is not properly initialized or validated, which could lead to unintended behavior.
 * @req PS_PER_SAT_LEV_ON_PROF_TWO_HIGH: This function applies high saturation levels 
 *  for profile two based on the saturation index.
 */
 
void per_sat_lev_on_prof_two_high(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL17: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile2_RAM);
            break;
        }
        case COLORLEVEL18: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile2_RAM);
            break;
        }
        case COLORLEVEL19: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile2_RAM);
            break;
        }
        case COLORLEVEL20: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile2_RAM);
            break;
        }
        case COLORLEVEL21: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile2_RAM);
            break;
        }
        case COLORLEVEL22: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile2_RAM);
            break;
        }
        case COLORLEVEL23: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile2_RAM);
            break;
        }
        case COLORLEVEL24: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile2_RAM);
            break;
        }
        case COLORLEVEL25: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile2_RAM);
            break;
        }
        case COLORLEVEL26: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile2_RAM);
            break;
        }
        case COLORLEVEL27: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile2_RAM);
            break;
        }
        case COLORLEVEL28: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile2_RAM);
            break;
        }
        case COLORLEVEL29: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile2_RAM);
            break;
        }
        case COLORLEVEL30: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile2_RAM);
            break;
        }
        case COLORLEVEL31: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile2_RAM);
            break;
        }
        case COLORLEVEL32: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile2_RAM);
            break;
        }
        case COLORLEVEL33: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile2_RAM);
            break;
        }
        case COLORLEVEL34: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile2_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile2_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Applies the saturation level adjustments for profile three.
 * @details This function determines whether to apply low or high saturation level settings
 *  for profile three based on the current saturation level index (stu_index). 
 *  If the index is less than or equal to COLORLEVEL16, it calls 
 *  `per_sat_lev_on_prof_three_low()`, otherwise it calls 
 *  `per_sat_lev_on_prof_three_high()`.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the proper initialization of the `stu_index` 
 *  variable and the existence of the corresponding low and high saturation level functions.
 * @risk If `stu_index` is not properly validated, calling the respective functions 
 *  may result in unintended behavior.
 * @req PS_PER_SAT_LEV_ON_PROF_THREE: This function manages saturation level settings 
 *  for profile three based on the saturation index.
 */
 
void per_sat_lev_on_prof_three(void)
{
    if (stu_index <= COLORLEVEL16) 
    {
        per_sat_lev_on_prof_three_low();
    }
    else 
    {
        per_sat_lev_on_prof_three_high();
    }
}

/**
 * @brief Applies the low saturation level adjustments for profile three.
 * @details This function sends the appropriate saturation level commands to the 
 *  serial camera based on the current saturation level index (stu_index). 
 *  It uses a switch statement to match the index with defined color levels, 
 *  calling the corresponding commands for each case.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the correct initialization of the `stu_index`
 *  variable and the existence of corresponding saturation commands.
 * @risk If `stu_index` is outside the defined range, the default case will be executed,
 *  which does nothing, potentially leading to confusion or inaction.
 * @req PS_PER_SAT_LEV_ON_PROF_THREE_LOW: This function manages saturation level 
 *  settings for profile three based on the saturation index.
 */
 
void per_sat_lev_on_prof_three_low(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL0:
        {
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile3_RAM);
            break;
        }
        case COLORLEVEL1:
        {
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile3_RAM);
            break;
        }
        case COLORLEVEL2:
        {
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile3_RAM);
            break;
        }
        case COLORLEVEL3:
        {
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile3_RAM);
            break;
        }
        case COLORLEVEL4:
        {
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile3_RAM);
            break;
        }
        case COLORLEVEL5:
        {
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile3_RAM);
            break;
        }
        case COLORLEVEL6:
        {
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile3_RAM);
            break;
        }
        case COLORLEVEL7:
        {
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile3_RAM);
            break;
        }
        case COLORLEVEL8:
        {
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile3_RAM);
            break;
        }
        case COLORLEVEL9:
        {
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile3_RAM);
            break;
        }
        case COLORLEVEL10:
        {
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile3_RAM);
            break;
        }
        case COLORLEVEL11:
        {
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile3_RAM);
            break;
        }
        case COLORLEVEL12:
        {
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile3_RAM);
            break;
        }
        case COLORLEVEL13:
        {
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile3_RAM);
            break;
        }
        case COLORLEVEL14:
        {
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile3_RAM);
            break;
        }
        case COLORLEVEL15:
        {
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile3_RAM);
            break;
        }
        case COLORLEVEL16:
        {
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile3_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Applies the high saturation level adjustments for profile three.
 * @details This function sends the appropriate saturation level commands to the 
 *  serial camera based on the current saturation level index (stu_index). 
 *  It uses a switch statement to match the index with defined color levels, 
 *  calling the corresponding commands for each case.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the correct initialization of the `stu_index`
 *  variable and the existence of corresponding saturation commands.
 * @risk If `stu_index` is outside the defined range, the default case will be executed,
 *  which does nothing, potentially leading to confusion or inaction.
 * @req PS_PER_SAT_LEV_ON_PROF_THREE_HIGH: This function manages saturation level 
 *  settings for profile three based on the saturation index.
 */

void per_sat_lev_on_prof_three_high(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL17:
        {
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile3_RAM);
            break;
        }
        case COLORLEVEL18:
        {
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile3_RAM);
            break;
        }
        case COLORLEVEL19:
        {
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile3_RAM);
            break;
        }
        case COLORLEVEL20:
        {
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile3_RAM);
            break;
        }
        case COLORLEVEL21:
        {
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile3_RAM);
            break;
        }
        case COLORLEVEL22:
        {
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile3_RAM);
            break;
        }
        case COLORLEVEL23:
        {
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile3_RAM);
            break;
        }
        case COLORLEVEL24:
        {
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile3_RAM);
            break;
        }
        case COLORLEVEL25:
        {
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile3_RAM);
            break;
        }
        case COLORLEVEL26:
        {
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile3_RAM);
            break;
        }
        case COLORLEVEL27:
        {
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile3_RAM);
            break;
        }
        case COLORLEVEL28:
        {
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile3_RAM);
            break;
        }
        case COLORLEVEL29:
        {
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile3_RAM);
            break;
        }
        case COLORLEVEL30:
        {
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile3_RAM);
            break;
        }
        case COLORLEVEL31:
        {
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile3_RAM);
            break;
        }
        case COLORLEVEL32:
        {
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile3_RAM);
            break;
        }
        case COLORLEVEL33:
        {
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile3_RAM);
            break;
        }
        case COLORLEVEL34:
        {
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile3_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile3_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Applies the saturation level adjustments for profile four.
 * @details This function determines whether to call the low or high saturation 
 *  level functions based on the current saturation level index (`stu_index`). 
 *  If the index is less than or equal to COLORLEVEL16, it calls 
 *  `per_sat_lev_on_prof_four_low()`. Otherwise, it calls 
 *  `per_sat_lev_on_prof_four_high()`.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A No output parameters produced.
 * @dependency This function relies on the correct initialization of the `stu_index`
 *  variable.
 * @risk If `stu_index` is outside the expected range, there may be unintended behavior 
 *  in the called functions.
 * @req PS_PER_SAT_LEV_ON_PROF_FOUR: This function manages saturation level 
 *  settings for profile four based on the saturation index.
 */
 
void per_sat_lev_on_prof_four(void)
{
    if (stu_index <= COLORLEVEL16) 
    {
        per_sat_lev_on_prof_four_low();
    }
    else 
    {
        per_sat_lev_on_prof_four_high();
    }
}

/**
 * @brief Applies low saturation level settings for profile four.
 * @details This function sends saturation settings to the camera based on
 *  the current student index (stu_index). It uses a switch statement to 
 *  determine the appropriate saturation level settings to apply.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes that the constants COLORLEVEL0 to
 *  COLORLEVEL16 and the function Serial_CameraSend are defined.
 * @risk If stu_index is not in the expected range, no action will be taken.
 * @req PS_APPLY_SATURATION_PROFILE4_LOW: This function manages the 
 *  application of low saturation settings for profile four.
 */

void per_sat_lev_on_prof_four_low(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL0: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile4_RAM);
            break;
        }
        case COLORLEVEL1: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile4_RAM);
            break;
        }
        case COLORLEVEL2: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile4_RAM);
            break;
        }
        case COLORLEVEL3: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile4_RAM);
            break;
        }
        case COLORLEVEL4: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile4_RAM);
            break;
        }
        case COLORLEVEL5: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile4_RAM);
            break;
        }
        case COLORLEVEL6: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile4_RAM);
            break;
        }
        case COLORLEVEL7: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile4_RAM);
            break;
        }
        case COLORLEVEL8: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile4_RAM);
            break;
        }
        case COLORLEVEL9: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile4_RAM);
            break;
        }
        case COLORLEVEL10: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile4_RAM);
            break;
        }
        case COLORLEVEL11: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile4_RAM);
            break;
        }
        case COLORLEVEL12: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile4_RAM);
            break;
        }
        case COLORLEVEL13: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile4_RAM);
            break;
        }
        case COLORLEVEL14: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile4_RAM);
            break;
        }
        case COLORLEVEL15: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile4_RAM);
            break;
        }
        case COLORLEVEL16: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile4_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Applies high saturation level settings for profile four.
 * @details This function sends saturation settings to the camera based on
 *  the current student index (stu_index). It uses a switch statement to 
 *  determine the appropriate saturation level settings to apply.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes that the constants COLORLEVEL17 to
 *  COLORLEVEL34 and the function Serial_CameraSend are defined.
 * @risk If stu_index is not in the expected range, no action will be taken.
 * @req PS_APPLY_SATURATION_PROFILE4_HIGH: This function manages the 
 *  application of high saturation settings for profile four.
 */
 
void per_sat_lev_on_prof_four_high(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL17: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile4_RAM);
            break;
        }
        case COLORLEVEL18: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile4_RAM);
            break;
        }
        case COLORLEVEL19: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile4_RAM);
            break;
        }
        case COLORLEVEL20: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile4_RAM);
            break;
        }
        case COLORLEVEL21: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile4_RAM);
            break;
        }

        case COLORLEVEL22: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile4_RAM);
            break;
        }
        case COLORLEVEL23: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile4_RAM);
            break;
        }
        case COLORLEVEL24: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile4_RAM);
            break;
        }
        case COLORLEVEL25: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile4_RAM);
            break;
        }
        case COLORLEVEL26: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile4_RAM);
            break;
        }
        case COLORLEVEL27: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile4_RAM);
            break;
        }
        case COLORLEVEL28: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile4_RAM);
            break;
        }
        case COLORLEVEL29: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile4_RAM);
            break;
        }
        case COLORLEVEL30: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile4_RAM);
            break;
        }
        case COLORLEVEL31: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile4_RAM);
            break;
        }
        case COLORLEVEL32: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile4_RAM);
            break;
        }
        case COLORLEVEL33: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile4_RAM);
            break;
        }
        case COLORLEVEL34: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile4_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile4_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Applies saturation level settings for profile five.
 * @details This function determines whether to apply low or high saturation
 *  settings based on the current student index (stu_index). It calls the
 *  appropriate function based on whether the index is less than or equal
 *  to COLORLEVEL16.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes that the constants COLORLEVEL16 and 
 *  the corresponding functions per_sat_lev_on_prof_five_low and 
 *  per_sat_lev_on_prof_five_high are defined.
 * @risk If stu_index is incorrectly set, it may lead to unintended behavior.
 * @req PS_APPLY_SATURATION_PROFILE5: This function manages the application 
 *  of saturation settings for profile five.
 */
 
void per_sat_lev_on_prof_five(void)
{
    if (stu_index <= COLORLEVEL16) 
    {
        per_sat_lev_on_prof_five_low();
    }
    else 
    {
        per_sat_lev_on_prof_five_high();
    }
}

/**
 * @brief Applies low saturation level settings for profile five.
 * @details This function sends saturation settings to the camera based 
 *  on the current student index (stu_index). It uses a switch statement 
 *  to determine the appropriate saturation settings based on the value 
 *  of stu_index.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes that the constants COLORLEVEL0 to 
 *  COLORLEVEL16 and the corresponding EEPROM and RAM settings are defined.
 * @risk If stu_index is outside the defined color levels, no action is taken.
 * @req PS_APPLY_SATURATION_PROFILE5_LOW: This function manages the 
 *  application of saturation settings for profile five at low levels.
 */
 
void per_sat_lev_on_prof_five_low(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL0: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel0_Profile5_RAM);
            break;
        }
        case COLORLEVEL1: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel1_Profile5_RAM);
            break;
        }
        case COLORLEVEL2: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel2_Profile5_RAM);
            break;
        }
        case COLORLEVEL3: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel3_Profile5_RAM);
            break;
        }
        case COLORLEVEL4: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel4_Profile5_RAM);
            break;
        }
        case COLORLEVEL5: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel5_Profile5_RAM);
            break;
        }
        case COLORLEVEL6: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel6_Profile5_RAM);
            break;
        }
        case COLORLEVEL7: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel7_Profile5_RAM);
            break;
        }
        case COLORLEVEL8: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel8_Profile5_RAM);
            break;
        }
        case COLORLEVEL9: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel9_Profile5_RAM);
            break;
        }
        case COLORLEVEL10: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel10_Profile5_RAM);
            break;
        }
        case COLORLEVEL11: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel11_Profile5_RAM);
            break;
        }
        case COLORLEVEL12: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel12_Profile5_RAM);
            break;
        }
        case COLORLEVEL13: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel13_Profile5_RAM);
            break;
        }
        case COLORLEVEL14: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel14_Profile5_RAM);
            break;
        }
        case COLORLEVEL15: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel15_Profile5_RAM);
            break;
        }
        case COLORLEVEL16: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel16_Profile5_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Applies high saturation level settings for profile five.
 * @details This function sends saturation settings to the camera based 
 *  on the current student index (stu_index). It uses a switch statement 
 *  to determine the appropriate saturation settings based on the value 
 *  of stu_index.
 * 
 * @param[in] N/A This function does not take any parameters.
 * @param[out] N/A This function does not return a value.
 * @dependency This function assumes that the constants COLORLEVEL17 to 
 *  COLORLEVEL34 and the corresponding EEPROM and RAM settings are defined.
 * @risk If stu_index is outside the defined color levels, no action is taken.
 * @req PS_APPLY_SATURATION_PROFILE5_HIGH: This function manages the 
 *  application of saturation settings for profile five at high levels.
 */

void per_sat_lev_on_prof_five_high(void)
{
    switch (stu_index) 
    {
        case COLORLEVEL17: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel17_Profile5_RAM);
            break;
        }
        case COLORLEVEL18: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel18_Profile5_RAM);
            break;
        }
        case COLORLEVEL19: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel19_Profile5_RAM);
            break;
        }
        case COLORLEVEL20: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel20_Profile5_RAM);
            break;
        }
        case COLORLEVEL21: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel21_Profile5_RAM);
            break;
        }
        case COLORLEVEL22: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel22_Profile5_RAM);
            break;
        }
        case COLORLEVEL23: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel23_Profile5_RAM);
            break;
        }
        case COLORLEVEL24: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel24_Profile5_RAM);
            break;
        }
        case COLORLEVEL25: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel25_Profile5_RAM);
            break;
        }
        case COLORLEVEL26: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel26_Profile5_RAM);
            break;
        }
        case COLORLEVEL27: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel27_Profile5_RAM);
            break;
        }
        case COLORLEVEL28: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel28_Profile5_RAM);
            break;
        }
        case COLORLEVEL29: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel29_Profile5_RAM);
            break;
        }
        case COLORLEVEL30: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel30_Profile5_RAM);
            break;
        }
        case COLORLEVEL31: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel31_Profile5_RAM);
            break;
        }
        case COLORLEVEL32: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel32_Profile5_RAM);
            break;
        }
        case COLORLEVEL33: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel33_Profile5_RAM);
            break;
        }
        case COLORLEVEL34: 
        {
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile5_EEPROM);
            Serial_CameraSend(Apply_Saturation_satlevel34_Profile5_RAM);
            break;
        }
        default:
        {
            break;
        }   
    }
}

/**
 * @brief Deletes the selection in column 1 for a given row.
 * @details This function takes a row number as input and calls the 
 *  `print_on_screen` function to delete 11 characters from the specified 
 *  row in column 1. The function uses a switch statement to determine 
 *  which row to operate on based on the provided `row_number`.
 * 
 * @param[in] row_number The row number to delete from (1 to 10).
 * @param[out] N/A No output parameters produced.
 * @dependency This function assumes that the addresses for each row 
 *  (PointToC1Line1Address, etc.) are defined and accessible.
 * @risk If `row_number` is outside the range of 1 to 10, no operation 
 *  will occur, and there will be no error indication.
 * @req PS_DELETE_SELECTION_COLUMN1: This function manages the deletion 
 *  of selections in column 1 for specified rows.
 */

void delete_selection_column1(const int32_t row_number)
{
    switch (row_number)
    {
        case 1: 
        {
            print_on_screen(PointToC1Line1Address, Delete11Characters);
            break;
        }
        case 2: 
        {
            print_on_screen(PointToC1Line2Address, Delete11Characters);
            break;
        }
        case 3: 
        {
            print_on_screen(PointToC1Line3Address, Delete11Characters);
            break;
        }
        case 4: 
        {
            print_on_screen(PointToC1Line4Address, Delete11Characters);
            break;
        }
        case 5: 
        {
            print_on_screen(PointToC1Line5Address, Delete11Characters);
            break;
        }
        case 6: 
        {
            print_on_screen(PointToC1Line6Address, Delete11Characters);
            break;
        }
        case 7: 
        {
            print_on_screen(PointToC1Line7Address, Delete11Characters);
            break;
        }
        case 8: 
        {
            print_on_screen(PointToC1Line8Address, Delete11Characters);
            break;
        }
        case 9: 
        {
            print_on_screen(PointToC1Line9Address, Delete11Characters);
            break;
        }
        case 10: 
        {
            print_on_screen(PointToC1Line10Address, Delete11Characters);
            break;
        }
        default: 
        {
            break;
        }
    }
}

/**
 * @brief Deletes the selection in column 2 for a given row.
 * @details This function takes a row number as input and calls the 
 *  `print_on_screen` function to delete 11 characters from the specified 
 *  row in column 2. The function uses a switch statement to determine 
 *  which row to operate on based on the provided `row_number`.
 * 
 * @param[in] row_number The row number to delete from (1 to 10).
 * @param[out] N/A No output parameters produced.
 * @dependency This function assumes that the addresses for each row 
 *  (PointToC2Line1Address, etc.) are defined and accessible.
 * @risk If `row_number` is outside the range of 1 to 10, no operation 
 *  will occur, and there will be no error indication.
 * @req PS_DELETE_SELECTION_COLUMN2: This function manages the deletion 
 *  of selections in column 2 for specified rows.
 */
 
void delete_selection_column2(const int32_t row_number)
{
    switch (row_number)
    {
        case 1: 
        {
            print_on_screen(PointToC2Line1Address, Delete11Characters);
            break;
        }
        case 2: 
        {
            print_on_screen(PointToC2Line2Address, Delete11Characters);
            break;
        }
        case 3: 
        {
            print_on_screen(PointToC2Line3Address, Delete11Characters);
            break;
        }
        case 4: 
        {
            print_on_screen(PointToC2Line4Address, Delete11Characters);
            break;
        }
        case 5: 
        {
            print_on_screen(PointToC2Line5Address, Delete11Characters);
            break;
        }
        case 6: 
        {
            print_on_screen(PointToC2Line6Address, Delete11Characters);
            break;
        }
        case 7: 
        {
            print_on_screen(PointToC2Line7Address, Delete11Characters);
            break;
        }
        case 8: 
        {
            print_on_screen(PointToC2Line8Address, Delete11Characters);
            break;
        }
        case 9: 
        {
            print_on_screen(PointToC2Line9Address, Delete11Characters);
            break;
        }
        case 10: 
        {
            print_on_screen(PointToC2Line10Address, Delete11Characters);
            break;
        }
        default: 
        {
            break;
        }
    }
}

/**
 * @brief Deletes the selection in column 3 for a given row.
 * @details This function takes a row number as input and calls the 
 *  `print_on_screen` function to delete 11 characters from the specified 
 *  row in column 3. The function uses a switch statement to determine 
 *  which row to operate on based on the provided `row_number`.
 * 
 * @param[in] row_number The row number to delete from (1 to 10).
 * @param[out] N/A No output parameters produced.
 * @dependency This function assumes that the addresses for each row 
 *  (PointToC3Line1Address, etc.) are defined and accessible.
 * @risk If `row_number` is outside the range of 1 to 10, no operation 
 *  will occur, and there will be no error indication.
 * @req PS_DELETE_SELECTION_COLUMN3: This function manages the deletion 
 *  of selections in column 3 for specified rows.
 */
 
void delete_selection_column3(const int32_t row_number)
{
    switch (row_number)
    {
        case 1: 
        {
            print_on_screen(PointToC3Line1Address, Delete11Characters);
            break;
        }
        case 2: 
        {
            print_on_screen(PointToC3Line2Address, Delete11Characters);
            break;
        }
        case 3: 
        {
            print_on_screen(PointToC3Line3Address, Delete11Characters);
            break;
        }
        case 4: 
        {
            print_on_screen(PointToC3Line4Address, Delete11Characters);
            break;
        }
        case 5: 
        {
            print_on_screen(PointToC3Line5Address, Delete11Characters);
            break;
        }
        case 6: 
        {
            print_on_screen(PointToC3Line6Address, Delete11Characters);
            break;
        }
        case 7: 
        {
            print_on_screen(PointToC3Line7Address, Delete11Characters);
            break;
        }
        case 8: 
        {
            print_on_screen(PointToC3Line8Address, Delete11Characters);
            break;
        }
        case 9: 
        {
            print_on_screen(PointToC3Line9Address, Delete11Characters);
            break;
        }
        case 10: 
        {
            print_on_screen(PointToC3Line10Address, Delete11Characters);
            break;
        }
        default: 
        {
            break;
        }
    }
}

/**
 * @brief Deletes the selection in column 4 for a given row.
 * @details This function takes a row number as input and calls the 
 *  `print_on_screen` function to delete 11 characters from the specified 
 *  row in column 4. The function uses a switch statement to determine 
 *  which row to operate on based on the provided `row_number`.
 * 
 * @param[in] row_number The row number to delete from (1 to 10).
 * @param[out] N/A No output parameters produced.
 * @dependency This function assumes that the addresses for each row 
 *  (PointToC4Line1Address, etc.) are defined and accessible.
 * @risk If `row_number` is outside the range of 1 to 10, no operation 
 *  will occur, and there will be no error indication.
 * @req PS_DELETE_SELECTION_COLUMN4: This function manages the deletion 
 *  of selections in column 4 for specified rows.
 */
 
void delete_selection_column4(const int32_t row_number)
{
    switch (row_number)
    {
        case 1: 
        {
            print_on_screen(PointToC4Line1Address, Delete11Characters);
            break;
        }
        case 2: 
        {
            print_on_screen(PointToC4Line2Address, Delete11Characters);
            break;
        }
        case 3: 
        {
            print_on_screen(PointToC4Line3Address, Delete11Characters);
            break;
        }
        case 4: 
        {
            print_on_screen(PointToC4Line4Address, Delete11Characters);
            break;
        }
        case 5: 
        {
            print_on_screen(PointToC4Line5Address, Delete11Characters);
            break;
        }
        case 6: 
        {
            print_on_screen(PointToC4Line6Address, Delete11Characters);
            break;
        }
        case 7: 
        {
            print_on_screen(PointToC4Line7Address, Delete11Characters);
            break;
        }
        case 8: 
        {
            print_on_screen(PointToC4Line8Address, Delete11Characters);
            break;
        }
        case 9: 
        {
            print_on_screen(PointToC4Line9Address, Delete11Characters);
            break;
        }
        case 10: 
        {
            print_on_screen(PointToC4Line10Address, Delete11Characters);
            break;
        }
        default: 
        {
            break;
        }
    }
}

/**
 * @brief Deletes the selection in column 5 for a given row.
 * @details This function takes a row number as input and calls the 
 *  `print_on_screen` function to delete 11 characters from the specified 
 *  row in column 5. The function uses a switch statement to determine 
 *  which row to operate on based on the provided `row_number`.
 * 
 * @param[in] row_number The row number to delete from (1 to 10).
 * @param[out] N/A No output parameters produced.
 * @dependency This function assumes that the addresses for each row 
 *  (PointToC5Line1Address, etc.) are defined and accessible.
 * @risk If `row_number` is outside the range of 1 to 10, no operation 
 *  will occur, and there will be no error indication.
 * @req PS_DELETE_SELECTION_COLUMN5: This function manages the deletion 
 *  of selections in column 5 for specified rows.
 */
 
void delete_selection_column5(const int32_t row_number)
{
    switch (row_number)
    {
        case 1: 
        {
            print_on_screen(PointToC5Line1Address, Delete11Characters);
            break;
        }
        case 2: 
        {
            print_on_screen(PointToC5Line2Address, Delete11Characters);
            break;
        }
        case 3: 
        {
            print_on_screen(PointToC5Line3Address, Delete11Characters);
            break;
        }
        case 4: 
        {
            print_on_screen(PointToC5Line4Address, Delete11Characters);
            break;
        }
        case 5: 
        {
            print_on_screen(PointToC5Line5Address, Delete11Characters);
            break;
        }
        case 6: 
        {
            print_on_screen(PointToC5Line6Address, Delete11Characters);
            break;
        }
        case 7: 
        {
            print_on_screen(PointToC5Line7Address, Delete11Characters);
            break;
        }
        case 8: 
        {
            print_on_screen(PointToC5Line8Address, Delete11Characters);
            break;
        }
        case 9: 
        {
            print_on_screen(PointToC5Line9Address, Delete11Characters);
            break;
        }
        case 10: 
        {
            print_on_screen(PointToC5Line10Address, Delete11Characters);
            break;
        }
        default: 
        {
            break;
        }
    }
}
