/* USER CODE BEGIN Header */
/** 
 * @file    display_tft_support.h
 * @brief   This file defines the enum `TFTMenuStatus` is used to represent different states of the TFT menu,
 *          allowing for easier management of the menu's current status and navigation between different screens & function declarations of TFT menu.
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef DISPLAY_TFT_SUPPORT_H__
#define DISPLAY_TFT_SUPPORT_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* USER CODE BEGIN Includes */
/** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */
 
 /** 
 * @defgroup tft_monitor_menu_functionality TFT menu handlers
 * This group manages various tft_monitor_menu_functionality.
 * 
 * The primary functions within this group handle various Button press functionalities given below: 
 * The key functions in this group include:
 *  - `ENUM: TFTMenuStatus `:- This controls the state of navigation regarding the different parameters shown in 3.2 inch TFT on camera ccu.
 *  - `DrawFactoryResetStatus_TFT()`:- This function updates the TFT display based on the current state of the factory reset operation.
 *  - `write_profile_string_on_tft()`:- This function updates the display to show the current profile based on the value of `profIndex`.
 *  - `draw_round_rectangle_tft()`:- This function uses a switch statement to determine which round rectangle to highlight based on the given index.
 *  - `write_surgical_mode_tft()`:- This function configures the display properties for rendering the surgical mode label.
 *  - `write_enhancement_tft()`:- This function configures the display properties for rendering the enhancement label. 
 *  - `draw_saturation_status_tft()`:- This function configures the display properties for rendering the current saturation level label.
 *  - `write_sharpness_tft()`:- This function configures the display properties for rendering the sharpness label.
 *  - `write_zoom_tft()`:- This function configures the display properties for rendering the zoom label.
 *  - `draw_zoom_status_tft()`:-This function configures the display settings for showing the current zoom level.
 *  - `write_sharpness_level_on_tft()`:- This function configures the display properties for rendering the current sharpness level label.
 *  - `update_tft()`:- This function handles the rendering of various elements on the TFT display according to the value of `tftStat`, which indicates the current screen or submenu state.
 *  - `write_exit_menu_tft()`:- This function configures the display properties for rendering the exit menu label.
 *  - `menu_switch_functionality()`:- This function increments the current menu state (`tftStat`) each time it is called.
 *  - `back_switch_functionality()`:- This function sets the menu state (`tftStat`) to the home screen state (`TFT_HOMESCREEN`),effectively resetting the TFT menu navigation.
 *  - `increment_switch_functionality()`:- This function handles the incrementing of various indices corresponding to the currently active submenu on the TFT display.
 *  - `decrement_switch_functionality()`:- This function manages the decrementing of various indices associated with the currently active submenu on the TFT display.
 *  - `wb_switch_functionality()`:- This function is triggered when the white balance switch is activated on camera ccu.
 *  - `frznotfrz_switch_functionality()`:- This function is called when the freeze/non-freeze switch is activated.
 *  - `enhancement_switch_functionality()`:- This function manages the toggling of the enhancement mode by switching between the ON and OFF states.
 *  - `draw_ls_brightness_tft()`:- This function sets up the display properties for showing the current LED brightness level.
 *  - `write_auto_balance_tft()`:- This function configures the display properties for rendering the white balance label.
 *  - `write_auto_balance_process_tft()`:- This function configures the display properties for indicating that the white balance (WB) adjustment is currently in process.
 *  - `write_auto_balance_wb_okay_tft()`:- This function configures the display properties to indicate that the white balance (WB) adjustment has been successfully completed.
 *  - `write_auto_balance_wb_ng_tft()`:- This function is responsible for indicating that the white balance (WB) adjustment has not been successful.
 *  - `Factory_Reset_Confirm_Screen()`:- This function presents a confirmation prompt to the user, allowing them to either proceed with the factory reset or cancel it.
 *  - `Factory_Reset_Screen()`:- This function presents a confirmation prompt to the user,  allowing them to either proceed with the factory reset or cancel it.
 *  - `Clear_Screen()`:- This function sets the entire screen to a black background,effectively clearing any previous content displayed on the screen.
 *  - `WriteFactory_Reset_TFT()`:- This function configures the display properties for rendering the factory reset label.
 * @{
 */ 
 
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

typedef enum {
    TFT_HOMESCREEN = 0,
    TFT_SUBMENU_PROFILE,
    TFT_SUBMENU_SATURATION,
    TFT_SUBMENU_ZOOM,
    TFT_SUBMENU_ENHANCEMENT,
    TFT_SUBMENU_SHARPNESS,
    TFT_SUBMENU_FACTORY_RESET,
    TFT_EXIT_MENU
} TFTMenuStatus;

extern TFTMenuStatus tft_state;

/* USER CODE BEGIN Prototypes */
void draw_factory_reset_status_tft(void);
void write_profile_string_on_tft(void);
void write_enhmode_on_tft(void);
void draw_round_rectangle_tft(const uint8_t index);
void write_surgical_mode_tft(void);
void write_saturation_level_tft(void);
void write_enhancement_tft(void);
void draw_saturation_status_tft(void);
void write_sharpness_tft(void);
void write_zoom_tft(void);
void draw_zoom_status_tft(void);
void write_sharpness_level_on_tft(void);
static inline void update_tft(void);
static inline void write_exit_menu_tft(void);
void menu_switch_functionality(void);
void back_switch_functionality(void);
void increment_switch_functionality(void);
void decrement_switch_functionality(void);
void wb_switch_functionality(void);
void frznotfrz_switch_functionality(void);
void enhancement_switch_functionality(void);
void draw_ls_brightness_tft(void);
void write_auto_balance_tft(void);
void write_auto_balance_process_tft(void);
void write_auto_balance_wb_okay_tft(void);
void write_auto_balance_wb_ng_tft(void);
void factory_reset_confirm_screen(void); 
void factory_reset_screen(void); 
void clear_screen(void); 
void write_factory_reset_tft(void);
/////////////added 24.10.2024 /////////////////
void sct_submenu_saturation_isf(void);
void sct_submenu_saturation_dsf(void);
void sct_submenu_profile_isf(void);
void sct_submenu_zoom_isf(void);
void sct_submenu_enhancement_isf(void);
void sct_submenu_sharpness_isf(void);
////////////////////////////////////////////////
void draw_saturation_status_low(void);
void draw_saturation_status_high(void);


/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* DISPLAY_TFT_SUPPORT_H__ */
