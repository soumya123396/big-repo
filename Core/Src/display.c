/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    display.c
  * @brief   This file provides code to initialize & print Welcome & Initialization screen on 3.2 inch TFT of CAMERA CCU 
  *          of 3-chip camera system.
  * @author  UnivLabs/NEERAJ GUPTA
  * 
  * @attention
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


#include "UTFT.h"
#include "display.h"
#include "small_font.h"
#include "arial_italic.h"
#include "univlabs_logo.h"
#include "arial_round_16x24.h"
#include "grotesk_bold_16x32.h"

typedef char CharArray[50];

static const int32_t val_0   = 0;
static const int32_t val_25  = 25;
static const int32_t val_45  = 45;
static const int32_t val_60  = 60;
static const int32_t val_62  = 62;
static const int32_t val_75  = 75;
static const int32_t val_105 = 105;
static const int32_t val_170 = 170;
static const int32_t val_200 = 200;
static const int32_t val_220 = 220;
static const int32_t val_240 = 240;
static const int32_t val_320 = 320;

static const int32_t univlabslogo_origin_y = 80;
static const int32_t univlabslogo_origin_x = 100;

static const uint32_t delay_time_ms_4000 = 4000U;
static const uint32_t delay_time_ms_8000 = 8000U;


/**
 * @brief Displays the welcome screen for the application.
 * @details This function is responsible for rendering the welcome screen when the application starts.   It also shows the current compile date and version number at the bottom of the screen. 
 * It clears the screen and paints it black before displaying the "UnivLabs" logo and motto.
 * The screen layout includes specific positioning for text and graphics to create a visually appealing introduction.
 * - The function begins by defining a temporary character array to hold the version string.
 * - It clears the screen and sets the background color to black using the `UTFT_setColor__rgb` and `UTFT_setBackColor__rgb` functions.
 * - A black rectangle fills the entire screen area to ensure a clean slate for rendering.
 * - The text "UnivLabs" is displayed in two parts, with "Univ" in white and "Labs" in red, using the Arial font.
 * - The motto "Care for ALL" is printed below the logo in white, using an italicized font for emphasis.
 * - The UnivLabs logo bitmap is drawn on the screen at a specified location.
 * - Finally, the function compiles a string that contains the version information and the current compile date, which is printed at the bottom center of the screen.
 * 
 * @dependency Relies on the UTFT graphics library functions for rendering text and graphics, as well as global variables for logo positioning and image data.
 * @req CCU_WLCM_SW: This function provides the c code to print welcome screen & version number of equipment.
 **/

static inline void welcome_screen(void)
{
    CharArray temp_c;

    //Paint the screen black
    UTFT_setColor__rgb(BLACK);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_fillRect(val_0, val_0, val_320, val_240);

    //Print "UnivLabs"
    UTFT_setBackColor__rgb(BLACK);
    UTFT_setColor__rgb(WHITE);
    UTFT_setFont(arial_round_16x24);
    UTFT_print_No_Deg("Univ", univlabslogo_origin_x, univlabslogo_origin_y);
    UTFT_setColor__rgb(RED);
    UTFT_print_No_Deg("Labs", val_170, univlabslogo_origin_y);

    //Print "Care for ALL", moto of Univlabs
    UTFT_setColor__rgb(WHITE);
    UTFT_setFont(arial_italic);
    UTFT_print_No_Deg("Care for ALL", univlabslogo_origin_x, val_105);

    //Draw the logo of Univlabs
    UTFT_drawBitmap_No_scale(val_25, val_75, val_62, val_60, univlabs_logo);

    //Write the current compile date and time.
    UTFT_setColor__rgb(WHITE);
    strcpy(temp_c, "SW : 04");
    strcat(temp_c, ".0002.03");
    UTFT_setFont(small_font);
    UTFT_print_No_Deg(temp_c, CENTER, val_200);
    
    strcpy(temp_c, "HW : 2024");
    strcat(temp_c, ".0523.03");
    UTFT_setFont(small_font);
    UTFT_print_No_Deg(temp_c, CENTER, val_220);
    
    return;
}

/**
 * @brief Displays the initialization screen during system startup.
 * @details This function is responsible for rendering the initialization screen 
 * when the system is starting up. It sets a black background and displays a 
 * message indicating that the system is in the process of initializing. This 
 * screen provides visual feedback to the user, ensuring they are aware that 
 * the system is preparing for operation.
 *
 * - The function begins by setting the drawing color and background color to black using the `UTFT_setColor__rgb` and `UTFT_setBackColor__rgb` functions.
 * - A black rectangle fills the entire screen area, providing a clean background for the initialization message.
 * - The text "Initializing..." is printed in white, using the GroteskBold font, positioned at coordinates (45, 105) on the screen.
 * 
 * This simple display informs users that the application is loading and allows for a smoother user experience during startup.
 *
 * @dependency Relies on the UTFT graphics library functions for rendering text and graphics.
 * @req CCU_INIT_SCR_SW: This function provides the c code to print initialization screen on TFT during longer initialization processes.
 **/
 
void initialization_screen(void)
{
    //Paint the screen black
    UTFT_setColor__rgb(BLACK);
    UTFT_setBackColor__rgb(BLACK);
    UTFT_fillRect(val_0, val_0, val_320, val_240);

    UTFT_setColor__rgb(WHITE);
    UTFT_setFont(groteskbold_16x32);
    UTFT_print_No_Deg("Initializing...", val_45, val_105);
    return;
}

 /**
 * @brief Initializes the display and presents the welcome and initialization screens.
 * @details This function is responsible for setting up the display by initializing the LCD and displaying the welcome screen followed by the initialization screen. It provides the user with visual feedback during the startup process. 
 * 
 * - The function begins by calling `ILI9327_initlcd()`, which initializes the LCD display driver, ensuring that the screen is ready for rendering.
 * - Next, it invokes `WelcomeScreen()` to display the welcome message and logo, which serves as the first visual cue to the user about the application.
 * - The function then pauses for 4000 milliseconds (4 seconds) using `HAL_Delay(4000)`, allowing users to view the welcome screen for a sufficient amount of time.
 * - Following this, it calls `InitializationScreen()` to show a message indicating that the system is initializing.
 * - Another delay of 8000 milliseconds (8 seconds) is introduced with `HAL_Delay(8000)` to give users ample time to read the initialization message.
 * 
 * This sequence enhances the user experience by providing clear visual indications of the system's state during startup.
 * 
 * @dependency Relies on the `ILI9327_initlcd`, `WelcomeScreen`, and `InitializationScreen` functions to properly initialize the display and present the screens. Also depends on the HAL library for delay functionality.
 * @req -CCU_DISPL_SW : HMI Software shall support LCD display with resolution 240 X320 pixels for user interface.
 *      -CCU_INIT_SW: Camera Unit transits into device initialization mode first Displays UnivLabs logo with a screen displaying "Initialization......."  
 *      -CCU_INIT_DELAY_SW:The software shall initialize the camera control using high speed microcontroller & necessary delays have been added to allow the bring up 
 *      -Image Control board first before initialization of software inside microcontroller. 
 **/

/* LDRA_EXCLUDE 76 D
 <justification start>
 MISRA 76 D violation Procedure is not called or referenced in code analysed is justified here as this function is part of main().
 <justification end>
 Author: Neeraj Gupta
 Reviewer: Gurpreet kohli
*/
void init_display(void)
{
    ILI9327_initlcd();
    welcome_screen();
    HAL_Delay(delay_time_ms_4000);
    initialization_screen();
    HAL_Delay(delay_time_ms_8000);
    return;
}
