/* USER CODE BEGIN Header */
/** 
 * @file    camera_menu_support.h
 * @brief   This file defines the functions active upon short & long press of buttons on camera head.
 * Enum Declaration: MainMenuStatus,MenuOptions,PROFILEsubmenuOptions,WBsubmenuOptions,SHPsubmenuOptions,ENHsubmenuSelection,ENHsubmenuOptions,STUsubmenuOptions,ZMsubmenuOptions,FACTORYRSTsubmenuOptions
 *
 * This enumeration defines the various states of a main menu system
 * in a user interface, likely for a device or application that requires 
 * a multi-level menu navigation system.
 *
 * The enumerator names suggest that this menu system could be part 
 * of a graphical user interface (GUI) for a device, possibly related 
 * to image processing or settings adjustments, given the presence of 
 * items like "SUBMENU_SHARPNESS," "SUBMENU_SATURATION," and others.
 *****************************************************************************************
 * Enumerators:
 * - HOMESCREEN: Represents the initial screen of the application or device.
 * - IN_MAINMENU: Indicates that the user is currently navigating the main menu.
 * - SUBMENU_WB: Refers to a submenu for white balance settings.
 * - SUBMENU_SHARPNESS: Refers to a submenu where the sharpness of images can be adjusted.
 * - SUBMENU_PROFILE: Refers to a submenu for user profiles or settings profiles.
 * - SUBMENU_ENHANCEMENT_SWITCH: A submenu for toggling enhancements on or off.
 * - SUBMENU_ENHANCEMENT_MODE: A submenu to choose different enhancement modes.
 * - SUBMENU_SATURATION: A submenu to adjust the color saturation settings.
 * - SUBMENU_ZOOM: Refers to a submenu for zoom functionality.
 * - SUBMENU_GAIN: Indicates a submenu for adjusting gain settings.
 * - SUBMENU_GAINICG: A specific gain setting, possibly related to image color gain.
 * - SUBMENU_CHIPMODE: Refers to a submenu for selecting chip modes, possibly related to hardware settings.
 * - SUBMENU_LS_BRIGHTNESS: Refers to a submenu for adjusting brightness settings.
 ******************************************************************************************
 * Enum Declaration: MenuOptions
 *
 * This enumeration defines a set of options available within a menu system,
 * likely for a graphical user interface (GUI) in an application or device
 * that deals with image processing or camera settings.
 *
 * The enumerators correspond to various configurable options that a user can select,
 * potentially allowing for adjustments to visual settings and performance parameters.
 *
 * Enumerators:
 * - WHITEBALANCE_OPTION: Represents the option to adjust white balance settings.
 * - SHARPNESS_OPTION: Allows the user to access sharpness configuration options.
 * - PROFILE_OPTION: Indicates a general profile selection for user or setting profiles.
 * - ENHANCEMENT_OPTION: Refers to an option to enable or access enhancement settings.
 * - ZOOM_OPTION: Represents the option to control zoom settings within the application.
 * - SATURATION_OPTION: Allows adjustment of color saturation settings.
 * - GAIN_OPTION: Represents the option to modify gain settings for image processing.
 * - GAINICG_OPTION: Likely refers to a specific gain adjustment related to image color gain.
 * - LS_BRIGHTNESS_OPTION: Refers to brightness adjustments, possibly for low-light settings.
 * - PROFILE_SELECTION: Indicates a specific option for selecting user profiles.
 * - WBCONFIRM_OPTION: Represents a confirm action for white balance adjustments.
 * - WBCANCEL_OPTION: Represents a cancel action for white balance adjustments.
 * - SHARPNESS_LEVEL: Refers to selecting a specific level of sharpness.
 * - ENHANCEMENT_SELECTION: Indicates an option for choosing enhancement settings.
 * - ENHANCEMENT_ON: Represents enabling the enhancement features.
 * - ENHANCEMENT_OFF: Represents disabling the enhancement features.
 * - ZOOM_LEVEL: Refers to specific zoom settings.
 * - SATURATION_LEVEL: Refers to specific saturation levels.
 * - GAIN_LEVEL: Indicates specific gain settings.
 * - GAINICG_LEVEL: Refers to specific levels for image color gain.
 * - CHIPMODE_SELECTION: Represents the option to select different chip modes, 
 *   potentially impacting hardware functionality.
 * - LS_BRIGHTNESS_LEVEL: Refers to specific levels of brightness adjustments for low-light scenarios.
 ******************************************************************************************* 
 * Enum Declaration: PROFILEsubmenuOptions
 *
 * This enumeration defines a set of options representing different user profiles 
 * within a submenu system. Each profile likely corresponds to a specific configuration 
 * or set of settings tailored to individual user preferences or requirements.
 *
 * Enumerators:
 * - PROFILE1: Represents the first user profile, assigned the value of 1.
 * - PROFILE2: Represents the second user profile, automatically assigned the next 
 *   integer value (2).
 * - PROFILE3: Represents the third user profile (3).
 * - PROFILE4: Represents the fourth user profile (4).
 * - PROFILE5: Represents the fifth user profile (5).
 *
 * The enumerators are sequentially numbered, starting from 1. This design allows for 
 * easy referencing of profiles within the application, making it simple to access 
 * and manage user-specific settings or configurations.
 *******************************************************************************************
 * Enum Declaration: WBsubmenuOptions
 *
 * This enumeration defines a set of options related to the white balance 
 * (WB) submenu within a user interface. The enumerators represent different 
 * states or conditions that can be selected by the user regarding the white 
 * balance settings of an application or device.
 *
 * Enumerators:
 * - WBGOOD: Indicates that the white balance setting is considered good 
 *   or satisfactory. Assigned the integer value of 1.
 * - WBNOTGOOD: Represents a state where the white balance is deemed 
 *   unsatisfactory or needing adjustment. Automatically assigned the next 
 *   integer value (2).
 * - WBINPROCESS: Signifies that the white balance adjustment is currently 
 *   being processed. This could indicate a transitional state while the 
 *   device is making changes to the settings. Automatically assigned the 
 *   value of 3.
 *******************************************************************************************
 * Enum Declaration: SHPsubmenuOptions
 *
 * This enumeration defines a set of options related to the sharpness 
 * settings within a submenu of a user interface. Each enumerator represents 
 * a specific sharpness level that can be selected by the user, likely for 
 * adjusting image clarity and detail in an application or device that deals 
 * with visual content.
 *
 * Enumerators:
 * - SHARPNESSOFF: Represents the state where sharpness is turned off, 
 *   assigned the integer value of 1. This may indicate that no sharpness 
 *   enhancement is applied to the image.
 * - SOFT: Indicates a soft sharpness level, providing a mild enhancement 
 *   to the image. This is typically less aggressive than standard sharpness, 
 *   aimed at creating a gentler visual effect.
 * - SHARP: Represents a standard sharpness level, providing a moderate 
 *   enhancement to image clarity. This option is often used for general 
 *   viewing preferences.
 * - SHARPEST: Denotes the highest level of sharpness enhancement available, 
 *   aimed at maximizing detail and clarity in images. This option may be 
 *   suitable for specific scenarios where fine detail is crucial.
 *******************************************************************************************
 * Enum Declaration: ENHsubmenuSelection
 *
 * This enumeration defines a set of options for selecting enhancement modes 
 * within a submenu of a user interface, likely for an application or device 
 * focused on image processing or visual adjustments. Each enumerator corresponds 
 * to a specific enhancement setting that modifies the color balance or intensity 
 * in an image.
 *
 * Enumerators:
 * - ENHANCE_RED: Represents an enhancement mode that increases the intensity 
 *   of red hues in the image. This option is useful for applications where 
 *   emphasizing red tones is desired, such as in photography or graphics.
 *
 * - ENHANCE_YELLOW: Indicates an enhancement mode that boosts yellow tones 
 *   in the image. This may be particularly beneficial for enhancing warm 
 *   colors, giving images a more vibrant appearance.
 *
 * - ENHANCE_RED_YELLOW: Denotes a combined enhancement mode that increases 
 *   both red and yellow hues simultaneously. This setting is useful for creating 
 *   richer and warmer color palettes in images, enhancing overall visual appeal.
 *******************************************************************************************
 * Enum Declaration: ENHsubmenuOptions
 *
 * This enumeration defines a set of options related to the enhancement 
 * settings within a submenu of a user interface. The enumerators represent 
 * different operational states for applying enhancements to an image or video.
 * These options are likely part of an application or device focused on 
 * image processing or visual adjustments.
 *
 * Enumerators:
 * - ENHANCEMENT_ON_OPERATION: Represents the state where image enhancements 
 *   are activated. Assigned the integer value of 1, this option indicates 
 *   that all relevant enhancement features are enabled and functioning.
 *
 * - ENHANCEMENT_OFF_OPERATION: Indicates the state where image enhancements 
 *   are deactivated. This means that any enhancement features are turned 
 *   off, reverting to a default or natural state of the image. This option 
 *   is automatically assigned the next integer value (2).
 ******************************************************************************************
 * Enum Declaration: STUsubmenuOptions
 *
 * This enumeration defines a series of options representing different color levels 
 * within a submenu of a user interface, likely for an application or device focused 
 * on image processing or display adjustments. Each enumerator corresponds to a 
 * specific color level, allowing users to select from a range of adjustments.
 *
 * Enumerators:
 * - COLORLEVEL0: Represents the lowest color level, assigned the value of 0. 
 *   This could indicate no enhancement or the base level of color intensity.
 * - COLORLEVEL1 to COLORLEVEL34: These enumerators represent increasing levels of 
 *   color adjustment, from COLORLEVEL1 (1) to COLORLEVEL34 (34). Each level 
 *   likely corresponds to a specific adjustment in color intensity or quality, 
 *   enabling fine-tuning of visual output.
 *
 * The sequential assignment of integer values for each enumerator simplifies 
 * indexing and reference within the code, allowing for straightforward 
 * adjustments and easy readability.
 *
 * The presence of 35 enumerators suggests that this menu provides a wide 
 * range of color adjustments, accommodating various user preferences and 
 * display requirements. This can enhance the flexibility and usability of 
 * the interface.
 ****************************************************************************************
 * Enum Declaration: ZMsubmenuOptions
 *
 * This enumeration defines a set of options related to zoom settings 
 * within a submenu of a user interface. Each enumerator represents 
 * a specific zoom level or option that users can select, likely for 
 * adjusting the view in an application or device that deals with images, 
 * videos, or graphical content.
 *
 * Enumerators:
 * - ZOOM_OPTION1: Represents the first zoom option, assigned the value of 1. 
 *   This could indicate a specific zoom level or a predefined zoom setting.
 *
 * - ZOOM_OPTION2: Represents the second zoom option, automatically assigned 
 *   the next integer value (2). This option may correspond to a different 
 *   zoom level than ZOOM_OPTION1.
 *
 * - ZOOM_OPTION3: Represents the third zoom option (3), further increasing 
 *   the zoom level or adjusting the view.
 *
 * - ZOOM_OPTION4: Represents the fourth zoom option (4), potentially the 
 *   highest level of zoom or another specific zoom setting.
 ******************************************************************************************
 * Enum Declaration: FACTORYRSTsubmenuOptions
 *
 * This enumeration defines a set of options for a factory reset submenu 
 * within a user interface. The enumerators represent user choices related 
 * to performing a factory reset operation on a device or application.
 *
 * Enumerators:
 * - NO: Represents the option to cancel or decline the factory reset. 
 *   Assigned the integer value of 0, this option indicates that the 
 *   user does not wish to proceed with the reset.
 *
 * - YES: Represents the option to confirm the factory reset operation. 
 *   Assigned the integer value of 1, this option indicates that the 
 *   user agrees to reset the device or application to its original factory 
 *   settings, which may erase all current configurations and data.
 ******************************************************************************************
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
#ifndef CAMERA_MENU_SUPPORT_H__
#define CAMERA_MENU_SUPPORT_H__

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
 * @defgroup surgical_monitor_menu_functionality surgical menu handlers
 * This group manages various surgical_monitor_menu_functionality.
 * 
 * The primary functions within this group handle various surgical monitor menu functionalities given below: 
 * The key functions in this group include:
 *  - `ENUM: MainMenuStatus `:-This controls the state of navigation regarding the different parameters shown in surgical monitor.
 *  - `ENUM: MenuOptions `   :-This controls the options of navigation regarding the options selected for different parameters shown in surgical monitor.
 *  - `ENUM: PROFILEsubmenuOptions`:-This controls the options selected for profile parameters shown in surgical monitor.
 *  - `ENUM: WBsubmenuOptions`:- This controls the options selected for white balance parameters shown in surgical monitor.
 *  - `ENUM: SHPsubmenuOptions`:- This controls the options selected for sharpness parameters shown in surgical monitor.
 *  - `ENUM: ENHsubmenuSelection`:- This controls the options selected for Enhancement mode parameters shown in surgical monitor.
 *  - `ENUM: ENHsubmenuOptions`:- This controls the options selected for Enhancement ON/OFF parameters shown in surgical monitor.
 *  - `ENUM: STUsubmenuOptions`:- This controls the options selected for saturation level parameters shown in surgical monitor.
 *  - `ENUM: ZMsubmenuOptions` :- This controls the options selected for zoom level parameters shown in surgical monitor.
 *  - `ENUM: FACTORYRSTsubmenuOptions` :- This controls the options selected for factory reset shown in surgical monitor. 
 *  - `Ask_specificProcess()`: asks various camera settings based on the current menu selection from the camera head.
 *  - `check_SelectionStatus()`: Manages the navigation and actions for the user interface based on the current menu state.
 *  - `check_HomeMenuStatus()`: Manages the home menu status transitions and updates the display.
 *  - `apply_setting_on_TFT_from_camera_menu()`:Applies the selected camera menu setting to the TFT display.
 *  - `check_NavigationStatus_arrow_down()`:Checks and updates the navigation status of surgical monitor menu for a downward arrow button short press on camera head. 
 *  - `check_NavigationStatus_arrow_up()`:Checks and updates the navigation status of surgical monitor menu for a upward arrow button short press on camera head.
 * @{
 */ 
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

typedef enum {
    HOMESCREEN = 0,
    IN_MAINMENU,
    SUBMENU_WB,
    SUBMENU_SHARPNESS,
    SUBMENU_PROFILE,
    SUBMENU_ENHANCEMENT_SWITCH,
    SUBMENU_ENHANCEMENT_MODE,
    SUBMENU_SATURATION,
    SUBMENU_ZOOM,
    SUBMENU_GAIN,
    SUBMENU_GAINICG,
    SUBMENU_CHIPMODE,
    SUBMENU_LS_BRIGHTNESS
} MainMenuStatus;

extern MainMenuStatus menu_state;

typedef enum {
    WHITEBALANCE_OPTION = 1,
    SHARPNESS_OPTION,
    PROFILE_OPTION,
    ENHANCEMENT_OPTION,
    ZOOM_OPTION,
    SATURATION_OPTION,
    GAIN_OPTION,
    GAINICG_OPTION,
    LS_BRIGHTNESS_OPTION,
    PROFILE_SELECTION,
    WBCONFIRM_OPTION,
    WBCANCEL_OPTION,
    SHARPNESS_LEVEL,
    ENHANCEMENT_SELECTION,
    ENHANCEMENT_ON,
    ENHANCEMENT_OFF,
    ZOOM_LEVEL,
    SATURATION_LEVEL,
    GAIN_LEVEL,
    GAINICG_LEVEL,
    CHIPMODE_SELECTION,
    LS_BRIGHTNESS_LEVEL
} MenuOptions;

extern MenuOptions main_menu_index;

typedef enum {
    PROFILE1 = 1,
    PROFILE2,
    PROFILE3,
    PROFILE4,
    PROFILE5
} PROFILEsubmenuOptions;

extern PROFILEsubmenuOptions profile_index;

typedef enum {
    WBGOOD = 1,
    WBNOTGOOD,
    WBINPROCESS
} WBsubmenuOptions;

extern WBsubmenuOptions wb_index;

typedef enum {
    SHARPNESSOFF = 1,
    SOFT,
    SHARP,
    SHARPEST
} SHPsubmenuOptions;

extern SHPsubmenuOptions shp_index;

typedef enum {
    ENHANCE_RED = 1,
    ENHANCE_YELLOW,
    ENHANCE_RED_YELLOW
} ENHsubmenuSelection;

extern ENHsubmenuSelection enhmode_index;

typedef enum {
    ENHANCEMENT_ON_OPERATION = 1,
    ENHANCEMENT_OFF_OPERATION
} ENHsubmenuOptions;

extern ENHsubmenuOptions enh_index;

typedef enum {
    COLORLEVEL0 = 0,
    COLORLEVEL1,
    COLORLEVEL2,
    COLORLEVEL3,
    COLORLEVEL4,
    COLORLEVEL5,
    COLORLEVEL6,
    COLORLEVEL7,
    COLORLEVEL8,
    COLORLEVEL9,
    COLORLEVEL10,
    COLORLEVEL11,
    COLORLEVEL12,
    COLORLEVEL13,
    COLORLEVEL14,
    COLORLEVEL15,
    COLORLEVEL16,
    COLORLEVEL17,
    COLORLEVEL18,
    COLORLEVEL19,
    COLORLEVEL20,
    COLORLEVEL21,
    COLORLEVEL22,
    COLORLEVEL23,
    COLORLEVEL24,
    COLORLEVEL25,
    COLORLEVEL26,
    COLORLEVEL27,
    COLORLEVEL28,
    COLORLEVEL29,
    COLORLEVEL30,
    COLORLEVEL31,
    COLORLEVEL32,
    COLORLEVEL33,
    COLORLEVEL34,
} STUsubmenuOptions;

extern STUsubmenuOptions stu_index;

typedef enum {
    ZOOM_OPTION1 = 1,
    ZOOM_OPTION2,
    ZOOM_OPTION3,
    ZOOM_OPTION4
} ZMsubmenuOptions;

extern ZMsubmenuOptions zoom_index;

typedef enum
{
    NO = 0,
    YES = 1  
} FACTORYRSTsubmenuOptions; 

extern FACTORYRSTsubmenuOptions factory_rst_index;
 
/* USER CODE BEGIN Prototypes */
void ask_specific_process(void);
void check_home_menu_status(void);
void check_selection_status(void);
void check_navigation_status_arrow_up(void);
void check_navigation_status_arrow_down(void);
//Added 24.10.2024.........................
void scs_profile_css(void);
void scs_wb_css(void);
void scs_sharpness_css(void);
void scs_enhancement_mode_css(void);
void sc_in_mainmenu_css(void);
void scs_enhancement_switch_css(void);
void scs_saturation_css(void);
void scs_zoom_css(void);
void scs_gain_css(void);
void scs_gain_icg_css(void);
///////////////arrow down/////////////////////
void scs_saturation_cnsad(void);
void sc_in_mainmenu_cnsad(void);
void scs_sharpness_cnsad(void);
void scs_profile_cnasd(void);
void scs_enhancement_switch_cnasd(void);
void scs_zoom_cnasd(void);
///////////////arrow up/////////////////////
void scs_saturation_cnsau(void);
void sc_in_mainmenu_cnsau(void);
void scs_sharpness_cnsau(void);
void scs_profile_cnsau(void);
void scs_enhancement_mode_cnsau(void);
void scs_enhancement_switch_cnsau(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* CAMERA_MENU_SUPPORT_H__ */
