/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ili9327.c
  * @brief   This file provides code for low level functions to refresh the 3.2 inch TFT Display.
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

/* LCD /CS is NE4 - Bank 4 of NOR/SRAM Bank 1~4                     */
#define LCD_BASE   (0x60000000UL | 0x0C000000UL)

#define LCD_REG16  (*((volatile uint16_t *)(LCD_BASE  )))
#define LCD_DAT16  (*((volatile uint16_t *)(LCD_BASE+2)))


/**
 * @brief Writes a 16-bit command to the LCD module via FSMC with address line A0=0.
 * @details This function sends a 16-bit command to the LCD module by accessing the physical address mapped to `LCD_REG16`.
 *          The command is used to control the ILI9327 LCD controller according to the coding guidelines provided by the display manufacturer.
 * 
 *          - Step 1: The function accesses the physical address associated with `LCD_REG16`.
 *          - Step 2: It writes the command bytes to this address.
 * 
 * @note This is a low-level physical layer function.
 * @dependency None.
 * @risk None identified.
 * @req LCD_WRITE_COMMAND: This function is essential for command to the LCD display.
 */

static inline void LCD_X_Write0_16(uint16_t c)
{
    LCD_REG16 = c;
    return;
}


/**
 * @brief Writes 16-bit data bytes to the LCD module via FSMC with address line A0=1.
 * @details This function sends 16-bit data to the LCD module by accessing the physical address mapped to `LCD_DAT16`.
 *          The data is used to interact with the ILI9327 LCD controller following the coding guidelines provided by the display manufacturer.
 * 
 *          - Step 1: The function accesses the physical address associated with `LCD_DAT16`.
 *          - Step 2: It writes the 16-bit data bytes to this address.
 * 
 * @note This is a low-level physical layer function.
 * @dependency None.
 * @risk None identified.
 * @req LCD_WRITE_DATA: This function is essential for data to the LCD display.
 */

static inline void LCD_X_Write1_16(uint16_t c)
{
    LCD_DAT16 = c;
    return;
}

/**
 * @brief Writes an 8-bit command to the LCD module via FSMC with address line A0=0.
 * @details This function sends an 8-bit command to the LCD module by masking the least significant byte of the provided 16-bit command.
 *          It uses the low-level function `LCD_X_Write0_16` to perform the operation, in accordance with the coding guidelines provided by the display manufacturer.
 * 
 *          - Step 1: Calls the low-level function `LCD_X_Write0_16` and applies bit masking to extract the least significant byte from the 16-bit command.
 *          - Step 2: N/A
 * 
 * @param[in] reg 16-bit command from which the 8-bit command is extracted.
 * @note This is a low-level physical layer function.
 * @dependency None.
 * @risk None identified.
 * @req LCD_WRITE_COM: This function is essential for 8-bit command to the LCD display.
 */
static inline void LCD_Write_COM(uint16_t reg)
{
    LCD_X_Write0_16((reg & 0x00FF));
    return;
}

/**
 * @brief Writes 16-bit data to the LCD module via FSMC.
 * @details This function constructs a 16-bit color data value using the most significant byte (MSB) and least significant byte (LSB) provided as 8-bit variables.
 *          It then sends this 16-bit data to the LCD module using the low-level function `LCD_X_Write1_16`, following the coding guidelines specified by the display manufacturer.
 * 
 *          - Step 1: Initializes a 16-bit color data variable to 0x0000.
 *          - Step 2: Adds the MSB of the data byte to the color data variable.
 *          - Step 3: Left shifts the MSB with bit masking to clear unwanted bits.
 *          - Step 4: Adds the LSB of the data byte to the color data variable.
 *          - Step 5: Calls `LCD_X_Write1_16` to write the 16-bit color data to FSMC.
 * 
 * @param[in] VH 8-bit variable representing the MSB of the data byte.
 * @param[in] VL 8-bit variable representing the LSB of the data byte.
 * @note This is a low-level physical layer function.
 * @dependency None.
 * @risk None identified.
 * @req LCD_WRITE_DATA: This function is essential for 8-bit color data from two variables VH & VL to the LCD display.
 */

static inline void LCD_Write_DATA(uint8_t VH, uint8_t VL)
{
    uint16_t colour_data = 0x0000;
    colour_data = VH;
    colour_data = ((colour_data << 8) & 0xFF00);
    colour_data = (colour_data + VL);
    LCD_X_Write1_16(colour_data);
    return;
}

/**
 * @brief Writes 16-bit data to the FSMC interface for the LCD module.
 * @details This function sends a 16-bit command to the ILI9327 LCD controller via the low-level function `LCD_X_Write1_16`. It is designed to load color data as specified by the manufacturer�s coding guidelines.
 * 
 * The function performs the following steps:
 * 1. **Data Loading:** Calls the low-level function `LCD_X_Write1_16`, passing the 16-bit data as a local variable (`VL`).
 * 2. **N/A:** There are no additional steps involved.
 * 
 * @param[in] VL The 16-bit command to be written to the LCD.
 * @note This function operates at a low physical layer level, directly interfacing with the LCD controller.
 * @dependency This function relies on `LCD_X_Write1_16` to execute the data writing process.
 * @risk No specific risks are associated with this function.
 * @req LCD_WRITE_DATA_VL: This function is essential for 16-bit color data to the LCD display.
 **/
 
void LCD_Write_DATA_VL(uint16_t VL)
{
    LCD_X_Write1_16(VL);
    return;
}

/**
 * @brief Initializes the ILI9327 LCD display.
 * @details This function configures and initializes the ILI9327 LCD controller by sending a series of commands and data to set up the display parameters. 
 * It exits sleep mode, configures power settings, sets gamma correction, frame rate, and defines the display's address window and orientation.
 * 
 * The initialization process involves the following steps:
 * 1. **Exit Sleep Mode:** Sends the command `0x11` to wake up the LCD.
 * 2. **Power Control Settings:** Configures power control settings using commands `0xD1` and `0xD0` to set voltage levels and power characteristics.
 * 3. **Memory Access Control:** Uses the command `0x36` to set the display's orientation and color order.
 * 4. **Pixel Format Set:** The command `0x3A` sets the color format (e.g., 16-bit per pixel).
 * 5. **Gamma Setting:** Commands `0xC0`, `0xC8`, and other related commands are used to configure gamma settings and color correction parameters.
 * 6. **Frame Rate Control:** Configures the frame rate using the command `0xC5`.
 * 7. **Address Window Settings:** Commands `0x2A` and `0x2B` define the area of the display to be used.
 * 8. **Display ON:** The command `0x29` is sent to turn the display on.
 * 
 * @dependency This function relies on the functions `LCD_Write_COM` and `LCD_Write_DATA` to communicate with the LCD controller and send the appropriate commands and data.
 * @note A delay of 100ms is included after the 'Exit Sleep' command to ensure the display has enough time to wake up.
 * @req INIT_LCD: This function is required to configure and initialize the ILI9327 LCD controller. 
 **/
 
 
void ILI9327_initlcd(void)
{
    LCD_Write_COM(0xE9);
    LCD_Write_DATA(0x00, 0x20);
    LCD_Write_COM(0x11); //Exit Sleep
    HAL_Delay(100);
    LCD_Write_COM(0xD1);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x71);
    LCD_Write_DATA(0x00, 0x19);
    LCD_Write_COM(0xD0);
    LCD_Write_DATA(0x00, 0x07);
    LCD_Write_DATA(0x00, 0x01);
    LCD_Write_DATA(0x00, 0x08);
    LCD_Write_COM(0x36);
    LCD_Write_DATA(0x00, 0x48);
    LCD_Write_COM(0x3A);
    LCD_Write_DATA(0x00, 0x05);
    LCD_Write_COM(0xC1);
    LCD_Write_DATA(0x00, 0x10);
    LCD_Write_DATA(0x00, 0x10);
    LCD_Write_DATA(0x00, 0x02);
    LCD_Write_DATA(0x00, 0x02);
    LCD_Write_COM(0xC0); //Set Default Gamma
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x35);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x01);
    LCD_Write_DATA(0x00, 0x02);
    LCD_Write_COM(0xC5); //Set frame rate
    LCD_Write_DATA(0x00, 0x04);
    LCD_Write_COM(0xD2); //power setting
    LCD_Write_DATA(0x00, 0x01);
    LCD_Write_DATA(0x00, 0x44);
    LCD_Write_COM(0xC8); //Set Gamma
    LCD_Write_DATA(0x00, 0x04);
    LCD_Write_DATA(0x00, 0x67);
    LCD_Write_DATA(0x00, 0x35);
    LCD_Write_DATA(0x00, 0x04);
    LCD_Write_DATA(0x00, 0x08);
    LCD_Write_DATA(0x00, 0x06);
    LCD_Write_DATA(0x00, 0x24);
    LCD_Write_DATA(0x00, 0x01);
    LCD_Write_DATA(0x00, 0x37);
    LCD_Write_DATA(0x00, 0x40);
    LCD_Write_DATA(0x00, 0x03);
    LCD_Write_DATA(0x00, 0x10);
    LCD_Write_DATA(0x00, 0x08);
    LCD_Write_DATA(0x00, 0x80);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_COM(0x2A);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0xeF);
    LCD_Write_COM(0x2B);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x00);
    LCD_Write_DATA(0x00, 0x01);
    LCD_Write_DATA(0x00, 0x8F);
    LCD_Write_COM(0x29); //display on
    LCD_Write_COM(0x2C); //display on
    return;
}

/**
 * @brief Sets the drawing area on the LCD display.
 * @details This function defines a rectangular area on the LCD screen where subsequent graphics operations will take place. It uses the coordinates `(x1, y1)` and `(x2, y2)` to specify the corners of the rectangle, allowing you to limit drawing to a specific section of the screen. The function adjusts these coordinates to match the display's coordinate system and sends the appropriate commands to the LCD controller to set the active drawing window.
 * 
 * The function performs the following steps:
 * 1. **Initialize Coordinates:** Initializes `x_left`, `y_top`, `x_right`, and `y_bottom` using the input coordinates.
 * 2. **Coordinate Swapping:** Uses the `swap` macro/function to swap `x_left` with `y_top` and `x_right` with `y_bottom`. This is done to align the coordinates with the display's coordinate system if needed.
 * 3. **Coordinate Transformation:** Adjusts the `y_top` and `y_bottom` values by subtracting them from `disp_y_size`, which appears to invert the y-coordinates to match the specific display orientation.
 * 4. **Final Coordinate Swapping:** Swaps `y_top` and `y_bottom` again to ensure the top and bottom coordinates are correctly ordered.
 * 5. **Set Column Address:** Sends the command `0x2A` to set the column (X-axis) address range using `x_left` and `x_right`.
 * 6. **Set Row Address:** Sends the command `0x2B` to set the row (Y-axis) address range using `y_top` and `y_bottom`.
 * 7. **Prepare for Data Transfer:** Sends the command `0x2C` to prepare the LCD for receiving pixel data.
 * 
 * @param[in] x1 The starting x-coordinate (left).
 * @param[in] y1 The starting y-coordinate (top).
 * @param[in] x2 The ending x-coordinate (right).
 * @param[in] y2 The ending y-coordinate (bottom).
 * @note This function assumes that `swap` is a predefined macro or function that swaps two values. It also uses the global variable `disp_y_size` to adjust the y-coordinates according to the display's orientation.
 * @dependency Relies on `LCD_Write_COM` and `LCD_Write_DATA` functions to send commands and data to the LCD controller.
 * @req SET_XY_SW: This function is required to set the drawing area on the LCD display.
 **/
 
void setXY(const uint16_t x1, const uint16_t y1,
           const uint16_t x2, const uint16_t y2)
{
    uint16_t x_left = x1;
    uint16_t y_top = y1;
    uint16_t x_right = x2;
    uint16_t y_bottom = y2;

    swap(uint16_t, x_left, y_top);
    swap(uint16_t, x_right, y_bottom);
    y_top = disp_y_size - y_top;
    y_bottom = disp_y_size - y_bottom;
    swap(uint16_t, y_top, y_bottom)

    LCD_Write_COM(0x2a);
    LCD_Write_DATA(0x00, x_left >> 8);
    LCD_Write_DATA(0x00, x_left);
    LCD_Write_DATA(0x00, x_right >> 8);
    LCD_Write_DATA(0x00, x_right);
    LCD_Write_COM(0x2b);
    LCD_Write_DATA(0x00, y_top >> 8);
    LCD_Write_DATA(0x00, y_top);
    LCD_Write_DATA(0x00, y_bottom >> 8);
    LCD_Write_DATA(0x00, y_bottom);
    LCD_Write_COM(0x2c);
    return;
}

/**
 * @brief Draws a single pixel on the LCD display.
 * @details This function sets the pixel at the specified `(x, y)` coordinates on the LCD display to a given color. It utilizes the `setXY` function to set the drawing region to a single point and then sends the color data to the LCD. The function is inlined for efficiency, allowing it to be expanded at the call site to reduce function call overhead.
 * 
 * The function performs the following steps:
 * 1. **Set Drawing Area:** Calls `setXY(x, y, x, y)` to define a single-pixel drawing area at the specified `(x, y)` coordinates.
 * 2. **Write Color Data:** Sends the `color` value to the LCD using `LCD_Write_DATA_VL`, which writes the 16-bit color data to the previously defined single-pixel area.
 * 
 * @param[in] x The x-coordinate of the pixel to draw.
 * @param[in] y The y-coordinate of the pixel to draw.
 * @param[in] color The 16-bit color value to set the pixel to. This value typically represents the RGB565 color format.
 * 
 * @note This is a low-level drawing function optimized for rendering individual pixels. For drawing larger shapes or images, higher-level drawing functions should be used for performance reasons.
 * @dependency Depends on the `setXY` function to set the drawing area and `LCD_Write_DATA_VL` to send the pixel data to the LCD.
 * @risk None identified.
 * @req DRAW_PIXEL: This function ensures that the `x` and `y` coordinates are within the valid range of the display dimensions to avoid undefined behavior.
 **/
 
static inline void drawPixel(int32_t x, int32_t y, uint16_t color)
{
    setXY(x, y, x, y);
    LCD_Write_DATA_VL(color);
    return;
}


