/* USER CODE BEGIN Header */
/** 
 * @file    ili9327.h
 * @brief   Definitions for Display Panel Dimensions and Color Values
 *
 * This section of code includes macro definitions for the dimensions 
 * of the ILI9327 display panel and a comprehensive set of color definitions 
 * using RGB (Red, Green, Blue) values. These definitions are essential 
 * for rendering graphics and UI elements in applications that utilize 
 * the ILI9327 display driver.
 *
 * Display Panel Dimensions:
 * - ILI9327_PANEL_WIDTH: Defines the width of the ILI9327 panel as 240 pixels.
 * - ILI9327_PANEL_HEIGHT: Defines the height of the ILI9327 panel as 320 pixels.
 *   These values are used to set the canvas size for drawing operations 
 *   on the display.
 *
 * Color Definitions:
 * Each color is defined as a macro representing its RGB values. These macros 
 * can be easily referenced throughout the code, promoting readability and 
 * maintainability. Below is a selection of defined colors:
 *
 * - MAROON: A dark red color, represented by RGB values (128, 0, 0).
 * - DARK_RED: A slightly lighter shade of dark red (139, 0, 0).
 * - BROWN: A standard brown color (165, 42, 42).
 * - FIREBRICK: A reddish-brown color (178, 34, 34).
 * - CRIMSON: A strong red color (220, 20, 60).
 * - RED: A pure red color (255, 0, 0).
 * - TOMATO: A vibrant red color (255, 99, 71).
 * - ORANGE: A bright orange color (255, 127, 0).
 * - YELLOW: A bright yellow color (255, 255, 0).
 * - GREEN: A pure green color (0, 128, 0).
 * - BLUE: A pure blue color (0, 0, 255).
 * - PURPLE: A standard purple color (128, 0, 128).
 * - WHITE: A pure white color (255, 255, 255).
 * 
 * Additional colors are defined with a variety of shades and tones, providing 
 * a rich palette for graphical representation. For example:
 * - LIGHT_PINK: (255, 182, 193) for a soft pink color.
 * - LIGHT_BLUE: (173, 216, 230) for a light blue shade.
 * - DARK_GRAY: (169, 169, 169) for a darker gray option.
 * 
 * The extensive list of colors includes common colors, variations, and 
 * custom colors that may be used for specific design elements or themes 
 * in the user interface.
 *
 * Usage:
 * The defined macros can be utilized throughout the code to set colors 
 * for graphical elements, text, backgrounds, and other visual components 
 * of the application, making it easier to implement a consistent and 
 * visually appealing user interface.
 ****************************************************************************
 * @author  UnivLabs/NEERAJ GUPTA
 * 
 * @attention
 * COPYRIGHT NOTICE: (c) 2024, UnivLabs Pvt. Ltd. All rights reserved.
 * This software is confidential and proprietary information of UnivLabs Pvt. Ltd.
 * and its suppliers. Use, disclosure, or reproduction is prohibited without
 * the prior express written permission of UnivLabs Pvt. Ltd.
 *
 */
 
 /** 
 * @defgroup UserInterface User Interface Layer
 * This group contains functions and definitions related to the user interface.
 * @{
 */
 
/** 
 * @defgroup lcd_layer_functionality LCD low layer for camera ccu
 * This group manages various lcd layer functionality.
 * 
 * The primary functions within this group handle various lcd layer functionality given below: 
 * The key functions in this group include:
 *  - `LCD_Write_COM()`: Writes an 16-bit command to the LCD module via FSMC with address line A0=0.
 *  - `LCD_Write_DATA_VL()`: Writes 16-bit data to the FSMC interface for the LCD module.
 *  - `LCD_Write_DATA()`: Writes 16-bit data to the LCD module via FSMC.
 *  - `setXY()`:This function defines a rectangular area on the LCD screen where subsequent graphics operations will take place.
 *  - `drawPixel()`:This function sets the pixel at the specified `(x, y)` coordinates on the LCD display to a given color. 
 *  - `ILI9327_initlcd()`:This function configures and initializes the ILI9327 LCD controller by sending a series of commands and data to set up the display parameters. 
 * @{
 */ 
 
 
 
 
 
/* USER CODE END Header */
#ifndef __ILI9327_H__
#define __ILI9327_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#define ILI9327_PANEL_WIDTH  240
#define ILI9327_PANEL_HEIGHT  320

#define BLACK              0x000000U
#define MAROON             0x800000U
#define DARK_RED           0x8B0000U
#define BROWN              0xA52A2AU
#define FIREBRICK          0xB22222U
#define CRIMSON            0xDC143CU
#define RED                0xFF0000U
#define TOMATO             0xFF6347U
#define CORAL              0xFF7F50U
#define INDIAN_RED         0xCD5C5CU
#define LIGHT_CORAL        0xF08080U
#define DARK_SALMON        0xE9977AU
#define SALMON             0xFA8072U
#define LIGHT_SALMON       0xFFA07AU
#define ORANGE_RED         0xFF4500U
#define DARK_ORANGE        0xFF8C00U
#define ORANGE             0xFF7F00U
#define GOLD               0xFFD700U
#define DARK_GOLDEN_ROD    0xB8860BU
#define GOLDEN_ROD         0xDAA520U
#define PALE_GOLDEN_ROD    0xEEE8AAU
#define DARK_KHAKI         0xBDB76BU
#define KHAKI              0xF0E68CU
#define OLIVE              0x808000U
#define YELLOW             0xFFFF00U
#define YELLOW_GREEN       0x9ACD32U
#define DRAK_OLIVE_GREEN   0x556B2FU
#define OLIVE_DRAB         0x6A8E35U
#define LAWN_GREEN         0x7CFC00U
#define CHART_REUSE        0x7FFF00U
#define GREEN_YELLOW       0xADFF2FU
#define DRAK_GREEN         0x006400U
#define GREEN              0x008000U
#define FOREST_GREEN       0x228B22U
#define LIME               0x00FF00U
#define LIME_GREEN         0x32CD32U
#define LIGHT_GREEN        0x90EE90U
#define PALE_GREEN         0x98FB98U
#define DRAK_SEA_GREEN     0x8FBC8FU
#define MEDIUM_SPRING_GREEN 0x00FA9AU
#define SPRING_GREEN       0x00FF7FU
#define SEA_GREEN          0x2E8B57U
#define MEDIUM_AQUA_MARINE 0x66CDAAU
#define MEDIUM_SEA_GREEN   0x3CB371U
#define LIGHT_SEA_GREEN    0x20B2AAU
#define DARK_SLATE_GRAY    0x2F4F4FU
#define TEAL               0x008080U
#define DARK_CYAN          0x008B8BU
#define AQUA               0x00FFFFU
#define CYAN               0x00FFFFU
#define LIGHT_CYAN         0xE0FFFFU
#define DARK_TURQUOISE     0x00CED1U
#define TURQUOISE          0x40E0D0U
#define MEDIUM_TURQUOISE   0x48D1CCU
#define PALE_TURQUOISE     0xAFEEEEU
#define AQUA_MARINE        0x7FFFD4U
#define POWDER_BLUE        0xB0E0E6U
#define CADET_BLUE         0x5F9EA0U
#define STEEL_BLUE         0x4682B4U
#define CORN_FLOWER_BLUE   0x6495EDU
#define DEEP_SKY_BLUE      0x00BFFFU
#define DODGER_BLUE        0x1E90FFU
#define LIGHT_BLUE         0xADD8E6U
#define SKY_BLUE           0x87CEEBU
#define LIGHT_SKY_BLUE     0x87CEFAU
#define MIDNIGHT_BLUE      0x191970U
#define NAVY               0x000080U
#define DARK_BLUE          0x0000C8U
#define MEDIUM_BLUE        0x0000CDU
#define BLUE               0x0000FFU
#define ROYAL_BLUE         0x4169E1U
#define BLUE_VOILET        0x8A2BE2U
#define INDIGO             0x4B0082U
#define DARK_SLATE_BLUE    0x483D8BU
#define SLATE_BLUE         0x6A5ACDU
#define MEDIUM_SLATE_BLUE  0x7B68EEU
#define MEDIUM_PURPLE      0x9370DBU
#define DARK_MAGENTA       0x8B008BU
#define DARK_VIOLET        0x9400D3U
#define DARK_ORCHID        0x9932CCU
#define MEDIUM_ORCHID      0xBA55D3U
#define PURPLE             0x800080U
#define THISTLE            0xF5BFFFU
#define PLUM               0xDDA0DDU
#define VIOLET             0xEE82EEU
#define MAGENTA            0xFF00FFU
#define FUCHSIA            0xFF00FFU
#define ORCHID             0xDA70D6U
#define MEDIUM_VIOLET_RED  0xC71585U
#define PALE_VIOLET_RED    0xDB70B1U
#define DEEP_PINK          0xFF1493U
#define HOT_PINK           0xFF69B4U
#define LIGHT_PINK         0xFFB6C1U
#define PINK               0xFFC0CBU
#define ANTIQUE_WHITE      0xFAEBD7U
#define BEIGE              0xF5F5DCU
#define BISQUE             0xFFE4C4U
#define BLANCHED_ALMOND    0xFFEBCDU
#define WHEAT              0xF5DEB3U
#define CORN_SILK          0xFFF8DCU
#define LEMON_CHIFFON      0xFFFACDU
#define LIGHT_GOLDEN_ROD_YELLOW 0xFAFAD2U
#define LIGHT_YELLOW       0xFFFFE0U
#define SADDLE_BROWN       0x8B4513U
#define SIENNA             0xA0522DU
#define CHOCOLATE          0xD2691EU
#define PERU               0xCD853FU
#define SANDY_BROWN        0xF4A460U
#define BURLY_WOOD         0xDDBB87U
#define TAN                0xD2B48CU
#define ROSY_BROWN         0xBC8F8FU
#define MOCCASIN           0xFFE4B5U
#define NAVAJO_WHITE       0xFFDEADU
#define PEACH_PUFF         0xFFDAB9U
#define MISTY_ROSE         0xFFE4E1U
#define LAVENDER_BLUSH     0xFFF0F5U
#define LINEN              0xFAF0E6U
#define OLD_LACE           0xFDF5E6U
#define PAPAYA_WHIP        0xFFEFD5U
#define SEA_SHELL          0xFFF5EEU
#define MINT_CREAM         0xF5FFFAU
#define SLATE_GRAY         0x708090U
#define LIGHT_SLATE_GRAY   0x778899U
#define LIGHT_STEEL_BLUE   0xB0C4DEU
#define LAVENDER           0xE6E6FAU
#define FLORAL_WHITE       0xFFFAF0U
#define ALICE_BLUE         0xF0F8FFU
#define GHOST_WHITE        0xF8F8FFU
#define HONEYDEW           0xF0FFF0U
#define IVORY              0xFFFFF0U
#define AZURE              0xF0FFFFU
#define SNOW               0xFFFAFAU
#define BLACK              0x000000U
#define DIM_GRAY           0xC0C0C0U
#define GRAY               0x808080U
#define DARK_GRAY          0xA9A9A9U
#define SILVER             0xC0C0C0U
#define LIGHT_GRAY         0xD3D3D3U
#define GAINSBORO          0xDCDCDCU
#define WHITE_SMOKE        0xF5F5F5U
#define WHITE              0xFFFFFFU
#define BLACK_2            0x262926U
#define DARK_BLUE_GRAY     0x14145AU
#define BLUE_2             0x08083CU
#define BURGUNDY           0x900020U
#define GREEN_2            0x589752U
#define GRAY_2             0x558FCCU
#define GREEN_FEATHER      0x00E828U

static inline void LCD_Write_COM(uint16_t reg);
void LCD_Write_DATA_VL(uint16_t VL);
static inline void LCD_Write_DATA(uint8_t VH, uint8_t VL);
void setXY(const uint16_t x1, const uint16_t y1,
           const uint16_t x2, const uint16_t y2);
static inline void drawPixel(int32_t x, int32_t y, uint16_t color);
void ILI9327_initlcd(void);

#ifdef __cplusplus
}
#endif
#endif

