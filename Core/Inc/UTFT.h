/* USER CODE BEGIN Header */
/** 
 * @file    UTFT.h
 * @brief   This file defines the functions declarations for UTFT.c
 * This code snippet defines several static variables and macros for handling display properties and orientation.
 * - `fch`, `fcl`, `bch`, `bcl`: These static unsigned short integers likely represent foreground and background color handles.
 * - `disp_x_size` and `disp_y_size`: These macros define the width and height of the display using constants from the ILI9327 display driver.
 * - `RIGHT` and `CENTER`: Constants defined for positioning elements on the display.
 * - `PORTRAIT` and `LANDSCAPE`: These constants represent the orientation of the display, with the default set to LANDSCAPE.
 * - `swap`: A macro for swapping two values of a specified type, useful for operations that require reordering.
 * - `fontbyte`: A macro that retrieves a specific byte from the currently selected font, which is accessed through the `cfont` structure.  
 * 1. `pgm_read_word`: 
 *    - Takes a pointer to a `uint16_t` (unsigned 16-bit integer).
 *    - Checks if the pointer is not NULL before dereferencing it to return the value.
 *    - If the pointer is NULL, it returns 0 as a default value or error code.
 * 
 * 2. `pgm_read_byte`: 
 *    - Similar to `pgm_read_word`, but operates on a pointer to a `uint8_t` (unsigned 8-bit integer).
 *    - Also performs a NULL check and returns 0 in case of a NULL pointer.
 **********************************************************************************************************
 * a structure named `_current_font` that represents a font's attributes used in a graphical display context.
 * 
 * Members of the structure:
 * 
 * 1. `const uint8_t* font`: 
 *    - A pointer to the font data in memory, where each byte represents font information (e.g., glyphs).
 * 
 * 2. `uint8_t x_size`: 
 *    - The width of each character in the font, measured in pixels.
 * 
 * 3. `uint8_t y_size`: 
 *    - The height of each character in the font, measured in pixels.
 * 
 * 4. `uint8_t offset`: 
 *    - An offset value used to access the specific starting point of the font data.
 * 
 * 5. `uint8_t numchars`: 
 *    - The total number of characters defined in the font, which can be used for iteration or validation.
 ********************************************************************************************************
 * Function Declarations:
 * 
 * 1. `UTFT_setColor__rgb`: 
 *    - Sets the drawing color using RGB values. Takes three parameters for red, green, and blue components.
 * 
 * 2. `UTFT_fillRect`: 
 *    - Fills a rectangle on the display defined by the coordinates (x1, y1) for the top-left corner and (x2, y2) for the bottom-right corner.
 * 
 * 3. `UTFT_setBackColor__rgb`: 
 *    - Sets the background color using RGB values, similar to `UTFT_setColor__rgb`.
 * 
 * 4. `UTFT_setFont`: 
 *    - Sets the font to be used for text rendering. Takes a pointer to a font data structure.
 * 
 * 5. `UTFT_print_No_Deg`: 
 *    - Prints a string (`st`) at the specified (x, y) coordinates on the display without rotation or angle (No Degree).
 * 
 * 6. `UTFT_drawBitmap_No_scale`: 
 *    - Draws a bitmap image on the display at specified coordinates (x, y) with specified width (`sx`) and height (`sy`), without scaling the image.
 * 
 * 7. `UTFT_drawRoundRect`: 
 *    - Draws a rounded rectangle on the display, defined by the top-left (x1, y1) and bottom-right (x2, y2) coordinates.
 ******************************************************************************************************* 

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
#ifndef __UTFT_H__
#define __UTFT_H__

#ifdef __cplusplus
extern "C" {
#endif

/** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */

/** 
 * @defgroup utft utft library
 * This group manages various TFT display font & shapes.
 * 
 * The primary functions within this group handle displaying fonts & shapes on TFT of camera ccu, 
 * These functions are responsible for:
 *  - `UTFT_setColor__rgb()`:Set the color for the UTFT display using RGB values with input validation.
 *  - `UTFT_fillRect()`: Fills a rectangle on the display with the current foreground color.
 *  - `UTFT_setBackColor__rgb()`:Set the background color for the UTFT display using RGB values with input validation.
 *  - `UTFT_setFont()`: Set the font for the UTFT display.
 *  - `UTFT_print_No_Deg()`:Prints a string on the display without rotation.
 *  - `UTFT_drawBitmap_No_scale()`: Draws a bitmap image on the display without scaling.
 *  - `UTFT_drawRoundRect()`: Draws a rounded rectangle on the display.
 *
 * @{
 */




/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "ili9327.h"
#include <stdbool.h>
#include <stddef.h>

#define fontdatatype const unsigned char
static unsigned short int fch, fcl, bch, bcl;

#define disp_x_size (ILI9327_PANEL_WIDTH)
#define disp_y_size (ILI9327_PANEL_HEIGHT)

#define LEFT 0
#define RIGHT 9999
#define CENTER 9998


#define PORTRAIT 0
#define LANDSCAPE 1

static unsigned char    orient = LANDSCAPE;


#define swap(type, i, j) {type t = i; i = j; j = t;}
#define fontbyte(x) (cfont.font[x])

// Assuming these are pointers to program memory
static inline uint16_t pgm_read_word(const uint16_t* data)
{
    if (data != NULL)
    {
        return *data;
    }
    // Handle error: null pointer
    return 0;  // Default value or error code
}
//#define pgm_read_byte(data) (*data)
static inline uint8_t pgm_read_byte(const uint8_t* data)
{
    if (data != NULL)
    {
        return *data;
    }
    // Handle error: null pointer
    return 0;  // Default value or error code
}

struct _current_font
{
    const uint8_t* font;
    uint8_t x_size;
    uint8_t y_size;
    uint8_t offset;
    uint8_t numchars;
};


void UTFT_setColor__rgb(unsigned int color);
void UTFT_fillRect(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
void UTFT_setBackColor__rgb(unsigned int color);
void UTFT_setFont(fontdatatype* setfont);
void UTFT_print_No_Deg(const char* st, int32_t  x, int32_t  y);
void UTFT_drawBitmap_No_scale(int32_t x, int32_t y, int32_t sx, int32_t sy,
                              const uint16_t* data);
void UTFT_drawRoundRect(int32_t x1, int32_t y1, int32_t x2, int32_t y2);

static struct _current_font cfont;
static bool _transparent;

#ifdef __cplusplus
}
#endif
#endif

