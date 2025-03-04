/* USER CODE BEGIN Header */
/** 
 * @file    Button_handler.h
 * @brief   Defines the low-level driver functions for the GPIOs for button detection from camera head & ccu. 
 *          Functions handle initialization, through GPIO pins.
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


/** 
 * @ingroup Physical Physical Layer 
 * @addtogroup input Physical Layer
 * @{
 */
#ifndef BUTTON_HANDLER_H__
#define BUTTON_HANDLER_H__

/** 
 * @defgroup STM32 low level input GPIO Controller
 * This group manages the functionality of the input GPIO Controller,
 * enabling input processing for the user interface.
 * 
 * The primary functions within this group handle the initialization and 
 * retrieval of inputs from the GPIO controller. These functions are responsible for:
 *  - Obtaining the input in case a button press event from camera head & ccu.
 *
 * The group ensures accurate detection of inputs from camera head & ccu and command retrieval,
 * allowing for effective interaction within the graphical user interface. 
 * It also manages communication with the GPIO pins, 
 * ensuring reliable data exchange for button press events.
 *
 * The key functions in this group include:
 *  - `camera_menu_button_handler()`: Handles the 'MENU' button input on the camera head.
 *  - `camera_select_button_handler()`:Handles the 'SELECT' button input on the camera head.
 *  - `camera_arrow_down_button_handler()`: Handles the 'ARROW DOWN' button input on the camera head.
 *  - `camera_arrow_up_button_handler()`:Handles input from the 'ARROW UP' button on the camera head.
 *  - `device_arrow_up_button_handler()`: Handles the 'ARROW UP' button input on the camera CCU.
 *  - `device_menu_button_handler()`:Handles input from the 'MENU' button on the camera CCU device.
 *  - `device_arrow_down_button_handler()`: Handles input from the 'ARROW DOWN' button on the camera CCU device.
 *  - `device_awb_button_handler()`:Handles input from the 'AWB' button on the camera CCU device.
 *  - `device_rec_button_handler()`: Handles input from the 'REC' button on the camera CCU device.
 *  - `device_enh_button_handler()`:Handles input from the 'ENH' button on the camera CCU device.
 *
 * @{
 */
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */


#endif
/** @} */ // end of input
/** @} */ // end of Physical
