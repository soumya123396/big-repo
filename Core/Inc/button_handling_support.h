/* USER CODE BEGIN Header */
/** 
 * @file    button_handling_support.h
 * @brief   This file defines the functions active upon short & long press of buttons on camera head & ccu.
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
#ifndef BUTTON_SUPPORT_H__
#define BUTTON_SUPPORT_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Includes */
#include "stdbool.h"
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */
 
/** 
 * @defgroup button_press_functionality   Button press functionality from camera head & ccu
 * This group manages various Button press functionalities.
 * 
 * The primary functions within this group handle various Button press functionalities given below: 
 * The key functions in this group include:
 *  - `Front_ButtonSortPressFunctionality()`: gets active on the 'MENU' short button press input from the camera head.
 *  - `Front_ButtonLongPressFunctionality()`: gets active on the 'MENU' long button press input from the camera head.
 *  - `Left_ButtonSortPressFunctionality()`: gets active on the 'SELECT' short button press input from the camera head.
 *  - `Right_ButtonSortPressFunctionality()`:gets active on the 'ARROW DOWN' short button press input from the camera head.
 *  - `Back_ButtonSortPressFunctionality()`:gets active on the 'ARROW UP' short button press input from the camera head. 
 *  - `SW1_SortPressFunctionality()`:gets active on the 'ARROW UP' short button press input on the camera CCU.
 *  - `SW2_SortPressFunctionality()`:gets active on the 'MENU' short button press input on the camera CCU.
 *  - `SW3_SortPressFunctionality()`:gets active on the 'ARROW DOWN' short button press input on the camera CCU.
 *  - `SW4_SortPressFunctionality()`:gets active on the 'AWB' short button press input on the camera CCU device.
 *  - `SW5_SortPressFunctionality()`:gets active on the 'REC' short button press input on the camera CCU device.
 *  - `SW5_LongPressFunctionality()`:gets active on the 'REC' long button press input on the camera CCU device.
 *  - `SW6_SortPressFunctionality()`:gets active on the 'ENH' short button press input on the camera CCU device.
 *
 * The group ensures accurate detection of inputs from camera head & ccu and command retrieval,
 * allowing for effective interaction within the graphical user interface. 
 * It also manages communication with the GPIO pins, 
 * ensuring reliable data exchange for button press events.
 * @{
 */ 
/* USER CODE END Private defines */


/* USER CODE BEGIN Prototypes */

void front_button_sort_press_functionality(void);
void front_button_long_press_functionality(void);
void left_button_sort_press_functionality(void);
void right_button_sort_press_functionality(void);
void back_button_sort_press_functionality(void);
void sw1_sort_press_functionality(void);
void sw2_sort_press_functionality(void);
void sw3_sort_press_functionality(void);
void sw4_sort_press_functionality(void);
void sw5_sort_press_functionality(void);
void sw5_long_press_functionality(void);
void sw6_sort_press_functionality(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*BUTTON_SUPPORT_H__ */

