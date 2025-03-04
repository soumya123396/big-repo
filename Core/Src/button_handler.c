/* USER CODE BEGIN Header */
/** 
 * @file    Button_handler.c
 * @brief   This file contains the low-level driver functions for the button
 *          handlers for camera head & CCU for controlling the commands given
 *          to be given to camera FPGA. These functions interface directly with the
 *          GPIO pins conncted with GPIO pins.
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


/** @ingroup Physical 
  * @addtogroup input Physical Layer
  * @{
  */

#include "button_handler.h"
#include "app_file.h"
#include "usart.h"
#include "app_file.h"
#include "button_handling_support.h"
#include "camera_menu_support.h"

/* LDRA_EXCLUDE 440 S
   <justification start>
   MISRA 440 S violation is justified here as the cast from integral type to pointer is required for accessing hardware-specific timer registers.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
static GPIO_TypeDef* port_f = GPIOF;

/* LDRA_EXCLUDE 440 S
   <justification start>
   MISRA 440 S violation is justified here as the cast from integral type to pointer is required for accessing hardware-specific timer registers.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
static GPIO_TypeDef* port_c = GPIOC;

/* LDRA_EXCLUDE 440 S
   <justification start>
   MISRA 440 S violation is justified here as the cast from integral type to pointer is required for accessing hardware-specific timer registers.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
static GPIO_TypeDef* port_e = GPIOE;

/* LDRA_EXCLUDE 440 S
   <justification start>
   MISRA 440 S violation is justified here as the cast from integral type to pointer is required for accessing hardware-specific timer registers.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
static GPIO_TypeDef* port_b = GPIOB;

static const uint32_t button_counter_value_260 = 260U;
static const uint8_t button_counter_value_6 = 6U;
static const uint32_t button_counter_value_250 = 250U;
static const uint8_t button_counter_value_0 = 0U;
static const uint8_t button_counter_value_3 = 3U;

static const uint32_t hal_delay_time_ms_5 = 5U;
static const uint32_t hal_delay_time_ms_10 = 10U;
static const uint32_t gpio_pin_low = 0U;


 /**
 * @brief Handles the 'MENU' button input on the camera head.
 * @details This function detects the press events of the 'MENU' button on the camera head. 
 * It differentiates between short and long presses and applies a debouncing algorithm to avoid false triggers. 
 * Based on the detected press type, it calls the following application layer functions:
 * 1. `Front_ButtonShortPressFunctionality`: Invoked for a short press of the button.
 * 2. `Front_ButtonLongPressFunctionality`: Invoked for a long press of the button.
 * @dependency Relies on `Front_ButtonShortPressFunctionality` and `Front_ButtonLongPressFunctionality`.
 * @req CH_CTRLKYS_LPM_SW: Upon a long press of the 'M' button on camera head,the HMI software shall initiate 
 * -                       automated white balance adjustment as per specific lighting conditions encountered 
 * -                       during various surgical procedures.
 * -    UI_MENUSTNGS_DSPLY_SW: The Image Processing Software inside the "Image Control Board" of camera control unit 
 * -    shall be able to change & display the settings of camera to Digital Display monitor in response to commands given by the User 
 * -    through embedded software. 
 * -    UI_ADJST_WB_SW:The software shall provide means to change the level of this parameter. It will extract the tell back of success or failure of this command. 
 *       
 **/
static inline void camera_menu_button_handler(void)
{
    static uint16_t camera_menu_buttoncounter = button_counter_value_0; /* counter for camera menu button to calculate the short & long press */

    if (Button_flag == CAMERA_MENU_BUTTON)
    {
        /* LDRA_EXCLUDE 28 D
           <justification start>
           The loop monitors the button state and terminates when the user releases the button, as the GPIO pin state changes upon touch release.
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */
        do
        {
            HAL_Delay(hal_delay_time_ms_10);
            camera_menu_buttoncounter++;

            if (camera_menu_buttoncounter > button_counter_value_260)
            {
                break;
            }
        } 
        while (LL_GPIO_IsInputPinSet(port_f, (uint32_t)LL_GPIO_PIN_7) != gpio_pin_low);
    }

    if ((camera_menu_buttoncounter > button_counter_value_6) &&
        (camera_menu_buttoncounter < button_counter_value_250))
    {
        front_button_sort_press_functionality();
    }
    else
    {
        if (menu_state == HOMESCREEN)
        {
            if (camera_menu_buttoncounter > button_counter_value_250)
            {
                front_button_long_press_functionality();
            }
        }
    }

    camera_menu_buttoncounter = button_counter_value_0;

    return;
}

/**
 * @brief Handles the 'SELECT' button input on the camera head.
 * @details This function detects press events for the 'SELECT' button on the camera head. 
 * It distinguishes between short and long presses, applying a debouncing algorithm to prevent false triggers. 
 * Based on the detected press type, it calls the following application layer function:
 * 1. `Left_ButtonShortPressFunctionality`: Activated for a short press of the button.
 * @dependency Relies on `Left_ButtonShortPressFunctionality`.
 * @req CH_CTRLKYS_SPS_SW: Upon a short press of the 'S' button on camera head,the HMI software shall select 
 * -                       & apply the parameters shown on display of the camera menu overlay on the display screen.
 **/


static inline void camera_select_button_handler(void)
{
    static uint16_t camera_select_buttoncounter =
        button_counter_value_0; /* counter for camera select button to calculate the short & long press */
    if (Button_flag == CAMERA_SELECT_BUTTON)
    {
        /* LDRA_EXCLUDE 28 D
           <justification start>
           The loop monitors the button state and terminates when the user releases the button, as the GPIO pin state changes upon touch release.
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            camera_select_buttoncounter++;
            if (camera_select_buttoncounter > button_counter_value_260)
            {
                break;
            }
        }
        while ((LL_GPIO_IsInputPinSet(port_c, (uint32_t)LL_GPIO_PIN_13)) != gpio_pin_low);

    }
    if ((camera_select_buttoncounter > button_counter_value_6)
            && (camera_select_buttoncounter < button_counter_value_250))
    {
        left_button_sort_press_functionality();

    }
    else
    {
        if (camera_select_buttoncounter > button_counter_value_250)
        {
            // No action required & can be considered for future upgrade
        }
    }
    camera_select_buttoncounter = button_counter_value_0;
    return;
}


/**
 * @brief Handles the 'ARROW DOWN' button input on the camera head.
 * @details This function detects press events for the 'ARROW DOWN' button on the camera head. 
 * It distinguishes between short and long presses, using a debouncing algorithm to avoid false triggers. 
 * Based on the type of press detected, it calls the following application layer function:
 * 1. `Right_ButtonShortPressFunctionality`: Activated for a short press of the button.
 * @dependency Relies on `Right_ButtonShortPressFunctionality`.
 * @req CH_CTRLKYS_DOWN_SW: Upon a short press of the 'Arrow down' button on camera head,the HMI software shall scroll down the display of the camera menu overlay parameter on the display screen.
 *-     CH_CTRL_FTRS_SW:Surgeons will be able to manually control navigate from the camera head for the selection of following :
 *-     1)white balance
 *-     2)profile selection, 
 *-     3)zoom, 
 *-     4)enhancement, 
 *-     5)saturation
 *-     6)sharpness
 *
 **/

static inline void camera_arrow_down_button_handler(void)
{
    static uint16_t camera_arrow_down_buttoncounter =
        button_counter_value_0; /* counter for camera arrow down button to calculate the short & long press */
    if (Button_flag == CAMERA_ARROW_DOWN_BUTTON)
    {
        /* LDRA_EXCLUDE 28 D
           <justification start>
           The loop monitors the button state and terminates when the user releases the button, as the GPIO pin state changes upon touch release.
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            camera_arrow_down_buttoncounter++;
            if (camera_arrow_down_buttoncounter > button_counter_value_260)
            {
                break;
            }
        }
        while ((LL_GPIO_IsInputPinSet(port_f, (uint32_t)LL_GPIO_PIN_2)) != gpio_pin_low);

    }

    if ((camera_arrow_down_buttoncounter > button_counter_value_3)
            && (camera_arrow_down_buttoncounter < button_counter_value_250))
    {

        right_button_sort_press_functionality();

    }
    else
    {
        if (camera_arrow_down_buttoncounter > button_counter_value_250)
        {
            // No action required & can be considered for future upgrade
        }
    }
    camera_arrow_down_buttoncounter = button_counter_value_0;
    return;
}



/**
 * @brief Handles input from the 'ARROW UP' button on the camera head.
 * @details This function detects press events from the 'ARROW UP' button on the camera head. 
 * It distinguishes between short and long presses and uses a debouncing algorithm to prevent false input detection. 
 * Based on the type of press, it triggers the following application layer function:
 * 1. `Back_ButtonSortPressFunctionality`: Activated for a short press of the button.
 * @dependency Relies on the `Back_ButtonSortPressFunctionality` function.
 * @req CH_CTRLKYS_UP_SW: Upon a short press of the 'Arrow up' button on camera head,the HMI software shall scroll up the display of the camera menu overlay parameter on the display screen.
 *-     CH_CTRL_FTRS_SW:Surgeons will be able to manually control navigate from the camera head for the selection of following :
 *-     1)white balance
 *-     2)profile selection, 
 *-     3)zoom, 
 *-     4)enhancement, 
 *-     5)saturation
 *-     6)sharpness
 *-
 **/



static inline void camera_arrow_up_button_handler(void)
{
    static uint16_t camera_arrow_up_buttoncounter =
        button_counter_value_0; /* counter for camera arrow up button to calculate the short & long press */
    if (Button_flag == CAMERA_ARROW_UP_BUTTON)
    {
        /* LDRA_EXCLUDE 28 D
           <justification start>
           The loop monitors the button state and terminates when the user releases the button, as the GPIO pin state changes upon touch release.
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            camera_arrow_up_buttoncounter++;
            if (camera_arrow_up_buttoncounter > button_counter_value_260)
            {
                break;
            }
        }
        while ((LL_GPIO_IsInputPinSet(port_e, (uint32_t)LL_GPIO_PIN_3)) != gpio_pin_low);

    }

    if ((camera_arrow_up_buttoncounter > button_counter_value_3)
            && (camera_arrow_up_buttoncounter < button_counter_value_250))
    {

        back_button_sort_press_functionality();

    }
    else
    {
        if (camera_arrow_up_buttoncounter > button_counter_value_250)
        {
            // No action required & can be considered for future upgrade
        }
    }
    
    camera_arrow_up_buttoncounter = button_counter_value_0;
    return;
}

/**
 * @brief Handles the 'ARROW UP' button input on the camera CCU.
 * @details This function processes interrupts generated by pressing the 'ARROW UP' button on the camera CCU. 
 * It differentiates between short and long presses and employs a debouncing algorithm to avoid false input detections. 
 * Depending on the type of press, it invokes the following application layer function:
 * 1. `SW1_ShortPressFunctionality`: Activated for short presses of the button.
 * @dependency Relies on the `SW1_ShortPressFunctionality` function.
 * @req DEV_ARROW_UP_SW: This button handler shall provide means to change the increase level of parameter selected. It will extract the tell back of success or failure of this command.
 **/


static inline void device_arrow_up_button_handler(void)
{
    static uint16_t device_arrow_up_buttoncounter =
        button_counter_value_0; /* counter for device arrow up button to calculate the short & long press */
    if (Button_flag == DEVICE_ARROW_UP_BUTTON)
    {
        sw1_sort_press_functionality();
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            device_arrow_up_buttoncounter++;

        }
        while ((LL_GPIO_IsInputPinSet(port_c, (uint32_t)LL_GPIO_PIN_4)) == gpio_pin_low );

    }

    if ((device_arrow_up_buttoncounter > button_counter_value_3)
            && (device_arrow_up_buttoncounter < button_counter_value_250))
    {
        // No action required & can be considered for future upgrade
    }
    else
    {
        if (device_arrow_up_buttoncounter > button_counter_value_250)
        {
            // No action required & can be considered for future upgrade
        }
    }
    device_arrow_up_buttoncounter = button_counter_value_0;
    return;
}



/**
 * @brief Handles input from the 'MENU' button on the camera CCU device.
 * @details This function detects interrupts from pressing the 'MENU' button on the camera CCU. 
 * It distinguishes between short and long presses and uses a debouncing algorithm to prevent false input detections. 
 * Depending on the press duration, it triggers the following application layer functions:
 * 1. `SW2_ShortPressFunctionality`: Activated for short presses of the button.
 * 2. `SW2_LongPressFunctionality`: Activated for long presses of the button.
 * @dependency Relies on the `SW2_ShortPressFunctionality` and `SW2_LongPressFunctionality` functions.
 * @req UI_MENUSTNGS_DSPLY_SW: The Image Processing Software inside the "Image Control Board" of camera control unit 
 * -    shall be able to change & display the settings of camera to Digital Display monitor in response to commands given by the User 
 * -    through embedded software.
 **/



static inline void device_menu_button_handler(void)
{
    static uint16_t device_menu_buttoncounter =
        button_counter_value_0; /* counter for device menu button to calculate the short & long press */
    if (Button_flag == DEVICE_MENU_BUTTON)
    {
        sw2_sort_press_functionality();
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            device_menu_buttoncounter++;
        }
        while ((LL_GPIO_IsInputPinSet(port_c, (uint32_t)LL_GPIO_PIN_5))  == gpio_pin_low );
    }

    if ((device_menu_buttoncounter > button_counter_value_3)
            && (device_menu_buttoncounter < button_counter_value_250))
    {
        // No action required & can be considered for future upgrade
    }
    else
    {
        if (device_menu_buttoncounter > button_counter_value_250)
        {
            //Do Nothing.......
        }
    }
    device_menu_buttoncounter = button_counter_value_0;
    return;
}



/**
 * @brief Handles input from the 'ARROW DOWN' button on the camera CCU device.
 * @details This function processes interrupts generated by pressing the 'ARROW DOWN' button on the camera CCU. 
 * It distinguishes between short and long presses and applies a debouncing algorithm to avoid false input detections. 
 * Based on the press type, it invokes the following application layer functions:
 * 1. `SW3_ShortPressFunctionality`: Activated for short presses of the button.
 * 2. `SW3_LongPressFunctionality`: Activated for long presses of the button.
 * @dependency Relies on the `SW3_ShortPressFunctionality` and `SW3_LongPressFunctionality` functions.
 * @req  DEV_ARROW_DOWN_SW: This button handler shall provide means to change the decrease level of parameter selected. It will extract the tell back of success or failure of this command.
 **/



static inline void device_arrow_down_button_handler(void)
{
    static uint16_t device_arrow_down_buttoncounter =
        button_counter_value_0; /* counter for device arrow down button to calculate the short & long press */
    if (Button_flag == DEVICE_ARROW_DOWN_BUTTON)
    {
        sw3_sort_press_functionality();
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            device_arrow_down_buttoncounter++;
        }
        while ((LL_GPIO_IsInputPinSet(port_b, (uint32_t)LL_GPIO_PIN_0))  == gpio_pin_low );

    }

    if ((device_arrow_down_buttoncounter > button_counter_value_3)
            && (device_arrow_down_buttoncounter < button_counter_value_250))
    {
        // No action required & can be considered for future upgrade
    }
    else
    {
        if (device_arrow_down_buttoncounter > button_counter_value_250)
        {
            //Do Nothing.......
        }
    }
    device_arrow_down_buttoncounter = button_counter_value_0;
    return;
}



/**
 * @brief Handles input from the 'AWB' button on the camera CCU device.
 * @details This function detects interrupts from pressing the 'AWB' button on the camera CCU. 
 * It differentiates between short and long presses and uses a debouncing algorithm to prevent false input detections. 
 * Based on the press duration, it activates the following application layer functions:
 * 1. `SW4_ShortPressFunctionality`: Triggered for short presses of the button.
 * 2. `SW4_LongPressFunctionality`: Triggered for long presses of the button.
 * @dependency Relies on the `SW4_ShortPressFunctionality` and `SW4_LongPressFunctionality` functions.
 * @req DEV_AWB_SW: This button handler shall provide means to apply white balance parameter selected on SHORT PRESS of BUTTON. 
 * -    It will extract the tell back of success or failure of this command.
 **/


static inline void device_awb_button_handler(void)
{
    static uint16_t device_awb_buttoncounter =
        button_counter_value_0; /* counter for device awb button to calculate the short & long press */

    if (Button_flag == DEVICE_AWB_BUTTON)
    {
        do
        {
            HAL_Delay(hal_delay_time_ms_10);
            device_awb_buttoncounter++;
        }
        while ( (LL_GPIO_IsInputPinSet(port_b, (uint32_t)LL_GPIO_PIN_1))  == gpio_pin_low );

    }

    if ((device_awb_buttoncounter > button_counter_value_6)
            && (device_awb_buttoncounter < button_counter_value_250))
    {
        sw4_sort_press_functionality();

    }
    else
    {
        if (device_awb_buttoncounter > button_counter_value_250)
        {
            //Do Nothing..............
        }

    }
    device_awb_buttoncounter = button_counter_value_0;
    return;
}


/**
 * @brief Handles input from the 'REC' button on the camera CCU device.
 * @details This function processes interrupts from pressing the 'REC' button on the camera CCU. 
 * It distinguishes between short and long presses and applies a debouncing algorithm to prevent false input detections. 
 * Based on the type of press, it triggers the following application layer functions:
 * 1. `SW5_ShortPressFunctionality`: Activated for short presses of the button.
 * 2. `SW5_LongPressFunctionality`: Activated for long presses of the button.
 * @dependency Relies on the `SW5_ShortPressFunctionality` and `SW5_LongPressFunctionality` functions.
 * @req DEV_REC_SW: This button handler shall provide means to apply "screen freeze/unfreeze" function on SHORT Press of button on camera head & menu reset on "HOMESCREEN" on LONG Press of button. 
 *      -It will extract the tell back of success or failure of this command.
 **/

static inline void device_rec_button_handler(void)
{
    static uint16_t device_rec_buttoncounter =
        button_counter_value_0; /* counter for device rec button to calculate the short & long press */
    if (Button_flag == DEVICE_REC_BUTTON)
    {
        /* LDRA_EXCLUDE 28 D
           <justification start>
           The loop monitors the button state and terminates when the user releases the button, as the GPIO pin state changes upon touch release.
           <justification end>
           Author: Neeraj Gupta
           Reviewer: Gurpreet Kohli
        */
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            device_rec_buttoncounter++;
            if (device_rec_buttoncounter > button_counter_value_260)
            {
                break;
            }
        }
        while ( (LL_GPIO_IsInputPinSet(port_f, (uint32_t)LL_GPIO_PIN_11))  == gpio_pin_low );

    }

    if ((device_rec_buttoncounter > button_counter_value_3)
            && (device_rec_buttoncounter < button_counter_value_250))
    {
        sw5_sort_press_functionality();

    }
    else
    {
        if (device_rec_buttoncounter > button_counter_value_250)
        {
            sw5_long_press_functionality();
        }

    }
    device_rec_buttoncounter = button_counter_value_0;
    return;
}


/**
 * @brief Handles input from the 'ENH' button on the camera CCU device.
 * @details This function processes interrupts from pressing the 'ENH' button on the camera CCU. 
 * It differentiates between short and long presses and applies a debouncing algorithm to prevent false input detections. 
 * Based on the press duration, it triggers the following application layer functions:
 * 1. `SW6_ShortPressFunctionality`: Activated for short presses of the button.
 * 2. `SW6_LongPressFunctionality`: Activated for long presses of the button.
 * @dependency Relies on the `SW6_ShortPressFunctionality` and `SW6_LongPressFunctionality` functions.
 * @req DEV_ENH_SW: This button handler shall provide means to apply ENHANCEMENT parameter selected on SHORT PRESS of BUTTON. 
 * -    It will extract the tell back of success or failure of this command.
 **/

static inline void device_enh_button_handler(void)
{
    static uint16_t device_enh_buttoncounter =
        button_counter_value_0; /* counter for device enh button to calculate the short & long press */

    if (Button_flag == DEVICE_ENH_BUTTON)
    {
        do
        {
            HAL_Delay(hal_delay_time_ms_5);
            device_enh_buttoncounter++;
        }
        while ( (LL_GPIO_IsInputPinSet(port_f, (uint32_t)LL_GPIO_PIN_12))  == gpio_pin_low );

    }

    if ((device_enh_buttoncounter > button_counter_value_3)
            && (device_enh_buttoncounter < button_counter_value_250))
    {
        sw6_sort_press_functionality();

    }
    else
    {
        if (device_enh_buttoncounter > button_counter_value_250)
        {
            //Do Nothing..............
        }

    }
    device_enh_buttoncounter = button_counter_value_0;
    return;
}


 /**
 * @brief Manages input from all buttons on the camera head and camera CCU device.
 * @details This function directs the handling of interrupts from various buttons on both the camera head and the camera CCU. 
 * It invokes the following application layer functions based on the button pressed:
 * 1. `camera_menu_button_handler`: Handles interrupts from the 'MENU' button on the camera head, distinguishing between short and long presses.
 * 2. `camera_select_button_handler`: Handles interrupts from the 'SELECT' button on the camera head, distinguishing between short and long presses.
 * 3. `camera_arrow_down_button_handler`: Handles interrupts from the 'ARROW DOWN' button on the camera head, distinguishing between short and long presses.
 * 4. `camera_arrow_up_button_handler`: Handles interrupts from the 'ARROW UP' button on the camera head, distinguishing between short and long presses.
 * 5. `device_arrow_up_button_handler`: Handles interrupts from the 'ARROW UP' button on the camera CCU, processing short presses.
 * 6. `device_menu_button_handler`: Handles interrupts from the 'MENU' button on the camera CCU, processing short presses.
 * 7. `device_arrow_down_button_handler`: Handles interrupts from the 'ARROW DOWN' button on the camera CCU, processing short presses.
 * 8. `device_awb_button_handler`: Handles interrupts from the 'AWB' button on the camera CCU, processing short presses.
 * 9. `device_rec_button_handler`: Handles interrupts from the 'REC' button on the camera CCU, processing short presses.
 * 10. `device_enh_button_handler`: Handles interrupts from the 'ENH' button on the camera CCU, processing short presses.
 * @dependency Relies on the `camera_menu_button_handler`, `camera_select_button_handler`, `camera_arrow_down_button_handler`, and `camera_arrow_up_button_handler` functions, 
 * as well as `device_arrow_up_button_handler`, `device_menu_button_handler`, `device_arrow_down_button_handler`, `device_awb_button_handler`, `device_rec_button_handler`, 
 * and `device_enh_button_handler` functions.
 * @req CH_CTRLKYS_SW: I/O pin interrupt behaviour after pressing the camera head button will be checked against all possible defects on firmware side 
 * -                      to prevent the false triggering in each case.Prevention of debouncing. 
 * -    CH_CTRLKYS_DUR_SW: The HMI software shall implement a key press duration-based event detection mechanism with the following criteria:
 * -    1) Key presses shorter than 30ms are ignored.
 * -    2) Key presses between 30ms and 1.25 seconds are classified as short press events.
 * -    3) Key presses longer than 1.25 seconds are classified as long press events.
 * -    Note: Long Press Requirement is for specifically 'M' button on camera head only for white balance feature.
 * -    UI_CTRLKEYS_CCUSWTCH_DSPLY_SW:The software shall provide means to change operational parameters via six tactile switches on CCU & 4 tactile switches on camera head.   
 **/
 

void handle_button(void)
{
    ///////////////////CAMERA BUTTON START/////////////////////////
    camera_menu_button_handler();
    camera_select_button_handler();
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    camera_arrow_down_button_handler();
    
    /* LDRA_EXCLUDE 151 D
     <justification start>
     MISRA 151 D violation DD data flow anomaly found is justified here as this function is required for correct operation of tellback.
     <justification end>
     Author: Neeraj Gupta
     Reviewer: Gurpreet kohli
    */
    camera_arrow_up_button_handler();
    ///////////////////CAMERA BUTTON END/////////////////////////
    device_arrow_up_button_handler();
    device_menu_button_handler();
    device_arrow_down_button_handler();
    device_awb_button_handler();
    device_rec_button_handler();
    device_enh_button_handler();
    return;


}

/** @} */
/** @} */





