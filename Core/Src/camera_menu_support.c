/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    camera_menu_support.c
  * @brief   This file provides code to run/navigate/change all possible parameters on the surgical monitor menu 
  *          of 3-chip camera system.
  * Variable Declarations and Initializations:
  *
  * - enum MainMenuStatus menuStat = HOMESCREEN;
  *   Initializes the variable `menuStat` to HOMESCREEN, indicating that 
  *   the main menu is currently displayed on the user interface. This serves 
  *   as the starting point of the application.
  *
  * - enum MenuOptions mainMenuIndex = WHITEBALANCE_OPTION;
  *   Initializes `mainMenuIndex` to WHITEBALANCE_OPTION, indicating that 
  *   the white balance setting is currently selected in the main menu. 
  *   This allows users to directly access white balance adjustments.
  *
  * - enum ENHsubmenuSelection enhmodeIndex = ENHANCE_RED;
  *   Initializes `enhmodeIndex` to ENHANCE_RED, setting the initial enhancement 
  *   mode to emphasize red hues in images. This option can be adjusted later 
  *   by the user.
  *
  * - enum ENHsubmenuOptions enhIndex = ENHANCEMENT_ON_OPERATION;
  *   Initializes `enhIndex` to ENHANCEMENT_ON_OPERATION, indicating that 
  *   the enhancement features are currently enabled. This variable tracks 
  *   whether enhancements are active.
  *
  * - enum WBsubmenuOptions wbIndex = WBINPROCESS;
  *   Initializes `wbIndex` to WBINPROCESS, indicating that a white balance 
  *   adjustment is currently being processed. This state allows the application 
  *   to provide feedback during adjustments.
  *
  * - enum STUsubmenuOptions stuIndex = COLORLEVEL0;
  *   Initializes `stuIndex` to COLORLEVEL0, representing the lowest color level 
  *   setting. This value serves as the starting point for any color adjustments 
  *   the user may make.
  *
  * - enum SHPsubmenuOptions shpIndex = SHARPNESSOFF;
  *   Initializes `shpIndex` to SHARPNESSOFF, indicating that sharpness 
  *   enhancement is currently turned off. This provides a neutral starting 
  *   point for users who want to adjust sharpness later.
  *
  * - enum ZMsubmenuOptions zmIndex = ZOOM_OPTION1;
  *   Initializes `zmIndex` to ZOOM_OPTION1, indicating that the first zoom option 
  *   is currently selected. This sets the default zoom level for the user interface.
  *
  * - enum PROFILEsubmenuOptions profIndex = PROFILE1;
   *   Initializes `profIndex` to PROFILE1, indicating that the first user profile 
  *   is selected by default. This allows for quick access to the associated settings.
  *
  * - enum FACTORYRSTsubmenuOptions factoryrstIndex = NO;
  *   Initializes `factoryrstIndex` to NO, indicating that the user has not 
  *   confirmed a factory reset. This serves as a safeguard, ensuring that a 
  *   reset does not occur without explicit user consent.
  ******************************************************************************
  * @author  UnivLabs/NEERAJ GUPTA
  * 
  * Copyright (c) 2024 UnivLabs Pvt. Ltd.
  * All rights reserved.
  *
  * This software is confidential and proprietary information of UnivLabs Pvt. Ltd.
  * and its suppliers. Use, disclosure, or reproduction is prohibited without
  * the prior express written permission of UnivLabs Pvt. Ltd.
  *
  ******************************************************************************
  */
/* USER CODE END Header */


#include "stm32f4xx_ll_utils.h"
#include "camera_menu_support.h"
#include "display_tft_support.h"
#include "print_on_screen_support.h"

PROFILEsubmenuOptions profile_index = PROFILE1;
MainMenuStatus  menu_state          = HOMESCREEN;
ENHsubmenuSelection enhmode_index   = ENHANCE_RED;
WBsubmenuOptions wb_index           = WBINPROCESS;
STUsubmenuOptions stu_index         = COLORLEVEL1;
SHPsubmenuOptions shp_index         = SHARPNESSOFF;
ZMsubmenuOptions zoom_index         = ZOOM_OPTION1;
MenuOptions main_menu_index         = WHITEBALANCE_OPTION;
ENHsubmenuOptions enh_index         = ENHANCEMENT_ON_OPERATION;
FACTORYRSTsubmenuOptions  factory_rst_index = NO; 

static const int32_t del_sel_val_2  = 2;
static const int32_t del_sel_val_3  = 3;
static const int32_t del_sel_val_4  = 4;
static const int32_t del_sel_val_5  = 5;
static const int32_t del_sel_val_6  = 6;
static const int32_t del_sel_val_7  = 7;
static const int32_t del_sel_val_10 = 10;

static const uint8_t draw_round_rect_val_1 = 1U;
static const uint8_t draw_round_rect_val_2 = 2U;
static const uint8_t draw_round_rect_val_3 = 3U;

static const uint32_t delay_ms_val_200 = 200U;

static const uint8_t led_intensity_val_zero = 0U;
static const uint8_t led_intensity_val_five = 5U;
static const uint8_t led_intensity_val_hundred = 100U;

 /**
 * @brief Handles user input for various camera settings based on the current menu selection.
 * @details This function is called by `check_SelectionStatus` and the `main` function to determine 
 * the appropriate actions based on the value of `mainMenuIndex`. It utilizes a switch statement to 
 * execute specific functions depending on the selected menu option. Each case corresponds to a 
 * different camera setting or operation:
 * - `PROFILE_OPTION`: Invokes `Ask_profStat`, `Ask_stuStat`, `Ask_shpStat`, and `Ask_enhStat` 
 *   to query the user for profile, studio, sharpness, and enhancement statuses respectively.
 * - `WHITEBALANCE_OPTION`: Calls `Ask_wbStat` to retrieve white balance settings.
 * - `SHARPNESS_OPTION`: Triggers `Ask_shpStat` to get sharpness settings.
 * - `ENHANCEMENT_OPTION`: Executes `Ask_enhModeStat` to inquire about enhancement modes.
 * - `ENHANCEMENT_SELECTION`: Calls `Ask_enhStat` for specific enhancement settings.
 * - `ZOOM_OPTION`: Invokes `Ask_zmStat` to get zoom status.
 * - `SATURATION_OPTION`: Calls `Ask_stuStat` to retrieve saturation settings.
 * - The cases for `GAIN_OPTION`, `GAINICG_OPTION`, `LS_BRIGHTNESS_OPTION`, `PROFILE_SELECTION`, 
 *   `WBCONFIRM_OPTION`, and `WBCANCEL_OPTION` are included but currently have no implemented actions.
 * 
 * After processing the relevant case, the function introduces a delay of 200 milliseconds 
 * using `LL_mDelay(200)` to prevent rapid re-triggering of input actions.
 * 
 * @dependency This function relies on various helper functions to perform specific operations 
 * depending on the selected menu option. Ensure that all called functions are properly 
 * implemented and tested to maintain functionality.
 * @req ASK_SPC_SW: This function provide the c code to ask the level of various current parameters depending upon selection of 'main_menu_index' as switch case.
 * 
 */
 
void ask_specific_process(void)
{
    switch (main_menu_index)
    {
        case PROFILE_OPTION:
        {
            ask_profile_status();
            ask_saturation_status();
            ask_shp_status();
            ask_enhancement_status();
            break;
        }

        case WHITEBALANCE_OPTION:
        {
            ask_white_balance_status();
            break;
        }

        case SHARPNESS_OPTION:
        {
            ask_shp_status();
            break;
        }

        case ENHANCEMENT_OPTION:
        {
            ask_enhancement_mode_status();
            break;
        }

        case ENHANCEMENT_SELECTION:
        {
            ask_enhancement_status();
            break;
        }

        case ZOOM_OPTION:
        {
            ask_zoom_status();
            break;
        }

        case SATURATION_OPTION:
        {
            ask_saturation_status();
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
            break;
        }

        case PROFILE_SELECTION:
        {
            break;
        }

        case WBCONFIRM_OPTION:
        {
            break;
        }

        case WBCANCEL_OPTION:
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
 * @brief Manages the navigation and actions for the user interface based on the current menu state.
 * @details This function is invoked by the `Left_ButtonSortPressFunctionality` to handle user
 * interactions when the left button is pressed. It determines the appropriate actions to take
 * based on the current `menuStat` and `mainMenuIndex`. The function uses a series of nested switch
 * statements to manage different menu states and their corresponding options.
 *
 * The main cases handled include:
 * - `HOMESCREEN`: No action is taken as it represents the default state.
 * - `IN_MAINMENU`: Depending on the `mainMenuIndex`, transitions to various submenus such as:
 *   - `PROFILE_OPTION`: Switches to the `SUBMENU_PROFILE` and sets `mainMenuIndex` to `PROFILE_SELECTION`.
 *   - `WHITEBALANCE_OPTION`: Transitions to `SUBMENU_WB` and sets `mainMenuIndex` to `WBCONFIRM_OPTION`.
 *   - `SHARPNESS_OPTION`: Moves to `SUBMENU_SHARPNESS` and sets the `mainMenuIndex` to `SHARPNESS_LEVEL`.
 *   - `ENHANCEMENT_OPTION`: Moves to `SUBMENU_ENHANCEMENT_MODE` and sets the `mainMenuIndex` to `ENHANCEMENT_SELECTION`.
 *   - `ZOOM_OPTION`: Moves to `SUBMENU_ZOOM` and sets the `mainMenuIndex` to `ZOOM_LEVEL`.
 *   - `SATURATION_OPTION`: Moves to `SUBMENU_SATURATION` and sets the `mainMenuIndex` to `SATURATION_LEVEL`. 
 *   - `GAIN_OPTION`: Moves to `SUBMENU_GAIN` and sets the `mainMenuIndex` to `GAIN_LEVEL`. 
 *   - `GAINICG_OPTION`: Moves to `SUBMENU_GAINICG` and sets the `mainMenuIndex` to `GAINICG_LEVEL`. 
 *
 *   - `SUBMENU_PROFILE`: Processes options related to profiles. For example, if `mainMenuIndex` is
 *   `PROFILE_SELECTION`, it deletes the current screen, calls `perform_profileStatus()`, and
 *   returns to the homescreen.
 *
 * - `SUBMENU_WB`: Handles white balance confirmation and cancellation, executing the relevant
 *   operations based on the selected index.
 *
 * - `SUBMENU_SHARPNESS`, `SUBMENU_ENHANCEMENT_MODE`, `SUBMENU_SATURATION`, `SUBMENU_ZOOM`,
 *   `SUBMENU_GAIN`, and `SUBMENU_GAINICG`: Each submenu follows a similar pattern where actions
 *   are performed based on the current index, including function calls to adjust settings and
 *   transitioning back to the homescreen.
 *
 * - `SUBMENU_LS_BRIGHTNESS`: Directly calls `decrease_LSbrightness()` to adjust brightness levels.
 * 
 * After processing the current menu selection, the function invokes `scroll_throughMenu()` to
 * update the user interface and provide visual feedback.
 *
 * @dependency This function relies on several other helper functions such as `DeleteScreen()`,
 * `perform_profileStatus()`, `perform_WhiteBalance()`, and others to execute the intended actions.
 * Ensure that these functions are properly implemented and tested to guarantee correct behaviour.
 * @req CAM_SLT_SW: This function provides the c code to select the parameter on camera menu & moves '>>' to right. 
 **/

void check_selection_status(void)
{
    switch (menu_state)
    {
        case HOMESCREEN:
        {
            break;
        }

        case IN_MAINMENU:
        {
            ask_specific_process();
            sc_in_mainmenu_css();
            break;
        }

        case SUBMENU_PROFILE:
        {
            scs_profile_css();
            break;
        }

        case SUBMENU_WB:
        {
            scs_wb_css();
            break;
        }

        case SUBMENU_SHARPNESS:
        {
            scs_sharpness_css();
            break;
        }

        case SUBMENU_ENHANCEMENT_MODE:
        {
            scs_enhancement_mode_css();
            break;
        }

        case SUBMENU_ENHANCEMENT_SWITCH:
        {
            scs_enhancement_switch_css();
            break;
        }

        case SUBMENU_SATURATION:
        {
            scs_saturation_css();
            break;
        }

        case SUBMENU_ZOOM:
        {
            scs_zoom_css();
            break;
        }

        case SUBMENU_GAIN:
        {
            scs_gain_css();
            break;
        }

        case SUBMENU_GAINICG:
        {
            scs_gain_icg_css();
            break;
        }

        case SUBMENU_LS_BRIGHTNESS:
        {
         //   decrease_ls_brightness();
            break;
        }

        case SUBMENU_CHIPMODE:
        {
            break;
        }

        default:
        {
            break;
        }
    }
    scroll_through_menu();
    return;
}

/**
 * @brief Manages the home menu status transitions and updates the display.
 * @details This function handles the different states of the home menu (`menuStat`) and updates the display and menu index based on the current state. 
 * It uses a switch-case structure to manage transitions between various states such as `HOMESCREEN`, `IN_MAINMENU`, and several submenus (`SUBMENU_PROFILE`, `SUBMENU_WB`, etc.).
 * 
 * - **HOMESCREEN**: Displays the main menu and sets up the auto-balance display. Draws a rounded rectangle on the screen and changes the menu status to `IN_MAINMENU`.
 * - **IN_MAINMENU**: Resets the menu status back to `HOMESCREEN` and sets the main menu index to the `WHITEBALANCE_OPTION`.
 * - **SUBMENU_PROFILE**: Switches back to the main menu state, updates the main menu index to `PROFILE_OPTION`, and removes the selection visuals on the display.
 * - **SUBMENU_WB**: Switches back to the main menu state, sets the main menu index to `WHITEBALANCE_OPTION`, and removes specific selection visuals from the display.
 * - **SUBMENU_SHARPNESS**: Changes the state to `IN_MAINMENU`, updates the index to `SHARPNESS_OPTION`, and clears selection highlights from the screen.
 * - **SUBMENU_ENHANCEMENT_MODE**: Returns to the main menu, updates the index to `ENHANCEMENT_OPTION`, and removes multiple selection visuals.
 * - **SUBMENU_ENHANCEMENT_SWITCH**: Switches to `SUBMENU_ENHANCEMENT_MODE`, sets the main menu index to `ENHANCEMENT_SELECTION`, and clears selection elements.
 * - **SUBMENU_ZOOM**: Transitions to `IN_MAINMENU`, sets the main menu index to `ZOOM_OPTION`, and deletes the selection visuals.
 * - **SUBMENU_SATURATION**: Changes state to `IN_MAINMENU`, updates the index to `SATURATION_OPTION`, and clears various selection items.
 * - **SUBMENU_LS_BRIGHTNESS**: Switches back to the main menu, sets the menu index to `LS_BRIGHTNESS_OPTION`, and removes selection visuals.
 * - **SUBMENU_GAIN**, **SUBMENU_GAINICG**, and **SUBMENU_CHIPMODE**: No actions are performed for these cases.
 * 
 * At the end of the function, it calls `Ask_specificProcess()` and `scroll_throughMenu()` to potentially trigger additional processes or menu scrolling.
 * 
 * @dependency Relies on functions like `show_MainMenu()`, `WriteAutoBalance_TFT()`, `DrawRoundRectangle_TFT()`, and `DeleteSelection()` to update the display.
 * @req CAM_MENU_SW: This function provides c code to print menu on surgical monitor.
 */
void check_home_menu_status(void)
{
    switch (menu_state)
    {
        case HOMESCREEN:
        {
            show_main_menu();
            write_auto_balance_tft();
            draw_round_rectangle_tft(draw_round_rect_val_1);
            menu_state = IN_MAINMENU;
            break;
        }

        case IN_MAINMENU:
        {
            menu_state = HOMESCREEN;
            main_menu_index = WHITEBALANCE_OPTION;
            break;
        }

        case SUBMENU_PROFILE:
        {
            main_menu_index = PROFILE_OPTION;
            menu_state = IN_MAINMENU;
            delete_selection(del_sel_val_4, del_sel_val_3);
            delete_selection(del_sel_val_4, del_sel_val_2);
            break;
        }

        case SUBMENU_WB:
        {
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = IN_MAINMENU;
            delete_selection(del_sel_val_2, del_sel_val_3);
            delete_selection(del_sel_val_2, del_sel_val_2);
            break;
        }

        case SUBMENU_SHARPNESS:
        {
            main_menu_index = SHARPNESS_OPTION;
            menu_state = IN_MAINMENU;
            delete_selection(del_sel_val_3, del_sel_val_3);
            delete_selection(del_sel_val_3, del_sel_val_2);
            break;
        }

        case SUBMENU_ENHANCEMENT_MODE:
        {
            main_menu_index = ENHANCEMENT_OPTION;
            menu_state = IN_MAINMENU;
            delete_selection(del_sel_val_5, del_sel_val_4);
            delete_selection(del_sel_val_5, del_sel_val_3);
            delete_selection(del_sel_val_5, del_sel_val_2);
            break;
        }

        case SUBMENU_ENHANCEMENT_SWITCH:
        {
            main_menu_index = ENHANCEMENT_SELECTION;
            menu_state = SUBMENU_ENHANCEMENT_MODE;
            delete_selection(del_sel_val_5, del_sel_val_4);
            delete_selection(del_sel_val_5, del_sel_val_3);
            delete_selection(del_sel_val_5, del_sel_val_2);
            break;
        }

        case SUBMENU_ZOOM:
        {
            main_menu_index = ZOOM_OPTION;
            menu_state = IN_MAINMENU;
            delete_selection(del_sel_val_6, del_sel_val_3);
            delete_selection(del_sel_val_6, del_sel_val_2);
            break;
        }

        case SUBMENU_SATURATION:
        {
            main_menu_index = SATURATION_OPTION;
            menu_state = IN_MAINMENU;
            delete_selection(del_sel_val_7, del_sel_val_4);
            delete_selection(del_sel_val_7, del_sel_val_3);
            delete_selection(del_sel_val_7, del_sel_val_2);
            break;
        }

        case SUBMENU_GAIN:
        {
            break;
        }

        case SUBMENU_GAINICG:
        {
            break;
        }

        case SUBMENU_LS_BRIGHTNESS:
        {
            main_menu_index = LS_BRIGHTNESS_OPTION;
            menu_state = IN_MAINMENU;
            delete_selection(del_sel_val_10, del_sel_val_3);
            delete_selection(del_sel_val_10, del_sel_val_2);
            break;
        }

        case SUBMENU_CHIPMODE:
        {
            break;
        }

        default:
        {
            break;
        }
    }

    ask_specific_process();
    scroll_through_menu();
    return;
}


/**
 * @brief Applies the selected camera menu setting to the TFT display.
 * @details This function updates the TFT display based on the currently selected camera menu option (`mainMenuIndex`). 
 * It checks the selected option, applies the appropriate settings to the TFT screen, and updates the display state (`tftStat`). 
 * The function handles several options, including white balance, sharpness, profile, enhancement, zoom, and saturation, 
 * and calls corresponding functions to write the settings to the TFT and draw relevant visuals (e.g., rounded rectangles).
 * 
 * - **WHITEBALANCE_OPTION**: Updates the TFT with auto-balance settings 
 *   using `WriteAutoBalance_TFT()` and draws a rounded rectangle on the 
 *   screen with `DrawRoundRectangle_TFT(1)`.
 * - **SHARPNESS_OPTION**: Writes the sharpness level to the TFT using 
 *   `WriteSharpness_TFT()` and `WriteSharpnessLevelOnTFT()`. Updates the 
 *   display state to `TFT_SUBMENU_SHARPNESS` and draws a rounded rectangle 
 *   with `DrawRoundRectangle_TFT(3)`.
 * - **PROFILE_OPTION**: Displays various profile-related settings on the 
 *   TFT, including saturation level (`WriteSaturationLevel_TFT()`), 
 *   surgical mode (`WriteSurgicalMode_TFT()`), and profile string 
 *   (`WriteProfileStringonTFT()`). The state is set to `TFT_SUBMENU_PROFILE`, 
 *   and a rounded rectangle is drawn with `DrawRoundRectangle_TFT(1)`.
 * - **ENHANCEMENT_OPTION**: Applies enhancement settings to the TFT using 
 *   `WriteEnhancement_TFT()` and displays the enhancement mode with 
 *   `WriteENHModeOnTFT()`. The display state is updated to 
 *   `TFT_SUBMENU_ENHANCEMENT`, and a rounded rectangle is drawn using 
 *   `DrawRoundRectangle_TFT(2)`.
 * - **ZOOM_OPTION**: Writes the zoom settings to the TFT using 
 *   `WriteZoom_TFT()` and displays the zoom status with 
 *   `DrawZoomStatus_TFT()`. The display state is set to `TFT_SUBMENU_ZOOM`, 
 *   and a rounded rectangle is drawn with `DrawRoundRectangle_TFT(3)`.
 * - **SATURATION_OPTION**: Updates the saturation level on the TFT with 
 *   `WriteSaturationLevel_TFT()` and draws the saturation status with 
 *   `DrawSaturationStatus_TFT()`. The display state is updated to 
 *   `TFT_SUBMENU_SATURATION`, and a rounded rectangle is drawn using 
 *   `DrawRoundRectangle_TFT(2)`.
 * 
 * The function checks each possible menu index and ensures that the corresponding settings are applied to the TFT screen, visually updating the user interface.
 * 
 * @dependency Depends on various functions such as `WriteAutoBalance_TFT()`, `WriteSharpness_TFT()`, `WriteProfileStringonTFT()`, `DrawRoundRectangle_TFT()`, and others for updating the display based on the selected option.
 * @req UI_MENUSTNGS_DSPLY_SW: HMI Software reflect the changes in settings in camera menu to Digital Display monitor immediately using camera CCU.
 *      UI_NAV_MIRR_DSPLY_SW:  HMI software shall mirror the navigation done on Digital Display Monitor on CCU LCD display.
 *      UI_CONFISETTINGS_RTNTN_SW:the HMI software shall retain the last setting changed via Digital Display Monitor on CCU LCD display.
 */
static inline void apply_setting_on_tft_from_camera_menu(void)
{
    switch (main_menu_index)
    {
        case WHITEBALANCE_OPTION:
        {
            write_auto_balance_tft();
            draw_round_rectangle_tft(draw_round_rect_val_1);
            break;
        }

        case SHARPNESS_OPTION:
        {
            write_sharpness_tft();
            write_sharpness_level_on_tft();
            tft_state = TFT_SUBMENU_SHARPNESS;
            draw_round_rectangle_tft(draw_round_rect_val_3);
            break;
        }

        case PROFILE_OPTION:
        {
            write_saturation_level_tft();
            draw_saturation_status_tft();
            write_surgical_mode_tft();
            write_profile_string_on_tft();
            tft_state = TFT_SUBMENU_PROFILE;
            draw_round_rectangle_tft(draw_round_rect_val_1);
            break;
        }

        case ENHANCEMENT_OPTION:
        {
            write_enhancement_tft();
            write_enhmode_on_tft();
            tft_state = TFT_SUBMENU_ENHANCEMENT;
            draw_round_rectangle_tft(draw_round_rect_val_2);
            break;
        }

        case ZOOM_OPTION:
        {
            write_zoom_tft();
            draw_zoom_status_tft();
            tft_state = TFT_SUBMENU_ZOOM;
            draw_round_rectangle_tft(draw_round_rect_val_3);
            break;
        }

        case SATURATION_OPTION:
        {
            write_saturation_level_tft();
            draw_saturation_status_tft();
            tft_state = TFT_SUBMENU_SATURATION;
            draw_round_rectangle_tft(draw_round_rect_val_2);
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
 * @brief Checks and updates the navigation status for a downward arrow button press.
 * @details This function is invoked when the downward navigation arrow is 
 * pressed. It assesses the current state of the menu system and updates 
 * the relevant indices and settings based on the menu status. The behavior 
 * varies depending on which menu or submenu is active, allowing the user 
 * to navigate through options in a structured manner. For each case, it 
 * either increments or decrements the relevant index and performs necessary 
 * updates, such as adjusting sharpness, profiles, or brightness levels. 
 * Additionally, it handles updating the display on the TFT screen based 
 * on the current menu context.
 * 
 * - **HOMESCREEN**: No action is taken; the function simply returns.
 * - **IN_MAINMENU**: The `mainMenuIndex` is incremented until it reaches a saturation option, at which point it wraps back to the white balance option.
 * - **SUBMENU_WB**: Decreases `mainMenuIndex` if above the confirm option; otherwise, it resets to the cancel option.
 * - **SUBMENU_SHARPNESS**: Decreases `shpIndex` and performs sharpness level actions. If in the sharpness submenu, it updates the TFT display.
 * - **SUBMENU_PROFILE**: Decreases `profIndex`, executes profile status updates, and refreshes the TFT display if applicable.
 * - **SUBMENU_ENHANCEMENT_MODE**: Decreases `enhmodeIndex` and updates the display if in the enhancement submenu.
 * - **SUBMENU_ENHANCEMENT_SWITCH**: Adjusts both `mainMenuIndex` and `enhIndex` to navigate between enhancement states.
 * - **SUBMENU_SATURATION**: Decreases `stuIndex`, performs saturation level updates, and refreshes the display if in the saturation submenu.
 * - **SUBMENU_ZOOM**: Decreases `zmIndex`, updates the zoom level, and refreshes the display if in the zoom submenu.
 * - **SUBMENU_GAIN** and **SUBMENU_GAINICG**: No actions are defined.
 * - **SUBMENU_LS_BRIGHTNESS**: Decreases the `led_intensity` by 5, ensuring it does not go below zero, then updates the brightness level and TFT display.
 * - **SUBMENU_CHIPMODE**: No actions are defined.
 * 
 * After processing the menu logic, it invokes `scroll_throughMenu()` to potentially handle scrolling actions and applies the settings on the TFT display via `apply_setting_on_TFT_from_camera_menu()`.
 * 
 * @dependency Relies on global variables such as `menuStat`, `mainMenuIndex`, `shpIndex`, `profIndex`, `enhmodeIndex`, `stuIndex`, `zmIndex`, `led_intensity`, and `tftStat` to determine and manage the navigation state.
 * @req CAM_DOWN_SW: This function provides the c code to decrease the parameter on camera menu && moves '>>' arrow downwards.
 **/
 
 
void check_navigation_status_arrow_down(void)
{
    switch (menu_state)
    {
        case HOMESCREEN:
        {
            break;
        }
        case IN_MAINMENU:
        {
            sc_in_mainmenu_cnsad();
            break;
        }
        case SUBMENU_WB:
        {
            switch (main_menu_index)
            {
                case WBCONFIRM_OPTION:
                {
                    main_menu_index = WBCANCEL_OPTION;
                    break;
                }
                case WBCANCEL_OPTION:
                {
                    main_menu_index = WBCONFIRM_OPTION;
                    break;
                }
                default:
                {
                    main_menu_index = WBCONFIRM_OPTION;
                    break;
                }
            }
            break;
        }
        case SUBMENU_SHARPNESS:
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            scs_sharpness_cnsad();
            perform_sharpness_level();
            if (tft_state == TFT_SUBMENU_SHARPNESS)
            {
                write_sharpness_level_on_tft();
            }

            break;
        }
        case SUBMENU_PROFILE:
        {
            scs_profile_cnasd();
            perform_profile_status();

            if (tft_state == TFT_SUBMENU_PROFILE)
            {
                write_profile_string_on_tft();
            }

            break;
        }
        case SUBMENU_ENHANCEMENT_MODE:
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
            if (tft_state == TFT_SUBMENU_ENHANCEMENT)
            {
                write_enhmode_on_tft();                
            }

            break;
        }
        case SUBMENU_ENHANCEMENT_SWITCH:
        {
            scs_enhancement_switch_cnasd();
            break;
        }
        case SUBMENU_SATURATION:
        {
            scs_saturation_cnsad();
            perform_saturation_level();

            if (tft_state == TFT_SUBMENU_SATURATION)
            {
                draw_saturation_status_tft();
            }

            break;
        }
        case SUBMENU_ZOOM:
        {
            scs_zoom_cnasd();
            perform_zoom_level();

            if (tft_state == TFT_SUBMENU_ZOOM)
            {
                draw_zoom_status_tft();
            }

            break;
        }
        case SUBMENU_GAIN:
        {
            break;
        }
        case SUBMENU_GAINICG:
        {
            break;
        }
        case SUBMENU_LS_BRIGHTNESS:
        {
            if (led_intensity > led_intensity_val_zero)
            {
                if (led_intensity >= led_intensity_val_five)
                {
                    led_intensity -= led_intensity_val_five;
                }
                else
                {
                    led_intensity = led_intensity_val_zero;
                }
            }
            
            decrease_ls_brightness();
            draw_ls_brightness_tft();
            break;
        }
        case SUBMENU_CHIPMODE:
        {
            break;
        }
        default:
        {
            break;
        }
    }
    scroll_through_menu();
    apply_setting_on_tft_from_camera_menu();
    return;
}


/**
 * @brief Checks and updates the navigation status for an upward arrow button press.
 * @details This function is invoked when the upward navigation arrow is 
 * pressed. It evaluates the current state of the menu system and adjusts 
 * the relevant indices and settings based on the menu status. The behavior 
 * varies according to the active menu or submenu, allowing users to 
 * navigate through options effectively. For each case, it either increments 
 * or decrements the relevant index and performs necessary updates, 
 * including adjustments to sharpness, profiles, or brightness levels. 
 * The function also handles updating the display on the TFT screen based 
 * on the current context.
 *
 * - **HOMESCREEN**: No action is taken; the function simply returns.
 * - **IN_MAINMENU**: Decreases `mainMenuIndex` if above the white balance option; otherwise, it wraps around to the saturation option.
 * - **SUBMENU_PROFILE**: Increases `profIndex` until it reaches 5, then wraps back to the first profile option. The profile status is updated, and the TFT display is refreshed if in the profile submenu.
 * - **SUBMENU_WB**: Increments `mainMenuIndex` if below the cancel option; otherwise, it resets to the confirm option.
 * - **SUBMENU_SHARPNESS**: Increases `shpIndex` until it reaches the sharpest level, then wraps to the off state. The sharpness level is updated, and if in the sharpness submenu, the TFT display is refreshed.
 * - **SUBMENU_ENHANCEMENT_MODE**: Increases `enhmodeIndex` until it reaches the red-yellow enhancement, then wraps to the red enhancement. The display is updated if in the enhancement submenu.
 * - **SUBMENU_ENHANCEMENT_SWITCH**: Increments both `mainMenuIndex` and `enhIndex`, wrapping to their respective limits when necessary.
 * - **SUBMENU_SATURATION**: Increases `stuIndex` until it reaches the maximum color level, then wraps to the first color level. The saturation level is updated, and the display is refreshed if in the saturation submenu.
 * - **SUBMENU_ZOOM**: Increases `zmIndex` until it reaches the maximum zoom option, then wraps to the first option. The zoom level is updated, and the display is refreshed if in the zoom submenu.
 * - **SUBMENU_GAIN** and **SUBMENU_GAINICG**: No actions are defined.
 * - **SUBMENU_LS_BRIGHTNESS**: Increases `led_intensity` by 5, capping it at 100. The brightness is updated, and the TFT display is refreshed.
 * - **SUBMENU_CHIPMODE**: No actions are defined.
 *
 * After processing the menu logic, it invokes `scroll_throughMenu()` to manage any scrolling actions and applies the settings on the TFT display through `apply_setting_on_TFT_from_camera_menu()`.
 *
 * @dependency Relies on global variables such as `menuStat`, `mainMenuIndex`, `shpIndex`, `profIndex`, `enhmodeIndex`, `stuIndex`, `zmIndex`, `led_intensity`, and `tftStat` to determine and manage the navigation state.
 * @req CAM_UP_SW: This function provides the c code to increase the parameter on camera menu && moves '>>' arrow upwards.
 **/
 
void check_navigation_status_arrow_up(void)
{
    switch (menu_state)
    {
        case HOMESCREEN:
        {
            break;
        }
        case IN_MAINMENU:
        {
            sc_in_mainmenu_cnsau();
            break;
        }
        case SUBMENU_WB:
        {
            switch (main_menu_index)
            {
                case WBCANCEL_OPTION: 
                {
                    main_menu_index = WBCONFIRM_OPTION;
                    break;
                }
                case WBCONFIRM_OPTION: 
                {
                    main_menu_index = WBCANCEL_OPTION;
                    break;
                }
                default: 
                {
                    main_menu_index = WBCONFIRM_OPTION;
                    break;
                }
            }
            break;
        }
        case SUBMENU_SHARPNESS:
        {
            /* LDRA_EXCLUDE 151 D
             <justification start>
             MISRA 151 D violation DD data flow anomaly found is justified here as this essential for applying sharpness command.
             <justification end>
             Author: Neeraj Gupta
             Reviewer: Gurpreet kohli
            */
            scs_sharpness_cnsau();
            perform_sharpness_level();
            if (tft_state == TFT_SUBMENU_SHARPNESS)
            {
                write_sharpness_level_on_tft();
            }
            break;
        }
        case SUBMENU_PROFILE:
        {
            scs_profile_cnsau();
            perform_profile_status();
            if (tft_state == TFT_SUBMENU_PROFILE)
            {
                write_profile_string_on_tft();
            }
            break;
        }
        case SUBMENU_ENHANCEMENT_MODE:
        {
            scs_enhancement_mode_cnsau();
            if (tft_state == TFT_SUBMENU_ENHANCEMENT)
            {
                write_enhmode_on_tft();
            }
            break;
        }
        case SUBMENU_ENHANCEMENT_SWITCH:
        {
            scs_enhancement_switch_cnsau();
            break;
        }
        case SUBMENU_SATURATION:
        {
            scs_saturation_cnsau();
            perform_saturation_level();

            if (tft_state == TFT_SUBMENU_SATURATION)
            {
                draw_saturation_status_tft();
            }
            break;
        }
        case SUBMENU_ZOOM:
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
                    zoom_index = ZOOM_OPTION1;
                    break;
                }
            }
            perform_zoom_level();
            if (tft_state == TFT_SUBMENU_ZOOM)
            {
                draw_zoom_status_tft();
            }
            break;
        }
        case SUBMENU_GAIN:
        {
            break;
        }
        case SUBMENU_GAINICG:
        {
            break;
        }
        case SUBMENU_LS_BRIGHTNESS:
        {
            if (led_intensity < led_intensity_val_hundred)
            {
                led_intensity += led_intensity_val_five;
            }
            else
            {
                led_intensity = led_intensity_val_hundred;
            }

            increase_ls_brightness();
            draw_ls_brightness_tft();
            break;
        }
        case SUBMENU_CHIPMODE:
        {
            break;
        }
        default:
        {
            break;
        }
    }
    scroll_through_menu();
    apply_setting_on_tft_from_camera_menu();
    return;
}

/**
 * @brief Handles the main menu navigation for a camera settings interface.
 * @details This function is invoked when a specific option in the main menu is selected.
 * It utilizes a switch-case statement to determine the current selected menu option (indicated by 
 * `main_menu_index`) and updates the `menu_state` and `main_menu_index` accordingly. Each case 
 * corresponds to a different option in the main menu, allowing the user to navigate to the appropriate 
 * submenu or make selections. The transitions set the `menu_state` to the relevant submenu and define 
 * the next `main_menu_index` for further navigation.
 *
 * The specific cases are as follows:
 * - **PROFILE_OPTION**: Transitions to the profile submenu, setting the `menu_state` to 
 *   `SUBMENU_PROFILE` and prepares to select a profile with `main_menu_index` set to 
 *   `PROFILE_SELECTION`.
 * - **WHITEBALANCE_OPTION**: Moves to the white balance submenu, updating `menu_state` to 
 *   `SUBMENU_WB` and changing `main_menu_index` to `WBCONFIRM_OPTION`.
 * - **SHARPNESS_OPTION**: Navigates to the sharpness submenu, setting `menu_state` to 
 *   `SUBMENU_SHARPNESS` and the `main_menu_index` to `SHARPNESS_LEVEL`.
 * - **ENHANCEMENT_OPTION**: Directs to the enhancement mode submenu, with `menu_state` set to 
 *   `SUBMENU_ENHANCEMENT_MODE` and `main_menu_index` to `ENHANCEMENT_SELECTION`.
 * - **ZOOM_OPTION**: Enters the zoom submenu, updating `menu_state` to `SUBMENU_ZOOM` and 
 *   `main_menu_index` to `ZOOM_LEVEL`.
 * - **SATURATION_OPTION**: Switches to the saturation submenu, with `menu_state` as 
 *   `SUBMENU_SATURATION` and `main_menu_index` set to `SATURATION_LEVEL`.
 * - **GAIN_OPTION**: Transitions to the gain submenu, setting `menu_state` to 
 *   `SUBMENU_GAIN` and `main_menu_index` to `GAIN_LEVEL`.
 * - **GAINICG_OPTION**: Moves to the gain ICG submenu, updating `menu_state` to 
 *   `SUBMENU_GAINICG` and `main_menu_index` to `GAINICG_LEVEL`.
 * - **LS_BRIGHTNESS_OPTION**: Navigates to the low-speed brightness submenu, with 
 *   `menu_state` as `SUBMENU_LS_BRIGHTNESS` and `main_menu_index` to 
 *   `LS_BRIGHTNESS_LEVEL`.
 * - **PROFILE_SELECTION**, **WBCONFIRM_OPTION**, and **WBCANCEL_OPTION**: These options do not 
 *   change any state, allowing for confirmation or cancellation actions without submenu transitions.
 * - **default**: Catches any unhandled cases, performing no actions and effectively acting as a 
 *   safeguard.
 *
 * This function allows for structured navigation through a menu system, enhancing user interaction 
 * with the camera settings. It ensures that appropriate states are set for each option, facilitating 
 * a logical flow between menus and submenus.
 *
 * @dependency Relies on global variables such as `menu_state` and `main_menu_index` to determine 
 * the current navigation status. The function operates under the assumption that the constants 
 * representing each menu option (e.g., `PROFILE_OPTION`, `WHITEBALANCE_OPTION`) are defined 
 * elsewhere in the code.
 * @req CAM_MAIN_MENU: This function is part of the camera's main menu navigation system and enables 
 * users to access different settings effectively.
 */


void sc_in_mainmenu_css(void)
{
    switch (main_menu_index)
    {
        case PROFILE_OPTION:
        {
            menu_state = SUBMENU_PROFILE;
            main_menu_index = PROFILE_SELECTION;
            break;
        }

        case WHITEBALANCE_OPTION:
        {
            menu_state = SUBMENU_WB;
            main_menu_index = WBCONFIRM_OPTION;
            break;
        }

        case SHARPNESS_OPTION:
        {
            menu_state = SUBMENU_SHARPNESS;
            main_menu_index = SHARPNESS_LEVEL;
            break;
        }

        case ENHANCEMENT_OPTION:
        {
            menu_state = SUBMENU_ENHANCEMENT_MODE;
            main_menu_index = ENHANCEMENT_SELECTION;
            break;
        }

        case ZOOM_OPTION:
        {
            menu_state = SUBMENU_ZOOM;
            main_menu_index = ZOOM_LEVEL;
            break;
        }

        case SATURATION_OPTION:
        {
            menu_state = SUBMENU_SATURATION;
            main_menu_index = SATURATION_LEVEL;
            break;
        }

        case GAIN_OPTION:
        {
            menu_state = SUBMENU_GAIN;
            main_menu_index = GAIN_LEVEL;
            break;
        }

        case GAINICG_OPTION:
        {
            menu_state = SUBMENU_GAINICG;
            main_menu_index = GAINICG_LEVEL;
            break;
        }

        case LS_BRIGHTNESS_OPTION:
        {
            menu_state = SUBMENU_LS_BRIGHTNESS;
            main_menu_index = LS_BRIGHTNESS_LEVEL;
            break;
        }

        case PROFILE_SELECTION:
        {
            break;
        }

        case WBCONFIRM_OPTION:
        {
            break;
        }

        case WBCANCEL_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }   
}

/**
 * @brief Manages the enhancement mode toggling within the camera settings interface.
 * @details This function is triggered when the enhancement option is selected from the main menu. 
 * It uses a switch-case structure to determine the current state of the enhancement feature (controlled 
 * by `main_menu_index`) and executes the appropriate actions based on the selected option. 
 * Each case either activates or deactivates the enhancement mode, updates the user interface, and 
 * transitions the menu state.
 *
 * The specific cases handled are:
 * - **ENHANCEMENT_ON**: 
 *   - Calls `delete_screen()` to clear the current display.
 *   - Sets `enh_index` to `ENHANCEMENT_ON_OPERATION`, indicating that the enhancement mode is being activated.
 *   - Invokes `perform_enhancement_mode()` to apply the enhancement settings.
 *   - Calls `perform_enhancement()` to execute the enhancement effect on the camera output.
 *   - Updates `main_menu_index` to `WHITEBALANCE_OPTION`, redirecting the user to the white balance option.
 *   - Changes `menu_state` to `HOMESCREEN`, effectively returning the user to the home screen.
 * 
 * - **ENHANCEMENT_OFF**: 
 *   - Performs the same series of actions as `ENHANCEMENT_ON`, but sets `enh_index` to 
 *   `ENHANCEMENT_OFF_OPERATION` to indicate the deactivation of enhancement mode.
 *   - Clears the display, applies the necessary changes, and redirects to the white balance option 
 *   before returning to the home screen.
 *
 * - **ENHANCEMENT_OPTION**: 
 *   - No actions are taken for this case, allowing the user to remain in the enhancement menu without 
 *   changes.
 * 
 * - **default**: 
 *   - Catches any unexpected states, ensuring no actions are performed if `main_menu_index` does not 
 *   match any defined cases.
 *
 * This function facilitates the toggling of the enhancement feature, allowing users to turn the 
 * enhancement mode on or off while managing the user interface appropriately. The transitions 
 * ensure that the camera settings are updated correctly, maintaining a seamless user experience.
 *
 * @dependency Relies on global variables such as `main_menu_index`, `enh_index`, and the functions 
 * `delete_screen()`, `perform_enhancement_mode()`, and `perform_enhancement()` to manage the 
 * enhancement feature effectively. 
 * @req CAM_ENH_CNTRL: This function is integral to the camera's enhancement settings, 
 * providing a mechanism for users to toggle enhancement options conveniently.
 */


void scs_enhancement_switch_css(void)
{
    switch (main_menu_index)
    {
        case ENHANCEMENT_ON:
        {
            delete_screen();
            enh_index = ENHANCEMENT_ON_OPERATION;
            perform_enhancement_mode();
            perform_enhancement();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case ENHANCEMENT_OFF:
        {
            delete_screen();
            enh_index = ENHANCEMENT_OFF_OPERATION;
            perform_enhancement_mode();
            perform_enhancement();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case ENHANCEMENT_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

/**
 * @brief Adjusts the saturation level in a cyclic manner for camera settings.
 * @details This function is called to decrement the saturation level, cycling through predefined 
 * saturation levels based on the current index (`stu_index`). The function uses a switch-case 
 * structure to handle the transitions between different saturation levels. Each case represents 
 * a specific color level, and the function sets the `stu_index` to the next lower saturation level. 
 * If the saturation level reaches the lowest level (COLORLEVEL0), it wraps around to the highest 
 * level (COLORLEVEL34), ensuring a continuous cycling effect.
 *
 * The specific cases handled are as follows:
 * - **COLORLEVEL34** to **COLORLEVEL1**: For each case, the function decrements the saturation 
 *   level by setting `stu_index` to the next lower saturation level. This effectively lowers the 
 *   saturation in a stepwise fashion.
 * - **COLORLEVEL0**: When the saturation level is at the lowest point, it wraps around and sets 
 *   `stu_index` to `COLORLEVEL34`, allowing the user to cycle back to the highest saturation level.
 * 
 * - **default**: If `stu_index` does not match any of the defined saturation levels, it defaults 
 *   to setting `stu_index` to `COLORLEVEL0`. This acts as a safety net, ensuring that the saturation 
 *   index is always valid.
 *
 * This function provides a structured way to manage saturation levels, allowing users to reduce 
 * saturation incrementally while seamlessly looping back to the highest level when necessary. 
 * This ensures an intuitive user experience when adjusting color settings.
 *
 * @dependency Relies on the global variable `stu_index` to determine the current saturation level. 
 * The constants representing saturation levels (e.g., `COLORLEVEL0`, `COLORLEVEL34`, etc.) must be 
 * defined elsewhere in the code to ensure correct operation.
 * @req CAM_SAT_CNTRL: This function is part of the camera's saturation management system, 
 * facilitating user control over color saturation effectively.
 */

void scs_saturation_cnsad(void)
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
 * @brief Manages the navigation through the main menu options in the camera settings interface.
 * @details This function is triggered to cycle through the main menu options based on the current 
 * selection indicated by `main_menu_index`. It uses a switch-case structure to define the sequence 
 * of menu options and update the `main_menu_index` accordingly, allowing users to navigate through 
 * the menu in a predefined order. Each case corresponds to a specific menu option, facilitating 
 * a structured flow between settings.
 *
 * The specific cases handled are as follows:
 * - **WHITEBALANCE_OPTION**: Advances the selection to the sharpness option by setting 
 *   `main_menu_index` to `SHARPNESS_OPTION`.
 * - **SHARPNESS_OPTION**: Moves to the profile option, updating `main_menu_index` to 
 *   `PROFILE_OPTION`.
 * - **PROFILE_OPTION**: Advances to the enhancement option, setting `main_menu_index` to 
 *   `ENHANCEMENT_OPTION`.
 * - **ENHANCEMENT_OPTION**: Moves to the zoom option, updating `main_menu_index` to 
 *   `ZOOM_OPTION`.
 * - **ZOOM_OPTION**: Advances to the saturation option, setting `main_menu_index` to 
 *   `SATURATION_OPTION`.
 * - **SATURATION_OPTION**: Cycles back to the white balance option by setting 
 *   `main_menu_index` to `WHITEBALANCE_OPTION`, creating a circular navigation through the menu.
 *
 * - **default**: Catches any unexpected cases, resetting `main_menu_index` to 
 *   `WHITEBALANCE_OPTION`. This ensures that the menu index remains valid and provides a fallback 
 *   to the starting point of the menu.
 *
 * This function enhances user navigation within the main menu, allowing for easy access to various 
 * camera settings in a logical order. The circular navigation pattern ensures that users can 
 * continuously cycle through the options without encountering an endpoint.
 *
 * @dependency Relies on the global variable `main_menu_index` to determine the current menu 
 * option. The constants representing each menu option (e.g., `WHITEBALANCE_OPTION`, 
 * `SHARPNESS_OPTION`, etc.) must be defined elsewhere in the code to ensure correct operation.
 * @req CAM_MAIN_MENU_NAV: This function is a critical part of the camera's main menu system, 
 * enabling users to navigate through settings efficiently.
 */



void sc_in_mainmenu_cnsad(void)
{
    switch (main_menu_index)
    {
        case WHITEBALANCE_OPTION:
        {
            main_menu_index = SHARPNESS_OPTION;
            break;
        }
        case SHARPNESS_OPTION:
        {
            main_menu_index = PROFILE_OPTION;
            break;
        }
        case PROFILE_OPTION:
        {
            main_menu_index = ENHANCEMENT_OPTION;
            break;
        }
        case ENHANCEMENT_OPTION:
        {
            main_menu_index = ZOOM_OPTION;
            break;
        }
        case ZOOM_OPTION:
        {
            main_menu_index = SATURATION_OPTION;
            break;
        }
        case SATURATION_OPTION:
        {
            main_menu_index = WHITEBALANCE_OPTION;
            break;
        }
        default:
        {
            main_menu_index = WHITEBALANCE_OPTION;
            break;
        }
    }
}

/**
 * @brief Adjusts the sharpness level in the camera settings.
 * @details This function is invoked to cycle through the available sharpness levels based on the 
 * current sharpness index (`shp_index`). It utilizes a switch-case structure to define the 
 * transitions between different sharpness settings. Each case corresponds to a specific sharpness 
 * level, allowing users to adjust the sharpness in a systematic manner. The function cycles through 
 * the levels in a defined order, enabling intuitive user control over image sharpness.
 *
 * The specific cases handled are as follows:
 * - **SHARPEST**: When the sharpness is currently set to the highest level, it transitions to the 
 *   `SHARP` level by updating `shp_index` to `SHARP`.
 * - **SHARP**: When set to the sharp level, it moves to the `SOFT` level, setting `shp_index` to 
 *   `SOFT`.
 * - **SOFT**: When the sharpness is soft, it transitions to the `SHARPNESSOFF` level, updating 
 *   `shp_index` to `SHARPNESSOFF`.
 * - **SHARPNESSOFF**: If the sharpness is off, it cycles back to the highest sharpness level, 
 *   setting `shp_index` to `SHARPEST`, allowing for continuous adjustment.
 *
 * - **default**: If `shp_index` does not match any of the defined sharpness levels, it defaults to 
 *   setting `shp_index` to `SHARPNESSOFF`. This serves as a safeguard to ensure that the sharpness 
 *   index remains valid.
 *
 * This function provides a structured way to manage sharpness levels, allowing users to adjust 
 * sharpness incrementally while seamlessly cycling back to the highest level when necessary. 
 * This functionality ensures an intuitive user experience when fine-tuning camera settings.
 *
 * @dependency Relies on the global variable `shp_index` to determine the current sharpness level. 
 * The constants representing sharpness levels (e.g., `SHARPEST`, `SHARP`, `SOFT`, 
 * `SHARPNESSOFF`) must be defined elsewhere in the code to ensure proper operation.
 * @req CAM_SHRP_CNTL: This function is integral to the camera's sharpness management 
 * system, providing users with a mechanism to control image sharpness effectively.
 */

void scs_sharpness_cnsad(void)
{
    switch (shp_index)
    {
        case SHARPEST:
        {
            shp_index = SHARP;
            break;
        }
        case SHARP:
        {
            shp_index = SOFT;
            break;
        }
        case SOFT:
        {
            shp_index = SHARPNESSOFF;
            break;
        }
        case SHARPNESSOFF:
        {
            shp_index = SHARPEST;
            break;
        }
        default:
        {
            shp_index = SHARPNESSOFF;
            break;
        }
    }
}

/**
 * @brief Cycles through the available profiles in the camera settings.
 * @details This function is invoked to change the current profile selection based on the current 
 * profile index (`profile_index`). It employs a switch-case structure to define the transitions 
 * between different profiles, allowing users to navigate through predefined settings in a systematic 
 * manner. The function cycles through the profiles in a set order, enabling intuitive user control 
 * over the camera's profile settings.
 *
 * The specific cases handled are as follows:
 * - **PROFILE5**: When the current profile is set to PROFILE5, it transitions to PROFILE4 by 
 *   updating `profile_index` to `PROFILE4`.
 * - **PROFILE4**: When set to PROFILE4, it moves to PROFILE3, updating `profile_index` to 
 *   `PROFILE3`.
 * - **PROFILE3**: When the current profile is PROFILE3, it transitions to PROFILE2 by setting 
 *   `profile_index` to `PROFILE2`.
 * - **PROFILE2**: When set to PROFILE2, it moves to PROFILE1, updating `profile_index` to 
 *   `PROFILE1`.
 * - **PROFILE1**: When the current profile is PROFILE1, it wraps around to PROFILE5, setting 
 *   `profile_index` to `PROFILE5`, allowing continuous cycling through the profiles.
 *
 * - **default**: If `profile_index` does not match any of the defined profiles, it defaults to 
 *   setting `profile_index` to `PROFILE1`. This acts as a safeguard to ensure that the profile index 
 *   remains valid and starts from a known state.
 *
 * This function provides a structured way to manage profile selections, allowing users to switch 
 * between profiles incrementally while wrapping back to the first profile when necessary. 
 * This functionality ensures an intuitive user experience when configuring camera profiles.
 *
 * @dependency Relies on the global variable `profile_index` to determine the current profile. 
 * The constants representing profiles (e.g., `PROFILE1`, `PROFILE2`, `PROFILE3`, 
 * `PROFILE4`, `PROFILE5`) must be defined elsewhere in the code to ensure proper operation.
 * @req CAM_PROF_CNTL: This function is integral to the camera's profile management system, 
 * enabling users to switch between different settings effectively.
 */

void scs_profile_cnasd(void)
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
}

/**
 * @brief Toggles the enhancement settings in the camera menu.
 * @details This function is invoked to switch between the enhancement modes in the camera settings 
 * interface. It employs two separate switch-case structures to manage the state of the enhancement 
 * feature. The first structure handles the main menu index (`main_menu_index`), while the second 
 * structure manages the enhancement index (`enh_index`). This dual control allows users to easily 
 * toggle the enhancement feature on and off.
 *
 * The specific cases handled for `main_menu_index` are as follows:
 * - **ENHANCEMENT_ON**: If the enhancement is currently enabled, it changes the state to 
 *   **ENHANCEMENT_OFF**, effectively disabling the enhancement feature.
 * - **ENHANCEMENT_OFF**: If the enhancement is currently disabled, it updates the state to 
 *   **ENHANCEMENT_ON**, enabling the enhancement feature.
 * - **default**: If `main_menu_index` does not match any defined states, it defaults to 
 *   **ENHANCEMENT_OFF**, ensuring that the enhancement feature starts in a known state.
 *
 * The specific cases handled for `enh_index` are as follows:
 * - **ENHANCEMENT_ON_OPERATION**: When the enhancement is currently in the "on" operation state, 
 *   it changes to **ENHANCEMENT_OFF_OPERATION**, indicating that the enhancement operation is now off.
 * - **ENHANCEMENT_OFF_OPERATION**: If the enhancement is currently in the "off" operation state, 
 *   it switches to **ENHANCEMENT_ON_OPERATION**, indicating that the enhancement operation is now on.
 * - **default**: If `enh_index` does not match any defined states, it defaults to 
 *   **ENHANCEMENT_ON_OPERATION**, ensuring that the enhancement operation starts in a known state.
 *
 * This function provides a straightforward way for users to toggle enhancement settings, 
 * enabling or disabling the feature based on their preferences. The use of two distinct indexes 
 * ensures clarity and separation of the user interface state and the operational state of 
 * the enhancement feature.
 *
 * @dependency Relies on global variables `main_menu_index` and `enh_index` to determine 
 * the current states of the menu and enhancement settings. The constants representing states 
 * (e.g., `ENHANCEMENT_ON`, `ENHANCEMENT_OFF`, `ENHANCEMENT_ON_OPERATION`, 
 * `ENHANCEMENT_OFF_OPERATION`) must be defined elsewhere in the code to ensure proper operation.
 * @req CAM_ENH_TOGGLE: This function is integral to the camera's enhancement management 
 * system, enabling users to switch the enhancement feature on and off effectively.
 */

void scs_enhancement_switch_cnasd(void)
{
    switch (main_menu_index)
    {
        case ENHANCEMENT_ON:
        {
            main_menu_index = ENHANCEMENT_OFF;
            break;
        }
        case ENHANCEMENT_OFF:
        {
            main_menu_index = ENHANCEMENT_ON;
            break;
        }
        default:
        {
            main_menu_index = ENHANCEMENT_OFF;
            break;
        }
    }

    switch (enh_index)
    {
        case ENHANCEMENT_ON_OPERATION:
        {
            enh_index = ENHANCEMENT_OFF_OPERATION;
            break;
        }
        case ENHANCEMENT_OFF_OPERATION:
        {
            enh_index = ENHANCEMENT_ON_OPERATION;
            break;
        }
        default:
        {
            enh_index = ENHANCEMENT_ON_OPERATION;
            break;
        }
    }
}


/**
 * @brief Cycles through the available zoom options in the camera settings.
 * @details This function is called to adjust the current zoom level based on the current 
 * zoom index (`zoom_index`). It uses a switch-case structure to define the transitions 
 * between different zoom options, allowing users to navigate through the available zoom 
 * levels in a systematic manner. The function cycles through the zoom options in a defined 
 * order, enabling intuitive user control over zoom settings.
 *
 * The specific cases handled are as follows:
 * - **ZOOM_OPTION4**: When the zoom index is at the fourth option, it transitions to the 
 *   third zoom option by updating `zoom_index` to `ZOOM_OPTION3`.
 * - **ZOOM_OPTION3**: When the zoom index is at the third option, it moves to the second zoom 
 *   option, setting `zoom_index` to `ZOOM_OPTION2`.
 * - **ZOOM_OPTION2**: When the current zoom index is at the second option, it transitions to 
 *   the first zoom option by updating `zoom_index` to `ZOOM_OPTION1`.
 * - **ZOOM_OPTION1**: When the zoom index is at the first option, it wraps around to the 
 *   fourth zoom option, setting `zoom_index` to `ZOOM_OPTION4`, allowing continuous cycling 
 *   through the zoom levels.
 *
 * - **default**: If `zoom_index` does not match any of the defined zoom options, it defaults to 
 *   setting `zoom_index` to `ZOOM_OPTION1`. This acts as a safeguard to ensure that the zoom 
 *   index remains valid and starts from a known state.
 *
 * This function provides a structured way to manage zoom levels, allowing users to adjust 
 * zoom incrementally while seamlessly cycling back to the highest option when necessary. 
 * This functionality ensures an intuitive user experience when configuring camera zoom settings.
 *
 * @dependency Relies on the global variable `zoom_index` to determine the current zoom level. 
 * The constants representing zoom options (e.g., `ZOOM_OPTION1`, `ZOOM_OPTION2`, 
 * `ZOOM_OPTION3`, `ZOOM_OPTION4`) must be defined elsewhere in the code to ensure proper operation.
 * @req CAM_ZM_CNTL: This function is integral to the camera's zoom management system, 
 * enabling users to switch between different zoom levels effectively.
 */


void scs_zoom_cnasd(void)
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
            zoom_index = ZOOM_OPTION1;
            break;
        }
    }
}

/**
 * @brief Cycles through the available saturation color levels in the camera settings.
 * @details This function is invoked to adjust the current saturation level based on the 
 * current saturation index (`stu_index`). It utilizes a switch-case structure to define the 
 * transitions between different color levels, allowing users to navigate through the available 
 * saturation settings in a systematic manner. The function cycles through the color levels 
 * in a defined order, enabling intuitive user control over saturation adjustments.
 *
 * The specific cases handled are as follows:
 * - **COLORLEVEL0**: When the saturation index is at the lowest level, it transitions to 
 *   COLORLEVEL1 by updating `stu_index` to `COLORLEVEL1`.
 * - **COLORLEVEL1**: When set to COLORLEVEL1, it moves to COLORLEVEL2, updating 
 *   `stu_index` to `COLORLEVEL2`.
 * - **COLORLEVEL2**: When the current saturation index is at COLORLEVEL2, it transitions to 
 *   COLORLEVEL3 by updating `stu_index` to `COLORLEVEL3`.
 * - **COLORLEVEL3** to **COLORLEVEL33**: Each subsequent case continues this pattern, 
 *   moving from one color level to the next higher level until reaching COLORLEVEL34.
 * - **COLORLEVEL34**: When the saturation index reaches COLORLEVEL34, it wraps around to 
 *   COLORLEVEL0, allowing continuous cycling through the saturation levels.
 *
 * - **default**: If `stu_index` does not match any of the defined saturation levels, it defaults 
 *   to setting `stu_index` to `COLORLEVEL0`. This serves as a safeguard to ensure that the 
 *   saturation index remains valid and starts from a known state.
 *
 * This function provides a structured way to manage saturation levels, allowing users to adjust 
 * saturation incrementally while seamlessly cycling back to the lowest level when necessary. 
 * This functionality ensures an intuitive user experience when configuring camera saturation settings.
 *
 * @dependency Relies on the global variable `stu_index` to determine the current saturation level. 
 * The constants representing color levels (e.g., `COLORLEVEL0`, `COLORLEVEL1`, `COLORLEVEL2`, 
 * ..., `COLORLEVEL34`) must be defined elsewhere in the code to ensure proper operation.
 * @req CAM_SAT_CNTL: This function is integral to the camera's saturation management 
 * system, enabling users to switch between different saturation levels effectively.
 */


void scs_saturation_cnsau(void)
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
        default:
        {
            stu_index = COLORLEVEL0;
            break;
        }
    }
}



/**
 * @brief Cycles through the main menu options in the camera settings.
 * @details This function is invoked to navigate through the main menu options based on the 
 * current menu index (`main_menu_index`). It uses a switch-case structure to define the 
 * transitions between different menu options, allowing users to cycle through the available 
 * settings in a circular manner. This function provides a seamless navigation experience 
 * within the main menu of the camera settings.
 *
 * The specific cases handled are as follows:
 * - **SATURATION_OPTION**: If the current menu index is set to saturation, it transitions 
 *   to the zoom option by updating `main_menu_index` to `ZOOM_OPTION`.
 * - **ZOOM_OPTION**: When at the zoom option, it moves to the enhancement option, updating 
 *   `main_menu_index` to `ENHANCEMENT_OPTION`.
 * - **ENHANCEMENT_OPTION**: If the current index is set to enhancement, it transitions to 
 *   the profile option, updating `main_menu_index` to `PROFILE_OPTION`.
 * - **PROFILE_OPTION**: When the menu index is at the profile option, it moves to the 
 *   sharpness option, setting `main_menu_index` to `SHARPNESS_OPTION`.
 * - **SHARPNESS_OPTION**: If currently in the sharpness option, it transitions to the 
 *   white balance option, updating `main_menu_index` to `WHITEBALANCE_OPTION`.
 * - **WHITEBALANCE_OPTION**: When the index is at white balance, it wraps around to the 
 *   saturation option, setting `main_menu_index` to `SATURATION_OPTION`, completing the cycle.
 *
 * - **default**: If `main_menu_index` does not match any of the defined options, it defaults 
 *   to setting `main_menu_index` to `SATURATION_OPTION`. This acts as a safeguard to ensure 
 *   that the menu index remains valid and starts from a known state.
 *
 * This function effectively manages the navigation through the main menu options, ensuring 
 * that users can easily move from one setting to another in a circular fashion. This structure 
 * promotes a user-friendly interface when configuring camera settings.
 *
 * @dependency Relies on the global variable `main_menu_index` to determine the current menu 
 * option. The constants representing menu options (e.g., `SATURATION_OPTION`, `ZOOM_OPTION`, 
 * `ENHANCEMENT_OPTION`, `PROFILE_OPTION`, `SHARPNESS_OPTION`, `WHITEBALANCE_OPTION`) must be 
 * defined elsewhere in the code to ensure proper operation.
 * @req CAM_MAIN_NAV: This function is integral to the camera's main menu navigation 
 * system, enabling users to switch between different menu options effectively.
 */


void sc_in_mainmenu_cnsau(void)
{
    switch (main_menu_index)
    {
        case SATURATION_OPTION: 
        {
            main_menu_index = ZOOM_OPTION;
            break;
        }
        case ZOOM_OPTION: 
        {
            main_menu_index = ENHANCEMENT_OPTION;
            break;
        }
        case ENHANCEMENT_OPTION: 
        {
            main_menu_index = PROFILE_OPTION;
            break;
        }
        case PROFILE_OPTION: 
        {
            main_menu_index = SHARPNESS_OPTION;
            break;
        }
        case SHARPNESS_OPTION: 
        {
            main_menu_index = WHITEBALANCE_OPTION;
            break;
        }
        case WHITEBALANCE_OPTION: 
        {
            main_menu_index = SATURATION_OPTION;
            break;
        }
        default: 
        {
            main_menu_index = SATURATION_OPTION;
            break;
        }
    }
}


/**
 * @brief Cycles through the available sharpness settings in the image processing module.
 * @details This function is designed to adjust the current sharpness level based on the 
 * current sharpness index (`shp_index`). It employs a switch-case structure to manage 
 * the transitions between different sharpness levels, enabling users to easily navigate 
 * through the available settings in a systematic way. The function cycles through the 
 * sharpness levels in a defined order, allowing for intuitive adjustments by the user.
 *
 * The specific cases handled are as follows:
 * - **SHARPNESSOFF**: When the sharpness index is set to SHARPNESSOFF, it transitions 
 *   to SOFT by updating `shp_index` to `SOFT`.
 * - **SOFT**: When the current sharpness index is SOFT, it moves to SHARP, updating 
 *   `shp_index` to `SHARP`.
 * - **SHARP**: When at the SHARP level, it transitions to SHARPEST by updating 
 *   `shp_index` to `SHARPEST`.
 * - **SHARPEST**: Upon reaching the SHARPEST level, it wraps around and sets 
 *   `shp_index` back to SHARPNESSOFF, allowing continuous cycling through the sharpness 
 *   settings.
 *
 * - **default**: If `shp_index` does not match any of the defined sharpness levels, 
 *   it defaults to setting `shp_index` to SHARPNESSOFF. This serves as a safeguard 
 *   to ensure that the sharpness index remains valid and starts from a known state.
 *
 * This function provides a structured approach to managing sharpness settings, 
 * allowing users to adjust sharpness incrementally while seamlessly cycling back to 
 * the lowest level when necessary. This functionality ensures an intuitive user 
 * experience when configuring image sharpness settings.
 *
 * @dependency Relies on the global variable `shp_index` to determine the current 
 * sharpness level. The constants representing sharpness levels (e.g., 
 * `SHARPNESSOFF`, `SOFT`, `SHARP`, `SHARPEST`) must be defined elsewhere in the code 
 * to ensure proper operation.
 * @req IMG_PROC_SHARP_CNTL: This function is integral to the image processing system's 
 * sharpness management, enabling users to switch between different sharpness levels effectively.
 */


void scs_sharpness_cnsau(void)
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

/**
 * @brief Handles user interactions for adjusting saturation settings in the main menu.
 * @details This function is invoked to manage the current menu state based on the 
 * value of `main_menu_index`. It utilizes a switch-case structure to define the 
 * actions corresponding to different menu options, enabling users to navigate 
 * through saturation settings seamlessly. The function specifically processes the 
 * saturation level option and transitions to the next relevant menu option.
 *
 * The specific cases handled are as follows:
 * - **SATURATION_LEVEL**: When the `main_menu_index` is set to SATURATION_LEVEL, 
 *   the function first deletes the current screen display using `delete_screen()`. 
 *   It then calls `perform_saturation_level()` to execute the functionality 
 *   associated with adjusting the saturation level. After completing these actions, 
 *   it updates `main_menu_index` to WHITEBALANCE_OPTION, preparing the system to 
 *   move to the next menu option, and sets `menu_state` to HOMESCREEN.
 * 
 * - **SATURATION_OPTION**: When the current index is SATURATION_OPTION, 
 *   no action is performed, allowing the user to remain in the saturation menu.
 * 
 * - **default**: If `main_menu_index` does not match any of the defined menu options, 
 *   the default case executes, where no specific action is taken. This allows the 
 *   function to handle unexpected index values gracefully without altering the menu state.
 *
 * This function provides a structured way to manage saturation-related menu 
 * interactions, ensuring users can adjust saturation settings effectively while 
 * transitioning smoothly to the next menu state.
 *
 * @dependency Relies on the global variables `main_menu_index` and `menu_state` 
 * to determine the current menu option and state. The constants representing menu 
 * options (e.g., `SATURATION_LEVEL`, `WHITEBALANCE_OPTION`, `SATURATION_OPTION`) 
 * must be defined elsewhere in the code to ensure proper operation.
 * @req IMG_MENU_SATURATION: This function is integral to the user interface's 
 * saturation management, allowing users to interact with and adjust saturation settings.
 */


void scs_saturation_css(void)
{
    switch (main_menu_index)
    {
        case SATURATION_LEVEL:
        {
            delete_screen();
            perform_saturation_level();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case SATURATION_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}


/**
 * @brief Manages user interactions for adjusting zoom settings in the main menu.
 * @details This function is called to handle menu navigation based on the 
 * value of `main_menu_index`. It employs a switch-case structure to define the 
 * actions for different menu options, enabling users to seamlessly navigate 
 * through zoom settings. The function specifically processes the zoom level option 
 * and transitions to the next relevant menu option.
 *
 * The specific cases handled are as follows:
 * - **ZOOM_LEVEL**: When `main_menu_index` is set to ZOOM_LEVEL, the function first 
 *   deletes the current screen display using `delete_screen()`. It then invokes 
 *   `perform_zoom_level()` to execute the functionality related to adjusting the 
 *   zoom level. After completing these actions, it updates `main_menu_index` 
 *   to WHITEBALANCE_OPTION, setting up the system to proceed to the next menu 
 *   option, and sets `menu_state` to HOMESCREEN.
 * 
 * - **ZOOM_OPTION**: When the current index is ZOOM_OPTION, no action is taken, 
 *   allowing the user to remain in the zoom menu.
 * 
 * - **default**: If `main_menu_index` does not match any of the defined menu options, 
 *   the default case executes, where no specific action occurs. This allows the 
 *   function to handle unexpected index values gracefully without altering the menu state.
 *
 * This function provides a structured way to manage zoom-related menu interactions, 
 * ensuring users can adjust zoom settings effectively while transitioning smoothly 
 * to the next menu state.
 *
 * @dependency Relies on the global variables `main_menu_index` and `menu_state` 
 * to determine the current menu option and state. The constants representing menu 
 * options (e.g., `ZOOM_LEVEL`, `WHITEBALANCE_OPTION`, `ZOOM_OPTION`) must be defined 
 * elsewhere in the code to ensure proper operation.
 * @req IMG_MENU_ZOOM: This function is integral to the user interface's zoom 
 * management, allowing users to interact with and adjust zoom settings.
 */


void scs_zoom_css(void)
{
    switch (main_menu_index)
    {
        case ZOOM_LEVEL:
        {
            delete_screen();
            perform_zoom_level();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case ZOOM_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}


/**
 * @brief Manages user interactions for adjusting gain settings in the main menu.
 * @details This function is invoked to handle menu navigation based on the 
 * value of `main_menu_index`. It utilizes a switch-case structure to define the 
 * actions corresponding to different menu options, enabling users to navigate 
 * through gain settings efficiently. The function specifically processes the gain 
 * level option and transitions to the next relevant menu option.
 *
 * The specific cases handled are as follows:
 * - **GAIN_LEVEL**: When `main_menu_index` is set to GAIN_LEVEL, the function first 
 *   deletes the current screen display using `delete_screen()`. It then updates 
 *   `main_menu_index` to WHITEBALANCE_OPTION, preparing the system to move to 
 *   the next menu option, and sets `menu_state` to HOMESCREEN.
 * 
 * - **GAIN_OPTION**: When the current index is GAIN_OPTION, no action is taken, 
 *   allowing the user to remain in the gain menu.
 * 
 * - **default**: If `main_menu_index` does not match any of the defined menu options, 
 *   the default case executes, where no specific action is taken. This allows the 
 *   function to handle unexpected index values gracefully without altering the menu state.
 *
 * This function provides a structured approach to managing gain-related menu 
 * interactions, ensuring users can adjust gain settings effectively while 
 * transitioning smoothly to the next menu state.
 *
 * @dependency Relies on the global variables `main_menu_index` and `menu_state` 
 * to determine the current menu option and state. The constants representing menu 
 * options (e.g., `GAIN_LEVEL`, `WHITEBALANCE_OPTION`, `GAIN_OPTION`) must be defined 
 * elsewhere in the code to ensure proper operation.
 * @req IMG_MENU_GAIN: This function is integral to the user interface's gain 
 * management, allowing users to interact with and adjust gain settings.
 */

void scs_gain_css(void)
{
    switch (main_menu_index)
    {
        case GAIN_LEVEL:
        {
            delete_screen();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case GAIN_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

/**
 * @brief Manages user interactions for adjusting gain ICG settings in the main menu.
 * @details This function is called to handle menu navigation based on the 
 * value of `main_menu_index`. It employs a switch-case structure to define the 
 * actions corresponding to different menu options, enabling users to navigate 
 * through gain ICG settings efficiently. The function specifically processes the 
 * gain ICG level option and transitions to the next relevant menu option.
 *
 * The specific cases handled are as follows:
 * - **GAINICG_LEVEL**: When `main_menu_index` is set to GAINICG_LEVEL, the function 
 *   first deletes the current screen display using `delete_screen()`. It then updates 
 *   `main_menu_index` to WHITEBALANCE_OPTION, preparing the system to move to 
 *   the next menu option, and sets `menu_state` to HOMESCREEN.
 * 
 * - **GAINICG_OPTION**: When the current index is GAINICG_OPTION, no action is taken, 
 *   allowing the user to remain in the gain ICG menu.
 * 
 * - **default**: If `main_menu_index` does not match any of the defined menu options, 
 *   the default case executes, where no specific action is taken. This allows the 
 *   function to handle unexpected index values gracefully without altering the menu state.
 *
 * This function provides a structured approach to managing gain ICG-related menu 
 * interactions, ensuring users can adjust gain ICG settings effectively while 
 * transitioning smoothly to the next menu state.
 *
 * @dependency Relies on the global variables `main_menu_index` and `menu_state` 
 * to determine the current menu option and state. The constants representing menu 
 * options (e.g., `GAINICG_LEVEL`, `WHITEBALANCE_OPTION`, `GAINICG_OPTION`) must be defined 
 * elsewhere in the code to ensure proper operation.
 * @req IMG_MENU_GAINICG: This function is integral to the user interface's gain ICG 
 * management, allowing users to interact with and adjust gain ICG settings.
 */




void scs_gain_icg_css(void)
{
    switch (main_menu_index)
    {
        case GAINICG_LEVEL:
        {
            delete_screen();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case GAINICG_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

/**
 * @brief Cycles through the available user profiles in the settings.
 * @details This function is invoked to adjust the current profile based on the 
 * value of `profile_index`. It utilizes a switch-case structure to define the 
 * transitions between different profiles, allowing users to navigate through the 
 * available settings in a systematic manner. The function cycles through the profiles 
 * in a defined order, enabling intuitive user control over profile selections.
 *
 * The specific cases handled are as follows:
 * - **PROFILE1**: When the profile index is at PROFILE1, it transitions to 
 *   PROFILE2 by updating `profile_index` to `PROFILE2`.
 * - **PROFILE2**: When set to PROFILE2, it moves to PROFILE3, updating 
 *   `profile_index` to `PROFILE3`.
 * - **PROFILE3**: When the current profile index is at PROFILE3, it transitions 
 *   to PROFILE4 by updating `profile_index` to `PROFILE4`.
 * - **PROFILE4**: When at PROFILE4, it moves to PROFILE5, updating 
 *   `profile_index` to `PROFILE5`.
 * - **PROFILE5**: When the profile index reaches PROFILE5, it wraps around 
 *   to PROFILE1, allowing continuous cycling through the profiles.
 *
 * - **default**: If `profile_index` does not match any of the defined profiles, 
 *   it defaults to setting `profile_index` to PROFILE1. This serves as a safeguard 
 *   to ensure that the profile index remains valid and starts from a known state.
 *
 * This function provides a structured way to manage user profiles, allowing 
 * users to adjust settings incrementally while seamlessly cycling back to the 
 * first profile when necessary. This functionality ensures an intuitive user 
 * experience when configuring profile settings.
 *
 * @dependency Relies on the global variable `profile_index` to determine the 
 * current profile. The constants representing profiles (e.g., 
 * `PROFILE1`, `PROFILE2`, `PROFILE3`, `PROFILE4`, `PROFILE5`) must be defined 
 * elsewhere in the code to ensure proper operation.
 * @req USER_PROFILE_MGMT: This function is integral to the user profile management 
 * system, enabling users to switch between different profiles effectively.
 */

void scs_profile_cnsau(void)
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
 * @brief Cycles through the available enhancement modes for image processing.
 * @details This function is invoked to adjust the current enhancement mode based 
 * on the value of `enhmode_index`. It employs a switch-case structure to define 
 * the transitions between different enhancement modes, allowing users to navigate 
 * through the available settings in a systematic manner. The function cycles through 
 * the enhancement modes in a defined order, enabling intuitive user control over 
 * enhancement adjustments.
 *
 * The specific cases handled are as follows:
 * - **ENHANCE_RED**: When the enhancement mode index is set to ENHANCE_RED, 
 *   it transitions to ENHANCE_YELLOW by updating `enhmode_index` to 
 *   `ENHANCE_YELLOW`.
 * - **ENHANCE_YELLOW**: When at ENHANCE_YELLOW, it moves to ENHANCE_RED_YELLOW, 
 *   updating `enhmode_index` to `ENHANCE_RED_YELLOW`.
 * - **ENHANCE_RED_YELLOW**: When the current enhancement mode index is at 
 *   ENHANCE_RED_YELLOW, it wraps around back to ENHANCE_RED, updating 
 *   `enhmode_index` to `ENHANCE_RED`.
 *
 * - **default**: If `enhmode_index` does not match any of the defined enhancement 
 *   modes, it defaults to setting `enhmode_index` to ENHANCE_RED. This serves 
 *   as a safeguard to ensure that the enhancement mode index remains valid and 
 *   starts from a known state.
 *
 * This function provides a structured way to manage enhancement modes, allowing 
 * users to adjust settings incrementally while seamlessly cycling back to the 
 * first mode when necessary. This functionality ensures an intuitive user 
 * experience when configuring enhancement settings.
 *
 * @dependency Relies on the global variable `enhmode_index` to determine the 
 * current enhancement mode. The constants representing enhancement modes (e.g., 
 * `ENHANCE_RED`, `ENHANCE_YELLOW`, `ENHANCE_RED_YELLOW`) must be defined 
 * elsewhere in the code to ensure proper operation.
 * @req IMG_ENHANCEMENT_MGMT: This function is integral to the image processing 
 * system's enhancement management, enabling users to switch between different 
 * enhancement modes effectively.
 */

void scs_enhancement_mode_cnsau(void)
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
 * @brief Toggles the enhancement settings in the main menu and the enhancement operations.
 * @details This function is invoked to manage the current enhancement settings based 
 * on the values of `main_menu_index` and `enh_index`. It utilizes two switch-case 
 * structures to define the transitions between different enhancement states, allowing 
 * users to easily toggle between enhancement options and their operational states.
 *
 * The specific cases handled for the main menu are as follows:
 * - **ENHANCEMENT_OFF**: When the main menu index is set to ENHANCEMENT_OFF, 
 *   it transitions to ENHANCEMENT_ON by updating `main_menu_index` to 
 *   `ENHANCEMENT_ON`.
 * - **ENHANCEMENT_ON**: When the current index is ENHANCEMENT_ON, it moves to 
 *   ENHANCEMENT_OFF by updating `main_menu_index` to `ENHANCEMENT_OFF`.
 *
 * - **default**: If `main_menu_index` does not match any of the defined enhancement 
 *   states, it defaults to setting `main_menu_index` to ENHANCEMENT_ON. This serves 
 *   as a safeguard to ensure that the main menu index remains valid and starts 
 *   from a known state.
 *
 * The specific cases handled for enhancement operations are as follows:
 * - **ENHANCEMENT_OFF_OPERATION**: When `enh_index` is set to 
 *   ENHANCEMENT_OFF_OPERATION, it transitions to ENHANCEMENT_ON_OPERATION by 
 *   updating `enh_index` to `ENHANCEMENT_ON_OPERATION`.
 * - **ENHANCEMENT_ON_OPERATION**: When the current index is 
 *   ENHANCEMENT_ON_OPERATION, it moves to ENHANCEMENT_OFF_OPERATION by 
 *   updating `enh_index` to `ENHANCEMENT_OFF_OPERATION`.
 *
 * - **default**: If `enh_index` does not match any of the defined enhancement 
 *   operation states, it defaults to setting `enh_index` to 
 *   ENHANCEMENT_ON_OPERATION. This ensures that the enhancement index remains 
 *   valid and starts from a known state.
 *
 * This function provides a structured way to manage enhancement toggles, allowing 
 * users to switch enhancement settings and operations effectively, while ensuring 
 * a smooth user experience.
 *
 * @dependency Relies on the global variables `main_menu_index` and `enh_index` 
 * to determine the current enhancement settings and operations. The constants 
 * representing enhancement states (e.g., `ENHANCEMENT_OFF`, `ENHANCEMENT_ON`, 
 * `ENHANCEMENT_OFF_OPERATION`, `ENHANCEMENT_ON_OPERATION`) must be defined 
 * elsewhere in the code to ensure proper operation.
 * @req IMG_ENHANCEMENT_SWITCH: This function is integral to the enhancement 
 * management system, enabling users to toggle enhancement settings and operations 
 * effectively.
 */


void scs_enhancement_switch_cnsau(void)
{
    switch (main_menu_index)
    {
        case ENHANCEMENT_OFF: 
        {
            main_menu_index = ENHANCEMENT_ON;
            break;
        }
        case ENHANCEMENT_ON: 
        {
            main_menu_index = ENHANCEMENT_OFF;
            break;
        }
        default: 
        {
            main_menu_index = ENHANCEMENT_ON;
            break;
        }
    }
    switch (enh_index)
    {
        case ENHANCEMENT_OFF_OPERATION: 
        {
            enh_index = ENHANCEMENT_ON_OPERATION;
            break;
        }
        case ENHANCEMENT_ON_OPERATION: 
        {
            enh_index = ENHANCEMENT_OFF_OPERATION;
            break;
        }
        default: 
        {
            enh_index = ENHANCEMENT_ON_OPERATION;
            break;
        }
    }
}


/**
 * @brief Manages the profile settings and transitions in the main menu.
 * @details This function is called to handle the current menu state based 
 * based on the value of `main_menu_index`. It utilizes a switch-case 
 * structure to define actions for different profile-related menu options,
 * allowing users to navigate between profile management and settings.
 *
 * The specific cases handled for the profile menu are as follows:
 * - **PROFILE_SELECTION**: When the `main_menu_index` is set to 
 *   PROFILE_SELECTION, it clears the screen using `delete_screen()`, 
 *   performs profile status checks with `perform_profile_status()`, and 
 *   transitions to the WHITEBALANCE_OPTION by updating 
 *   `main_menu_index` to WHITEBALANCE_OPTION. It also sets 
 *   `menu_state` to HOMESCREEN, indicating a transition to the home screen.
 * 
 * - **WHITEBALANCE_OPTION**: When the current index is 
 *   WHITEBALANCE_OPTION, no actions are taken. This case serves as a 
 *   placeholder for future implementation related to white balance settings.
 * 
 * - **SHARPNESS_OPTION**: Similar to the previous case, this is also an 
 *   unimplemented placeholder for sharpness settings, allowing for 
 *   potential future functionality.
 *
 * - **default**: If `main_menu_index` does not match any defined cases, 
 *   this default case is executed, which does nothing. It serves to 
 *   handle unexpected values gracefully.
 *
 * This function provides a structured approach to managing profile settings,
 * allowing users to transition between different profile-related options 
 * effectively while ensuring that invalid states do not disrupt the user experience.
 *
 * @dependency Relies on the global variables `main_menu_index` and `menu_state`
 * to determine the current menu state and its transitions. The constants 
 * representing menu states (e.g., `PROFILE_SELECTION`, `WHITEBALANCE_OPTION`, 
 * `SHARPNESS_OPTION`, `HOMESCREEN`) must be defined elsewhere in the code 
 * for proper operation.
 * @req PROFILE_MANAGEMENT: This function is integral to the profile management 
 * system, enabling users to navigate through profile settings and related options.
 */

void scs_profile_css(void)
{
    switch (main_menu_index)
    {
        case PROFILE_SELECTION:
        {
            delete_screen();
            perform_profile_status();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case WHITEBALANCE_OPTION:
        {
            break;
        }

        case SHARPNESS_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

/**
 * @brief Manages the white balance settings and transitions in the main menu.
 * @details This function is called to handle the current menu state based on 
 * the value of `main_menu_index`. It uses a switch-case structure to define 
 * actions for different white balance-related menu options, allowing users to 
 * confirm or cancel white balance settings effectively.
 *
 * The specific cases handled for the white balance menu are as follows:
 * - **WBCONFIRM_OPTION**: When the `main_menu_index` is set to 
 *   WBCONFIRM_OPTION, it clears the screen using `delete_screen()`, 
 *   performs the white balance operation with `perform_white_balance()`, 
 *   and transitions back to the WHITEBALANCE_OPTION by updating 
 *   `main_menu_index` to WHITEBALANCE_OPTION. It also sets 
 *   `menu_state` to HOMESCREEN, indicating a transition to the home screen.
 * 
 * - **WBCANCEL_OPTION**: When the current index is 
 *   WBCANCEL_OPTION, the function clears the screen with 
 *   `delete_screen()`, and similarly transitions back to 
 *   WHITEBALANCE_OPTION by updating `main_menu_index`. The `menu_state` is 
 *   also set to HOMESCREEN.
 * 
 * - **WHITEBALANCE_OPTION**: This case currently does not perform any actions, 
 *   serving as a placeholder for potential future functionality related to 
 *   white balance settings.
 *
 * - **default**: If `main_menu_index` does not match any defined cases, this 
 *   default case is executed, which does nothing. It ensures that unexpected 
 *   values are handled gracefully without disrupting the user experience.
 *
 * This function provides a structured approach to managing white balance 
 * settings, allowing users to confirm or cancel their selections while ensuring 
 * a smooth transition between menu states.
 *
 * @dependency Relies on the global variables `main_menu_index` and `menu_state` 
 * to determine the current menu state and its transitions. The constants 
 * representing menu states (e.g., `WBCONFIRM_OPTION`, `WBCANCEL_OPTION`, 
 * `WHITEBALANCE_OPTION`, `HOMESCREEN`) must be defined elsewhere in the code 
 * for proper operation.
 * @req WHITE_BALANCE_MANAGEMENT: This function is integral to the white balance 
 * management system, enabling users to confirm or cancel white balance settings 
 * effectively.
 */

void scs_wb_css(void)
{
    switch (main_menu_index)
    {
        case WBCONFIRM_OPTION:
        {
            delete_screen();
            perform_white_balance();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case WBCANCEL_OPTION:
        {
            delete_screen();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case WHITEBALANCE_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}


/**
 * @brief Manages the sharpness settings and transitions in the main menu.
 * @details This function is invoked to handle the current menu state based 
 * on the value of `main_menu_index`. It utilizes a switch-case structure 
 * to define actions for different sharpness-related menu options, enabling 
 * users to adjust sharpness levels effectively.
 *
 * The specific cases handled for the sharpness menu are as follows:
 * - **SHARPNESS_LEVEL**: When the `main_menu_index` is set to 
 *   SHARPNESS_LEVEL, it clears the screen using `delete_screen()`, 
 *   performs the sharpness adjustment with `perform_sharpness_level()`, 
 *   and transitions back to the WHITEBALANCE_OPTION by updating 
 *   `main_menu_index` to WHITEBALANCE_OPTION. It also sets 
 *   `menu_state` to HOMESCREEN, indicating a transition to the home screen.
 *
 * - **SHARPNESS_OPTION**: When the current index is 
 *   SHARPNESS_OPTION, this case currently does not perform any actions, 
 *   serving as a placeholder for potential future functionality related to 
 *   sharpness settings.
 *
 * - **default**: If `main_menu_index` does not match any defined cases, 
 *   this default case is executed, which does nothing. It ensures that 
 *   unexpected values are handled gracefully without disrupting the user experience.
 *
 * This function provides a structured approach to managing sharpness settings, 
 * allowing users to adjust sharpness levels and smoothly transition between 
 * menu states.
 *
 * @dependency Relies on the global variables `main_menu_index` and `menu_state` 
 * to determine the current menu state and its transitions. The constants 
 * representing menu states (e.g., `SHARPNESS_LEVEL`, `SHARPNESS_OPTION`, 
 * `WHITEBALANCE_OPTION`, `HOMESCREEN`) must be defined elsewhere in the code 
 * for proper operation.
 * @req SHARPNESS_MANAGEMENT: This function is integral to the sharpness 
 * management system, enabling users to adjust sharpness settings effectively.
 */

void scs_sharpness_css(void)
{
    switch (main_menu_index)
    {
        case SHARPNESS_LEVEL:
        {
            delete_screen();
            perform_sharpness_level();
            main_menu_index = WHITEBALANCE_OPTION;
            menu_state = HOMESCREEN;
            break;
        }

        case SHARPNESS_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

/**
 * @brief Manages the enhancement mode settings and transitions in the main menu.
 * @details This function is called to handle the current menu state based on 
 * the value of `main_menu_index` and `enh_index`. It uses a switch-case 
 * structure to define actions for different enhancement-related menu options, 
 * enabling users to toggle between enhancement modes effectively.
 *
 * The specific cases handled for the enhancement menu are as follows:
 * - **ENHANCEMENT_SELECTION**: When the `main_menu_index` is set to 
 *   ENHANCEMENT_SELECTION, the function checks the value of `enh_index`. 
 *   If `enh_index` is set to ENHANCEMENT_ON_OPERATION, it updates 
 *   `main_menu_index` to ENHANCEMENT_ON. Otherwise, it sets 
 *   `main_menu_index` to ENHANCEMENT_OFF. It also sets 
 *   `menu_state` to SUBMENU_ENHANCEMENT_SWITCH, indicating a transition 
 *   to the submenu for enhancement settings.
 *
 * - **ENHANCEMENT_OPTION**: When the current index is 
 *   ENHANCEMENT_OPTION, this case currently does not perform any actions, 
 *   serving as a placeholder for potential future functionality related to 
 *   enhancement options.
 *
 * - **default**: If `main_menu_index` does not match any defined cases, 
 *   this default case is executed, which does nothing. This ensures that 
 *   unexpected values are handled gracefully without disrupting the user experience.
 *
 * This function provides a structured approach to managing enhancement mode 
 * settings, allowing users to toggle between enhancement states and navigate 
 * through the menu effectively.
 *
 * @dependency Relies on the global variables `main_menu_index` and `enh_index` 
 * to determine the current menu state and its transitions. The constants 
 * representing menu states (e.g., `ENHANCEMENT_SELECTION`, `ENHANCEMENT_ON`, 
 * `ENHANCEMENT_OFF`, `ENHANCEMENT_OPTION`, `SUBMENU_ENHANCEMENT_SWITCH`) must 
 * be defined elsewhere in the code for proper operation.
 * @req ENHANCEMENT_MODE_MANAGEMENT: This function is integral to the enhancement 
 * mode management system, enabling users to select and toggle enhancement modes 
 * effectively.
 */

void scs_enhancement_mode_css(void)
{
    switch (main_menu_index)
    {
        case ENHANCEMENT_SELECTION:
        {
            if (enh_index == ENHANCEMENT_ON_OPERATION)
            {
                main_menu_index = ENHANCEMENT_ON;
            }
            else
            {
                main_menu_index = ENHANCEMENT_OFF;
            }
            menu_state = SUBMENU_ENHANCEMENT_SWITCH;
            break;
        }

        case ENHANCEMENT_OPTION:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

