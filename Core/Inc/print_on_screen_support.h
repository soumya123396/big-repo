/* USER CODE BEGIN Header */
/** 
 * @file    print_on_screen_support.h
 * @brief   Variable Declarations:
 *
 * - extern uint32_t indexRec;
 *   This variable is intended to hold a 32-bit unsigned integer value, 
 *   likely used as an index for recording or accessing data in an array 
 *   or buffer. The specific use case may involve tracking the position 
 *   of data within a collection, such as storing messages received over 
 *   a communication interface.
 *
 * - extern uint32_t LSindexRec;
 *   Similar to `indexRec`, this variable is also a 32-bit unsigned integer 
 *   that serves as an index for a specific context, possibly related to 
 *   a different data set or communication channel. The "LS" prefix could 
 *   suggest that it is related to a specific protocol or module within 
 *   the application, such as a local sensor or a particular subsystem.
 *
 * - extern uint32_t led_intensity;
 *   This variable holds the intensity level for an LED, represented as a 
 *   32-bit unsigned integer. It likely controls the brightness of an LED 
 *   in the application, with the value possibly ranging from 0 (off) to 
 *   a maximum value that determines full brightness. This variable may be 
 *   updated dynamically based on user input or sensor data.
 *
 * - extern uint8_t BufferToReceiveViaUSART[];
 *   This declaration represents an array of 8-bit unsigned integers 
 *   (bytes) that serves as a buffer for receiving data via the Universal 
 *   Synchronous/Asynchronous Receiver-Transmitter (USART) communication 
 *   interface. The size of the array is not specified here, which allows 
 *   it to be defined elsewhere in the program. This buffer is essential 
 *   for temporarily storing incoming data before processing.
 *
 * - extern uint8_t BufferToReceiveViaLS[];
 *   Similar to `BufferToReceiveViaUSART`, this is another array of 8-bit 
 *   unsigned integers, intended for receiving data from a different 
 *   communication channel or protocol, indicated by the "LS" prefix. 
 *   This buffer also facilitates temporary storage of incoming data, 
 *   enabling smooth communication and data handling in the application.
 * This section of code contains the declarations of various functions 
 * that are intended to facilitate user interface operations, display 
 * management, and system control within an application. These functions 
 * provide a modular way to handle tasks such as printing messages on the 
 * screen, managing menu options, and controlling device settings. The 
 * functions are grouped based on their functionalities, enhancing code 
 * readability and organization.
 *
 * Function Declarations:
 *
 * - static inline void print_onScreen(const uint8_t* Address, const uint8_t* Message);
 *   Prints a message to the screen at a specified address. The use of 
 *   `static inline` indicates that this function is optimized for 
 *   performance and intended for use only within the file it is defined.
 *
 * - static inline void PrintColumn(int32_t columnNumber, uint8_t* C1, uint8_t* C2, 
 *   uint8_t* C3, uint8_t* C4, uint8_t* C5, uint8_t* C6);
 *   Displays a column of data on the screen, taking an integer column 
 *   number and multiple pointers to data buffers (C1 to C6) as parameters.
 *
 * - void DeleteColumn(int32_t columnNumber);
 *   Deletes a specified column from the screen, identified by its column 
 *   number.
 *
 * - void DeleteScreen(void);
 *   Clears the entire screen, effectively resetting the display.
 *
 * - void detectLS_Command(void);
 *   Monitors and processes commands received via a specific communication 
 *   interface, possibly related to a local sensor.
 *
 * - void detectCommand_SerialReceive(void);
 *   Detects and processes commands received through a serial communication 
 *   interface.
 *
 * - void print_CameraProcessesStatus(void);
 *   Displays the current status of various camera processes to the user.
 *
 * - void show_MainMenu(void);
 *   Presents the main menu to the user, allowing for navigation through 
 *   different options.
 *
 * - static inline void point_toOption(uint8_t* Address);
 *   Highlights or points to a specific option in a menu, using a pointer 
 *   to the option's address.
 *
 * - static inline void deletepoint_toOption(uint8_t* Address);
 *   Removes the highlight or pointer from a previously selected menu option.
 *
 * - void scroll_throughMenu(void);
 *   Allows the user to scroll through the available menu options.
 *
 * - void DeleteSelection(int32_t rowNumber, int32_t columnNumber);
 *   Deletes a specific selection from the screen, identified by row and 
 *   column numbers.
 *
 * - void perform_Enhancement(void);
 *   Executes enhancement operations, likely related to image processing or 
 *   display adjustments.
 *
 * - static inline void show_zoomLevel(void);
 *   Displays the current zoom level on the screen.
 *
 * - static inline void show_saturationLevel(void);
 *   Shows the current saturation level on the display.
 *
 * - static inline void show_PROFstatus(void);
 *   Displays the status of the profile settings.
 *
 * - static inline void show_sharpnessLevel(void);
 *   Shows the current sharpness level.
 *
 * - void show_enhancementLevel(void);
 *   Displays the overall enhancement level applied in the system.
 *
 * - static inline void show_enhancementMode(void);
 *   Displays the current mode of enhancement.
 *
 * - void perform_profileStatus(void);
 *   Executes and displays the current status of the profile settings.
 *
 * - void perform_WhiteBalance(void);
 *   Executes white balance adjustments or displays the current status.
 *
 * - void perform_saturationLevel(void);
 *   Executes saturation level adjustments or displays the current status.
 *
 * - void perform_zoomLevel(void);
 *   Executes zoom adjustments or displays the current zoom status.
 *
 * - void perform_sharpnessLevel(void);
 *   Executes sharpness level adjustments or displays the current status.
 *
 * - void perform_Enhancement_mode(void);
 *   Executes operations related to the enhancement mode.
 *
 * - void perform_Factory_Reset(void);
 *   Executes a factory reset, reverting settings to their default state.
 *
 * - static inline void print_PROFstatus(void);
 *   Prints the current profile status on the screen.
 *
 * - static inline void print_WBstatus(void);
 *   Prints the current white balance status on the screen.
 *
 * - static inline void print_SHPstatus(void);
 *   Prints the current sharpness status on the screen.
 *
 * - void print_ENHstatus(void);
 *   Prints the current enhancement status on the screen.
 *
 * - void print_ENHmode(void);
 *   Prints the current enhancement mode on the screen.
 *
 * - void print_FRZstatus(void);
 *   Prints the current freeze status, possibly indicating whether 
 *   the display is frozen or active.
 *
 * - static inline void print_ZOOMstatus(void);
 *   Prints the current zoom status on the screen.
 *
 * - static inline void print_STUstatus(void);
 *   Prints the current status of the STU (which may stand for a specific 
 *   unit or functionality).
 *
 * - void Ask_profStat(void);
 *   Requests and displays the current status of the profile settings.
 *
 * - void Ask_enhModeStat(void);
 *   Requests and displays the current enhancement mode status.
 *
 * - void Ask_enhStat(void);
 *   Requests and displays the current enhancement status.
 *
 * - void Ask_wbStat(void);
 *   Requests and displays the current white balance status.
 *
 * - void Ask_stuStat(void);
 *   Requests and displays the current status of the STU.
 *
 * - void Ask_shpStat(void);
 *   Requests and displays the current sharpness status.
 *
 * - void Ask_zmStat(void);
 *   Requests and displays the current zoom status.
 *
 * - void Ask_allStatuses(void);
 *   Requests and displays all relevant statuses for various settings.
 *
 * - static inline void show_lsbrightnesLevel(void);
 *   Displays the current level of brightness for the LS (local sensor or 
 *   similar component).
 *
 * - void increase_LSbrightness(void);
 *   Increases the brightness level for the LS component.
 *
 * - void decrease_LSbrightness(void);
 *   Decreases the brightness level for the LS component.
 *
 * - void Apply_Factory_Reset_Profile(void);
 *   Applies the factory reset settings to the current profile.
 *******************************************************************************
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
#ifndef PRINT_ON_SCREEN_SUPPORT_H__
#define PRINT_ON_SCREEN_SUPPORT_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* USER CODE BEGIN Includes */
#include <stddef.h> // for size_t
#include "serial_receive_support.h"

/** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */
 
 /** 
 * @defgroup print_menu_functionality print & perform command menu handlers
 * This group manages various print_menu_functionality.
 * 
 * The primary functions within this group handle various print menu functionalities given below: 
 * The key functions in this group include:
 *  - `print_on_screen()`:- Sends a message to be displayed on the surgical monitor at designated address. 
 *  - `print_column()`   :- Displays menu elements in specified columns on the surgical monitor. 
 *  - `delete_column()`  :- Deletes characters from the specified column based on the input column number.
 *  - `delete_screen()`  :- Clears the entire menu from the surgical monitor.
 *  - `show_main_menu()` :- Displays the main menu on the surgical monitor.
 *  - `point_to_option()`:- Draws a double arrow (>>) on the surgical monitor.
 *  - `delete_point_to_option()`:- Deletes two characters from the surgical monitor.
 *  - `scroll_through_menu()`:- Controls the positioning of the navigation arrows in the surgical monitor's menu.
 *  - `delete_selection()` :- Deletes selected characters from the display based on the specified row and column numbers.
 *  - `perform_enhancement()` :- Sets the enhancement index in the CAMERA CCU EEPROM based on the selected profile. 
 *  - `show_zoom_level()`:- Displays the current zoom level on the screen.
 *  - `show_saturation_level()`:- Displays the current saturation level on the screen.
 *  - `show_profile_status()`:-   Displays the current profile status on the screen.
 *  - `show_sharpness_level()`:-  Displays the current sharpness level on the screen.
 *  - `show_enhancement_mode()`:-  Displays the current profile status on the screen. 
 *  - `perform_profile_status()`:- Applies the surgical profile to the CAMERA CCU EEPROM based on the selected profile.
 *  - `perform_white_balance()`:-  Applies white balance to the CAMERA CCU.
 *  - `perform_saturation_level()`:- Sets the saturation index in the CAMERA CCU EEPROM based on the selected profile.
 *  - `perform_sharpness_level()`:- Sets the sharpness level index in the CAMERA CCU EEPROM based on the selected profile.
 *  - `perform_enhancement_mode()`:- Sets the enhancement mode index in the CAMERA CCU EEPROM based on the selected profile.
 *  - `perform_factory_reset()`:- Performs a factory reset based on user input (YES/NO).
 *  - `print_profile_status()`:- Prints the surgical profile status to the surgical monitor.
 *  - `print_wb_status()`:- Prints the white balance status to the surgical monitor.
 *  - `print_shp_status()`:- Prints the sharpness status to the surgical monitor.
 *  - `print_enhancement_status()`:- Prints the enhancement ON/OFF status to the surgical monitor.
 *  - `print_enhancement_mode()`:- Prints the enhancement mode status to the surgical monitor.
 *  - `print_freeze_status()`:- Prints the video frame freeze/unfreeze status to the surgical monitor.
 *  - `print_zoom_status()`:- Prints the zoom level status to the surgical monitor.
 *  - `print_saturation_status()`:- Prints the saturation level status at address column 2, Line 1 to the surgical monitor.
 *  - `ask_profile_status()`:- Requests the surgical profile from the CAMERA CCU EEPROM.
 *  - `ask_enhancement_mode_status()`:- Requests the level of enhancement mode from the CAMERA CCU EEPROM based on the selected profile.
 *  - `ask_enhancement_status()`:- Requests the current enhancement ON/OFF status from the CAMERA CCU EEPROM based on the selected profile.
 *  - `ask_white_balance_status()`:- Requests the status of white balance from the CAMERA CCU EEPROM.
 *  - `ask_saturation_status()`:- Requests the saturation level from the CAMERA CCU EEPROM based on the selected profile.
 *  - `ask_shp_status()`:- Requests the sharpness level from the CAMERA CCU EEPROM based on the selected profile.
 *  - `ask_zoom_status()`:- Requests the current zoom level from the CAMERA CCU EEPROM.
 *  - `apply_factory_reset_profile()`:- Performs a factory reset for all five surgical profiles.
 * @{
 */ 




// Define the enum with a typedef
typedef enum {
    flag_error_false = 0,  // Default value
    flag_error_true = 1
} flag_error_status;

typedef enum {
    USART_BUFFER_SIZE = 100,
    LS_BUFFER_SIZE = 8
} BufferSizesEnum;

/* USER CODE END Includes */
extern uint8_t frznotfrz_status;
extern CHAR buffer_to_receive_via_usart[USART_BUFFER_SIZE];
extern uint8_t buffer_to_receive_via_ls[LS_BUFFER_SIZE];
/* USER CODE END Private defines */
/* LDRA_EXCLUDE 90 S
   <justification start>
   The use of 'const char*' is necessary for string handling and manipulation. This is a controlled usage where a more specific type like 'uint8_t' is not applicable.
   <justification end>
   Author: Neeraj Gupta
   Reviewer: Gurpreet Kohli
*/
typedef const char* constcharptr;

extern uint32_t index_rec;
extern uint32_t ls_index_rec;
extern uint32_t led_intensity;

/* USER CODE BEGIN Prototypes */

static inline void print_on_screen(constcharptr address, constcharptr message);
static inline void print_column(const int32_t column_number, constcharptr c1, constcharptr c2,
                                constcharptr c3, constcharptr c4, constcharptr c5, constcharptr c6);
void delete_column(const int32_t column_number);
void delete_screen(void);
void show_main_menu(void);
static inline void point_to_option(constcharptr address);
static inline void delete_point_to_option(constcharptr address);
void scroll_through_menu(void);
void delete_selection(const int32_t row_number, const int32_t column_number);
void perform_enhancement(void);
static inline void show_zoom_level(void);
static inline void show_saturation_level(void);
static inline void show_profile_status(void);
static inline void show_sharpness_level(void);
static inline void show_enhancement_mode(void);
void perform_profile_status(void);
void perform_white_balance(void);
void perform_saturation_level(void);
void perform_zoom_level(void);
void perform_sharpness_level(void);
void perform_enhancement_mode(void);
void perform_factory_reset(void);
static inline void print_profile_status(void);
static inline void print_wb_status(void);
static inline void print_shp_status(void);
void print_enhancement_status(void);
void print_enhancement_mode(void);
void print_freeze_status(void);
static inline void print_zoom_status(void);
static inline void print_saturation_status(void);
void ask_profile_status(void);
void ask_enhancement_mode_status(void);
void ask_enhancement_status(void);
void ask_white_balance_status(void);
void ask_saturation_status(void);
void ask_shp_status(void);
void ask_zoom_status(void);
static inline void show_ls_brightnes_level(void);
void increase_ls_brightness(void);
void decrease_ls_brightness(void);
void apply_factory_reset_profile(void);
///////////ADDED 24.10.2024...//////////
void enhancement_selection_function(void);
void enhancement_on_function(void);
void enhancement_off_function(void);
void white_balance_option_function(void);
void sharpness_option_function(void);
void profile_option_function(void);
void enhancement_option_function(void);
void zoom_option_function(void);
void saturation_option_function(void);
void ls_brightness_option_function(void);
void wb_confirm_option_function(void);
void wb_cancel_option_function(void);
void sharpness_level_function(void);
void profile_selection_function(void);
void per_sat_lev_on_prof_one(void);
void per_sat_lev_on_prof_two(void);
void per_sat_lev_on_prof_three(void);
void per_sat_lev_on_prof_four(void);
void per_sat_lev_on_prof_five(void);
void delete_selection_column1(const int32_t row_number);
void delete_selection_column2(const int32_t row_number);
void delete_selection_column3(const int32_t row_number);
void delete_selection_column4(const int32_t row_number);
void delete_selection_column5(const int32_t row_number);
///////////ADDED 25.10.2024...//////////
void per_sat_lev_on_prof_one_low(void);
void per_sat_lev_on_prof_one_high(void);
void per_sat_lev_on_prof_two_low(void);
void per_sat_lev_on_prof_two_high(void);
void per_sat_lev_on_prof_three_low(void);
void per_sat_lev_on_prof_three_high(void);
void per_sat_lev_on_prof_four_low(void);
void per_sat_lev_on_prof_four_high(void);
void per_sat_lev_on_prof_five_low(void);
void per_sat_lev_on_prof_five_high(void);
void print_saturation_status_low(void);
void print_saturation_status_high(void);


/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*PRINT_ON_SCREEN_SUPPORT_H__ */










