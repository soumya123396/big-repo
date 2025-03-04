/* USER CODE BEGIN Header */
/** 
 * @file    display.h
 * @brief   Defines functions for managing the display, including initialization, updates, 
 *          and rendering various screen types.Initialize the array for initialize the array for  Arial_round_16x24,arial_italic,UnivlabsLogo,_SmallFont,arial_bold,GroteskBold32x64 font. 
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
#ifndef DISPLAY_H__
#define DISPLAY_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Includes */

/** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */

/** 
 * @defgroup display_screen Screens / Views
 * This group manages various display screens and their functionalities.
 * 
 * The primary functions within this group handle displaying different views on the screen, 
 * such as the welcome screen,initialization & home screen. 
 * These functions are responsible for:
 *  - Rendering the UnivLabs logo and software version,
 *  - after HAL_Delay & it displays the Initialization screen,
 *  - after HAL_Delay and camera system status on the main screen.
 *
 * The group also manages the initialization of the display and updates to the current screen
 * based on user interaction or system events. It includes utility functions like setting
 * and retrieving the current screen, printing camera mode with saturation,zoom,sharpness levels.
 *
 * @{
 */
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void init_display(void);
void draw_home_screen(void);
void initialization_screen(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*DISPLAY_H__ */

