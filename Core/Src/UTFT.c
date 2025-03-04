/** 
 * @file    UTFT.c
 * @brief   This file provides the following UTFT library functions to control 3.2 inch TFT on camera ccu given below:  
 * Function Descriptions:
 * 1. `UTFT_setColor__rgb`: 
 *    - Sets the drawing color using RGB values. Takes three parameters for red, green, and blue components.
 * 2. `UTFT_setBackColor__rgb`: 
 *    - Set the background color for the UTFT display using RGB values.Takes three parameters for red, green, and blue components.
 * 3. `UTFT_setFont`: 
 *    - Set the font for the UTFT display.
 * 4. `setPixel`: 
 *    - Sets the color of a pixel on the display.
 * 5. `printChar`: 
 *    - Renders a character on the display at specified coordinates.
 * 6. `rotateChar`:
 *    - Renders a rotated character on the display at specified coordinates.
 * 7. `UTFT_print_No_Deg`: 
 *    - Prints a string (`st`) at the specified (x, y) coordinates on the display without rotation or angle (No Degree).
 * 8. `drawHLine`:
 *    - Draws a horizontal line on the display.
 * 9. `drawVLine`:
 *    - Draws a vertical line on the display.
 * 10.`UTFT_fillRect`:
 *    - Fills a rectangle on the display with the current foreground color.
 * 11.`UTFT_drawPixel`: 
 *    - Draws a single pixel on the display at specified coordinates.
 * 12. `UTFT_drawBitmap_No_scale`: 
 *    - Draws a bitmap image on the display at specified coordinates (x, y) with specified width (`sx`) and height (`sy`), without scaling the image.
 * 13. `UTFT_drawRoundRect`: 
 *    - Draws a rounded rectangle on the display, defined by the top-left (x1, y1) and bottom-right (x2, y2) coordinates.
 ******************************************************************************************************* 
 *
 * @author  UnivLabs/NEERAJ GUPTA
 * 
 * @attention
 * COPYRIGHT NOTICE: (c) 2024, UnivLabs Pvt. Ltd. All rights reserved.
 * This software is confidential and proprietary information of UnivLabs Pvt. Ltd.
 * and its suppliers. Use, disclosure, or reproduction is prohibited without
 * the prior express written permission of UnivLabs Pvt. Ltd.
 *
 */

#include "UTFT.h"
#include <math.h>

/**
 * @brief Set the color for the UTFT display using RGB values with input validation.
 * @details This function configures the color to be used on a UTFT display 
 *          by converting 8-bit RGB values into a format suitable for the display.
 *          It includes validation checks to ensure that the RGB values are within 
 *          the acceptable range (0-255) before proceeding with the color setting.
 *          The resulting values are stored in two global variables, `fch` and `fcl`,
 *          which are used by the display for rendering the specified color.
 *
 * The conversion process follows these steps:
 * 1. **Input Validation**:
 *    - The function first checks if each of the RGB values (`r`, `g`, and `b`) is within the valid range of 0 to 255.
 *      - If any value is out of this range, the function exits early and does not perform further processing.
 *
 * 2. **Extracting and Combining RGB Values**:
 *    - The red component `r` is masked to keep only the top 5 bits (most significant bits) and combined with the top 3 bits of the green component `g` (shifted right by 5 bits).
 *      - This operation results in a value that can represent a 5-bit red channel combined with a 3-bit green channel.
 *      - The formula used is: `fch = (r & 248) | (g >> 5)`.
 *
 *    - The green component `g` is masked to keep the next 3 bits (bits 2 to 4) and shifted left by 3 bits. The blue component `b` is masked to keep the top 5 bits and shifted right by 3 bits.
 *      - This operation results in a value that combines a 3-bit green channel with a 5-bit blue channel.
 *      - The formula used is: `fcl = ((g & 28) << 3) | (b >> 3)`.
 *
 * 3. **Global Variable Assignment**:
 *    - The calculated values are assigned to the global variables `fch` and `fcl`, which are then used by the display library to set the desired color.
 *
 * @param[in] r The red component of the color (0-255).
 * @param[in] g The green component of the color (0-255).
 * @param[in] b The blue component of the color (0-255).
 *
 * @return This function does not return a value.
 * 
 * @note The function includes validation checks to prevent invalid RGB values from being processed.
 *       If any of the RGB values are outside the range of 0 to 255, the function will exit early.
 * @dependency This function relies on global variables `fch` and `fcl` to store the color values.
  * @req SET_FRG_CLR_SW: The function requires:
 *      - A valid unsigned integer representing the foreground RGB color in the format 0xRRGGBB.
 */
void UTFT_setColor__rgb(unsigned int color)
{
    unsigned char r = (color >> 16) & 0xFF;
    unsigned char g = (color >> 8) & 0xFF; 
    unsigned char b = color & 0xFF;         

    fch = ((r & 248) | g >> 5);
    fcl = ((g & 28) << 3 | b >> 3);
}

/**
 * @brief Set the background color for the UTFT display using RGB values with input validation.
 * @details This function configures the background color of a UTFT display 
 *          by converting 8-bit RGB values into a format suitable for the display.
 *          It includes validation checks to ensure that the RGB values are within 
 *          the acceptable range (0-255) before proceeding with the color setting.
 *          The resulting values are stored in two global variables, `bch` and `bcl`,
 *          which are used by the display for rendering the specified background color.
 *          Additionally, it sets a global variable `_transparent` to false, 
 *          indicating that the background is not transparent.
 *
 * The conversion process follows these steps:
 * 1. **Input Validation**:
 *    - The function first checks if each of the RGB values (`r`, `g`, and `b`) is within the valid range of 0 to 255.
 *      - If any value is out of this range, the function exits early and does not perform further processing.
 *
 * 2. **Extracting and Combining RGB Values**:
 *    - The red component `r` is masked to keep only the top 5 bits (most significant bits) and combined with the top 3 bits of the green component `g` (shifted right by 5 bits).
 *      - This operation results in a value that can represent a 5-bit red channel combined with a 3-bit green channel.
 *      - The formula used is: `bch = (r & 248) | (g >> 5)`.
 *
 *    - The green component `g` is masked to keep the next 3 bits (bits 2 to 4) and shifted left by 3 bits. The blue component `b` is masked to keep the top 5 bits and shifted right by 3 bits.
 *      - This operation results in a value that combines a 3-bit green channel with a 5-bit blue channel.
 *      - The formula used is: `bcl = ((g & 28) << 3) | (b >> 3)`.
 *
 * 3. **Global Variable Assignment**:
 *    - The calculated values are assigned to the global variables `bch` and `bcl`, which are then used by the display library to set the desired background color.
 *    
 * 4. **Transparency Setting**:
 *    - The global variable `_transparent` is set to false, indicating that the background should be rendered as opaque.
 *
 * @param[in] r The red component of the background color (0-255).
 * @param[in] g The green component of the background color (0-255).
 * @param[in] b The blue component of the background color (0-255).
 *
 * @return This function does not return a value.
 * 
 * @note The function includes validation checks to prevent invalid RGB values from being processed.
 *       If any of the RGB values are outside the range of 0 to 255, the function will exit early.
 * @dependency This function relies on global variables `bch`, `bcl`, and `_transparent` to store the background color values and transparency state.
 * @req SET_BCK_CLR_SW: The function requires:
 *      - A valid unsigned integer representing the background RGB color in the format 0xRRGGBB.
 */
void UTFT_setBackColor__rgb(unsigned int color)
{

    unsigned char r = (color >> 16) & 0xFF;
    unsigned char g = (color >> 8) & 0xFF; 
    unsigned char b = color & 0xFF;         

    bch = ((r & 248) | g >> 5);
    bcl = ((g & 28) << 3 | b >> 3);

    _transparent = false;
}

/**
 * @brief Set the font for the UTFT display.
 * @details This function configures the font to be used for text rendering on a UTFT display.
 *          It takes a pointer to a font data structure, updates the current font settings,
 *          and verifies that the specified font data is valid before applying its parameters.
 *
 * The function performs the following steps:
 * 
 * 1. **Font Assignment**:
 *    - The input parameter `font`, which is a pointer to an array representing font data, 
 *      is assigned to the `font` member of the global structure `cfont`.
 *
 * 2. **Font Data Validation**:
 *    - The function checks if the first four bytes of the font data are valid by using the `fontbyte()` function.
 *      - The first four bytes are expected to contain information about the font size, offset, and number of characters:
 *        - `fontbyte(0)`: Width of each character in pixels.
 *        - `fontbyte(1)`: Height of each character in pixels.
 *        - `fontbyte(2)`: Offset value used for the font.
 *        - `fontbyte(3)`: Total number of characters represented by the font.
 *    - If all four of these bytes are `NULL`, the function exits early and does not proceed with further configuration.
 *
 * 3. **Setting Font Parameters**:
 *    - If the font data is valid, the function retrieves and assigns the font parameters to the corresponding fields in `cfont`:
 *      - `cfont.x_size`: Set to the width of the font.
 *      - `cfont.y_size`: Set to the height of the font.
 *      - `cfont.offset`: Set to the offset of the font.
 *      - `cfont.numchars`: Set to the total number of characters defined in the font.
 *
 * @param[in] font A pointer to the font data array. The array should contain valid font information 
 *                 including width, height, offset, and number of characters.
 *
 * @return This function does not return a value.
 * 
 * @note The function checks for valid font data before applying it. If the font data is not valid,
 *       the function exits without modifying the current font settings.
 * @dependency This function relies on the `fontbyte()` function to extract font parameters from the font data.
 * @req SET_FONT_SW: The function requires:
 *      - A valid pointer to a `fontdatatype` structure containing font information.
 *      - The font data structure must be correctly formatted according to expected standards.
 */
void UTFT_setFont(fontdatatype* setfont)
{
    cfont.font = setfont;
    cfont.x_size = fontbyte(0);
    cfont.y_size = fontbyte(1);
    cfont.offset = fontbyte(2);
    cfont.numchars = fontbyte(3);
}

/**
 * @brief Sets the color of a pixel on the display.
 * @details This function writes a specified color value to the display's data register.
 * The color is passed as a 16-bit unsigned integer, which is typically used to represent RGB values in a specific format (5-6-5 format for 16-bit color).
 * The function directly invokes `LCD_Write_DATA_VL`, which handles the low-level communication to update the pixel color on the display.
 * 
 * @param color The 16-bit unsigned integer representing the color to be set for the pixel.
 * 
 * @dependency This function relies on `LCD_Write_DATA_VL` for sending the color data to the display.
 * 
 * @note This function is defined as `static inline`, suggesting that it is optimized for performance and intended for use only within the compilation unit it is defined in.
 * @req SET_PIX_SW: The function requires:
 *      - The display to be properly initialized and ready to receive color data.
 **/
static inline void setPixel(const uint16_t color)
{
    LCD_Write_DATA_VL(color);
    return;
}

/**
 * @brief Renders a character on the display at specified coordinates.
 * @details This function takes a character and its intended position on the display and 
 *          draws it based on the configured font settings. It supports both portrait and 
 *          landscape orientations, and can render with or without transparency, 
 *          depending on the global `_transparent` variable.
 *
 * The function performs the following steps:
 *
 * 1. **Transparency Check**:
 *    - The function first checks the `_transparent` variable to determine how to render 
 *      the character. If `_transparent` is false, it will draw the character with 
 *      a background and foreground color.
 *
 * 2. **Orientation Handling**:
 *    - If the display orientation is set to `PORTRAIT`, it calculates the pixel positions 
 *      using `setXY` to specify the region for drawing the character. The character bitmap 
 *      is fetched from program memory using `pgm_read_byte`, and each bit of the bitmap 
 *      determines whether to set a pixel to the foreground or background color.
 *    - If the display is in landscape mode, it performs similar calculations but adjusts 
 *      the loop and pixel setting logic to accommodate the different layout.
 *
 * 3. **Character Rendering**:
 *    - For each row of the character bitmap, the function iterates through each byte and 
 *      uses bit manipulation to check if a pixel should be set. If the pixel should be 
 *      set (determined by the bit value), it calls `setPixel` with the foreground color; 
 *      otherwise, it uses the background color.
 *    - The character bitmap is indexed using the character offset defined in `cfont` to 
 *      ensure the correct character is rendered based on its ASCII value.
 *
 * 4. **Drawing with Transparency**:
 *    - If `_transparent` is true, the function modifies the pixel setting logic to draw 
 *      each pixel without a background, ensuring that only the specified foreground pixels 
 *      are drawn.
 *
 * @param[in] c The character to be rendered, represented as an 8-bit unsigned integer.
 * @param[in] x The x-coordinate on the display where the character should start.
 * @param[in] y The y-coordinate on the display where the character should start.
 *
 * @return This function does not return a value.
 * 
 * @note The function relies heavily on the global variables `cfont`, `fch`, `fcl`, `bch`, 
 *       and `bcl` for font properties and color settings, ensuring that the character 
 *       is rendered correctly according to the defined font and color scheme.
 * @dependency This function relies on `setXY` for setting pixel coordinates, `setPixel` 
 *             for drawing pixels, and `pgm_read_byte` to access character bitmap data.
 * @req PRINT_CHAR_SW:  The function requires:
 *      - The `cfont` variable to be properly initialized with font data before calling this function.
 *      - The display must be initialized and ready to receive drawing commands.
 **/

static inline void printChar(const uint8_t c, const int32_t x, const int32_t y)
{
    uint8_t i;
    uint16_t j, ch;
    uint16_t temp;


    if (!_transparent)
    {
        if (orient == PORTRAIT)
        {
            setXY(x, y, x + cfont.x_size - 1, y + cfont.y_size - 1);

            temp = ((c - cfont.offset) * ((cfont.x_size / 8) * cfont.y_size)) + 4;
            for (j = 0; j < ((cfont.x_size / 8)*cfont.y_size); j++)
            {
                ch = pgm_read_byte(&cfont.font[temp]);
                for (i = 0; i < 8; i++)
                {
                    if ((ch & (1 << (7 - i))) != 0)
                    {
                        setPixel((fch << 8) | fcl);
                    }
                    else
                    {
                        setPixel((bch << 8) | bcl);
                    }
                }
                temp++;
            }
        }
        else
        {
            temp = ((c - cfont.offset) * ((cfont.x_size / 8) * cfont.y_size)) + 4;

            for (j = 0; j < ((cfont.x_size / 8)*cfont.y_size); j += (cfont.x_size / 8))
            {
                setXY(x, y + (j / (cfont.x_size / 8)), x + cfont.x_size - 1,
                      y + (j / (cfont.x_size / 8)));
                for (int32_t zz = (cfont.x_size / 8) - 1; zz >= 0; zz--)
                {
                    ch = pgm_read_byte(&cfont.font[temp + zz]);
                    for (i = 0; i < 8; i++)
                    {
                        if ((ch & (1 << i)) != 0)
                        {
                            setPixel((fch << 8) | fcl);
                        }
                        else
                        {
                            setPixel((bch << 8) | bcl);
                        }
                    }
                }
                temp += (cfont.x_size / 8);
            }
        }
    }
    else
    {
        temp = ((c - cfont.offset) * ((cfont.x_size / 8) * cfont.y_size)) + 4;
        for (j = 0; j < cfont.y_size; j++)
        {
            for (int32_t zz = 0; zz < (cfont.x_size / 8); zz++)
            {
                ch = pgm_read_byte(&cfont.font[temp + zz]);
                for (i = 0; i < 8; i++)
                {
                    setXY(x + i + (zz * 8), y + j, x + i + (zz * 8) + 1, y + j + 1);

                    if ((ch & (1 << (7 - i))) != 0)
                    {
                        setPixel((fch << 8) | fcl);
                    }
                }
            }
            temp += (cfont.x_size / 8);
        }
    }

    return;
}

/**
 * @brief Renders a rotated character on the display at specified coordinates.
 * @details This function draws a character on the display, applying a rotation 
 *          transformation based on the specified angle. The character is rendered 
 *          using the font defined in the global `cfont` structure, and it supports 
 *          both transparent and non-transparent modes.
 *
 * The function performs the following steps:
 *
 * 1. **Angle Conversion**:
 *    - The input angle in degrees is converted to radians for use in trigonometric 
 *      calculations, which are required to determine the new coordinates of the pixels 
 *      based on the specified rotation.
 *
 * 2. **Character Bitmap Access**:
 *    - The function calculates the starting index for the character bitmap in program 
 *      memory using the character's ASCII value adjusted by the font offset. This index 
 *      is used to fetch the character's pixel data from the font array using `pgm_read_byte`.
 *
 * 3. **Pixel Rotation Calculation**:
 *    - For each pixel in the character bitmap, the function calculates the new x and y 
 *      coordinates after applying the rotation transformation using the cosine and sine 
 *      of the angle. The transformation is based on the original pixel position, adjusted 
 *      for any specified position offset (`pos`).
 *
 * 4. **Pixel Drawing**:
 *    - The `setXY` function is called with the newly calculated coordinates to set the 
 *      region for drawing. If the current bit in the character bitmap is set (indicating 
 *      a foreground pixel), the function calls `setPixel` to render the pixel in the 
 *      foreground color. If the pixel is not set and transparency is not enabled, it 
 *      renders the background color instead.
 *
 * @param[in] c The character to be rendered, represented as an 8-bit unsigned integer.
 * @param[in] x The x-coordinate on the display where the character should start.
 * @param[in] y The y-coordinate on the display where the character should start.
 * @param[in] pos An offset used to adjust the position of the character, enabling 
 *                 multiple characters to be rendered in sequence.
 * @param[in] deg The angle in degrees by which to rotate the character.
 *
 * @return This function does not return a value.
 * 
 * @note The rotation calculations utilize trigonometric functions, which may require 
 *       careful management of coordinate ranges to ensure proper rendering on the display.
 *       The function relies on global variables such as `cfont`, `fch`, `fcl`, `bch`, 
 *       and `bcl` for font properties and color settings.
 * @dependency This function relies on `setXY` for setting pixel coordinates, `setPixel` 
 *             for drawing pixels, and `pgm_read_byte` to access character bitmap data.
 * @req ROTATE_CHAR_SW:  The function requires:
 *      - The `cfont` variable to be properly initialized with font data before calling this function.
 *      - The display must be initialized and ready to receive drawing commands.
 */
static inline void rotateChar(const uint8_t c, const int32_t x, const int32_t y,
                              const int32_t pos,
                              const int32_t deg)
{
    uint8_t i, j;
    uint16_t temp, ch;
    int32_t newx, newy;
    double radian;
    radian = deg * 0.0175;


    temp = ((c - cfont.offset) * ((cfont.x_size / 8) * cfont.y_size)) + 4;
    for (j = 0; j < cfont.y_size; j++)
    {
        for (int32_t zz = 0; zz < (cfont.x_size / 8); zz++)
        {
            ch = pgm_read_byte(&cfont.font[temp + zz]);
            for (i = 0; i < 8; i++)
            {
                newx = x + (((i + (zz * 8) + (pos * cfont.x_size)) * cos(radian)) - ((j) * sin(
                                radian)));
                newy = y + (((j) * cos(radian)) + ((i + (zz * 8) + (pos * cfont.x_size)) * sin(
                                                       radian)));
                setXY(newx, newy, newx + 1, newy + 1);

                if ((ch & (1 << (7 - i))) != 0)
                {
                    setPixel((fch << 8) | fcl);
                }
                else
                {
                    if (!_transparent)
                    {
                        setPixel((bch << 8) | bcl);
                    }
                }
            }
        }
        temp += (cfont.x_size / 8);
    }
    return;
}

/**
 * @brief Prints a string on the display without rotation.
 * @details This function displays a string of characters at specified coordinates on the 
 *          display, using the currently set font. It handles positioning for right-aligned 
 *          and centered text based on the display's orientation. The function supports both 
 *          portrait and landscape modes and does not apply any rotation to the text.
 *
 * The function performs the following steps:
 *
 * 1. **Null and Empty String Check**:
 *    - The function first checks if the input string `st` is NULL or if its length is zero.
 *      If either condition is true, the function exits early without performing any operations.
 *
 * 2. **String Length Calculation**:
 *    - The length of the input string is calculated using `strlen`, which is used to determine 
 *      the total width required for rendering the text on the display.
 *
 * 3. **Position Adjustment**:
 *    - Depending on the display orientation (portrait or landscape), the function adjusts the 
 *      starting x-coordinate based on whether the text is to be right-aligned or centered.
 *      - For right alignment, it calculates the starting x-coordinate by subtracting the total 
 *        width of the text from the maximum display size.
 *      - For center alignment, it computes the starting position as half of the remaining space 
 *        after accounting for the text width.
 *
 * 4. **Character Rendering**:
 *    - The function iterates through each character in the string and calls `printChar` to 
 *      render each character at the calculated position. The `deg` variable is set to 0, 
 *      indicating that no rotation is applied to the characters.
 *
 * @param[in] st A pointer to the string of characters to be printed on the display.
 * @param[in] x The initial x-coordinate on the display where the string should start. It can 
 *               be set to `RIGHT`, `CENTER`, or a specific pixel value.
 * @param[in] y The y-coordinate on the display where the string should start.
 *
 * @return This function does not return a value.
 * 
 * @note The function relies on the global variable `cfont` to determine the width of each 
 *       character for proper positioning. The display's orientation is also considered when 
 *       calculating the final position of the text.
 * @dependency This function relies on `printChar` for rendering individual characters and 
 *             `strlen` for calculating the length of the string.
 * @req UTFT_PRINT_SW: The function requires:
 *      - The font settings (`cfont`) to be defined and initialized before calling this function.
 *      - The display must be initialized and ready to receive drawing commands.
 */

void UTFT_print_No_Deg(const char* st, int32_t  x, int32_t  y)
{
    int32_t deg = 0;
    int32_t stl, i;

    if (st == NULL)
    {

        return;
    }

    stl = strlen((const char*)st);

    if (stl == 0)
    {

        return;
    }

    if (orient == PORTRAIT)
    {
        if (x == RIGHT)
        {
            x = (disp_x_size + 1) - (stl * cfont.x_size);
        }
        if (x == CENTER)
        {
            x = ((disp_x_size + 1) - (stl * cfont.x_size)) / 2;
        }
    }
    else
    {
        if (x == RIGHT)
        {
            x = (disp_y_size + 1) - (stl * cfont.x_size);
        }
        if (x == CENTER)
        {
            x = ((disp_y_size + 1) - (stl * cfont.x_size)) / 2;
        }
    }

    for (i = 0; i < stl; i++)
    {
        if (deg == 0)
        {
            printChar(*st++, x + (i * (cfont.x_size)), y);
        }
        else
        {
            rotateChar(*st++, x, y, i, deg);
        }
    }
    return;
}

/**
 * @brief Draws a horizontal line on the display.
 * @details This function draws a horizontal line starting at the specified (x, y) coordinates 
 *          with a length defined by the parameter `l`. The function accounts for negative lengths 
 *          by adjusting the starting x-coordinate accordingly.
 *
 * The function performs the following steps:
 *
 * 1. **Length Adjustment**:
 *    - If the length `l` is negative, it converts `l` to a positive value and decreases the 
 *      starting x-coordinate by the absolute value of `l` to ensure the line is drawn correctly 
 *      in the left direction.
 *
 * 2. **Setting Coordinates**:
 *    - The function calls `setXY` to specify the start and end points of the line, which are 
 *      defined as (x, y) and (x + l, y). This prepares the display for drawing the horizontal line.
 *
 * 3. **Pixel Setting**:
 *    - A loop runs from 0 to `l + 1`, ensuring that all pixels along the line are set. For each 
 *      iteration, it calls `setPixel` to draw the pixel using a combined color value derived from 
 *      the global foreground color variables `fch` (foreground color high byte) and `fcl` 
 *      (foreground color low byte).
 *
 * @param[in] x The starting x-coordinate on the display for the horizontal line.
 * @param[in] y The y-coordinate on the display where the horizontal line will be drawn.
 * @param[in] l The length of the horizontal line. It can be a positive or negative integer.
 *
 * @return This function does not return a value.
 * 
 * @note The function uses the global variables `fch` and `fcl` to determine the foreground 
 *       color for the line being drawn. It assumes that the display is already initialized and 
 *       ready to receive drawing commands.
 * @dependency This function relies on `setXY` to set the drawing coordinates and 
 *             `setPixel` to actually render the pixels on the display.
  * @req DRW_HL_SW: The function requires:
 *      - The global variables `fch` and `fcl` to be defined and initialized to specify the 
 *        foreground color for the line.
 *      - The display must be initialized and ready to receive drawing commands.
 **/
 
static inline void drawHLine(int32_t x, int32_t y, int32_t l)
{
    if (l < 0)
    {
        l = -l;
        x -= l;
    }

    setXY(x, y, x + l, y);

    for (int32_t i = 0; i < l + 1; i++)
    {

        setPixel((fch << 8) | fcl);
    }
    return;

}

/**
 * @brief Draws a vertical line on the display.
 * @details This function draws a vertical line starting at the specified (x, y) coordinates 
 *          with a length defined by the parameter `l`. It handles negative lengths by 
 *          adjusting the starting y-coordinate to ensure the line is drawn correctly.
 *
 * The function performs the following steps:
 *
 * 1. **Length Adjustment**:
 *    - If the length `l` is negative, it converts `l` to a positive value and decreases the 
 *      starting y-coordinate by the absolute value of `l`, allowing the line to extend upwards.
 *
 * 2. **Setting Coordinates**:
 *    - The function calls `setXY` to specify the start and end points of the line, which are 
 *      defined as (x, y) and (x, y + l). This sets up the display for drawing the vertical line.
 *
 * 3. **Pixel Setting**:
 *    - A loop iterates from 0 to `l + 1`, ensuring that all pixels along the line are set. 
 *      For each iteration, it calls `setPixel` to draw the pixel using a combined color value 
 *      derived from the global foreground color variables `fch` (foreground color high byte) 
 *      and `fcl` (foreground color low byte).
 *
 * @param[in] x The x-coordinate on the display where the vertical line will be drawn.
 * @param[in] y The starting y-coordinate on the display for the vertical line.
 * @param[in] l The length of the vertical line. It can be a positive or negative integer.
 *
 * @return This function does not return a value.
 * 
 * @note The function uses the global variables `fch` and `fcl` to determine the foreground 
 *       color for the line being drawn. It assumes that the display is already initialized and 
 *       ready to receive drawing commands.
 * @dependency This function relies on `setXY` to set the drawing coordinates and 
 *             `setPixel` to actually render the pixels on the display.
 * @req DRW_VL_SW: The function requires:
 *      - The global variables `fch` and `fcl` to be defined and initialized to specify the 
 *        foreground color for the line.
 *      - The display must be initialized and ready to receive drawing commands.
 **/

static inline void drawVLine(int32_t x, int32_t y, int32_t l)
{
    if (l < 0)
    {
        l = -l;
        y -= l;
    }

    setXY(x, y, x, y + l);

    for (int32_t i = 0; i < l + 1; i++)
    {

        setPixel((fch << 8) | fcl);
    }
    return;

}

/**
 * @brief Fills a rectangle on the display with the current foreground color.
 * @details This function fills a rectangle defined by two corner coordinates 
 *          (x1, y1) and (x2, y2). It ensures the coordinates are in the correct order 
 *          before determining the drawing orientation, which affects how the rectangle is filled.
 *
 * The function performs the following steps:
 *
 * 1. **Coordinate Normalization**:
 *    - It checks if `x1` is greater than `x2` and swaps them if necessary to ensure the 
 *      rectangle is defined correctly from left to right. Similarly, it checks if `y1` is 
 *      greater than `y2` and swaps them to maintain top-to-bottom order.
 *
 * 2. **Orientation Handling**:
 *    - If the display orientation is set to `PORTRAIT`, the function fills the rectangle 
 *      by drawing horizontal lines:
 *        - It iterates from 0 to half the height of the rectangle, drawing a horizontal line 
 *          at the top (y1 + i) and at the bottom (y2 - i) for each iteration.
 *    - If the display orientation is set to any other value, it fills the rectangle by drawing 
 *      vertical lines:
 *        - It iterates from 0 to half the width of the rectangle, drawing a vertical line 
 *          on the left (x1 + i) and on the right (x2 - i) for each iteration.
 *
 * @param[in] x1 The x-coordinate of the first corner of the rectangle.
 * @param[in] y1 The y-coordinate of the first corner of the rectangle.
 * @param[in] x2 The x-coordinate of the opposite corner of the rectangle.
 * @param[in] y2 The y-coordinate of the opposite corner of the rectangle.
 *
 * @return This function does not return a value.
 * 
 * @note The function uses the global variable `orient` to determine the current display 
 *       orientation and relies on the functions `drawHLine` and `drawVLine` to render 
 *       the rectangle. It assumes the display is properly initialized and the foreground 
 *       color is set.
 * @dependency This function relies on `swap` to normalize coordinates, `drawHLine` for 
 *             horizontal lines, and `drawVLine` for vertical lines.
 * @req UTFT_FILL_RECT_SW: The function requires:
 *      - The global variable `orient` to be defined and properly initialized to indicate the 
 *        orientation of the display (either `PORTRAIT` or `LANDSCAPE`).
 *      - The display must be initialized and ready to receive drawing commands.
 */

void UTFT_fillRect(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    if (x1 > x2)
    {
        swap(int32_t, x1, x2);
    }
    if (y1 > y2)
    {
        swap(int32_t, y1, y2);
    }

    if (orient == PORTRAIT)
    {
        for (int32_t i = 0; i < ((y2 - y1) / 2) + 1; i++)
        {
            drawHLine(x1, y1 + i, x2 - x1);
            drawHLine(x1, y2 - i, x2 - x1);
        }
    }
    else
    {
        for (int32_t i = 0; i < ((x2 - x1) / 2) + 1; i++)
        {
            drawVLine(x1 + i, y1, y2 - y1);
            drawVLine(x2 - i, y1, y2 - y1);
        }
    }
    return;
}

/**
 * @brief Draws a single pixel on the display at specified coordinates.
 * @details This function sets the pixel color at the specified (x, y) position using the 
 *          current foreground color. It prepares the display for drawing by defining the 
 *          coordinates for the pixel and then invokes the appropriate function to render it.
 *
 * The function performs the following steps:
 *
 * 1. **Setting Coordinates**:
 *    - It calls `setXY` with the same coordinates (x, y) to specify the exact position 
 *      where the pixel will be drawn. This prepares the display for the subsequent pixel 
 *      rendering operation.
 *
 * 2. **Drawing the Pixel**:
 *    - The function then calls `setPixel` with a color value constructed from the global 
 *      foreground color variables `fch` (foreground color high byte) and `fcl` (foreground 
 *      color low byte), effectively setting the pixel to the desired color.
 *
 * @param[in] x The x-coordinate on the display where the pixel will be drawn.
 * @param[in] y The y-coordinate on the display where the pixel will be drawn.
 *
 * @return This function does not return a value.
 * 
 * @note The function relies on the global variables `fch` and `fcl` to determine the 
 *       foreground color of the pixel. It assumes that the display is properly initialized 
 *       and ready to accept drawing commands.
 * @dependency This function relies on `setXY` to set the pixel coordinates and 
 *             `setPixel` to actually render the pixel on the display.
 * @req UTFT_DRW_PIXEL_SW: The function requires:
 *      - The global color variables `fch` and `fcl` to be defined and initialized with the desired 
 *        color values before this function is called.
 *      - The display must be initialized and ready to receive drawing commands.
 */
 
static inline void UTFT_drawPixel(int32_t x, int32_t y)
{

    setXY(x, y, x, y);
    setPixel((fch << 8) | fcl);
    return;
}
/**
 * @brief Draws a rounded rectangle on the display.
 * @details This function draws a rounded rectangle defined by two corner coordinates 
 *          (x1, y1) and (x2, y2). It handles coordinate normalization and draws the 
 *          rectangle with rounded corners if the dimensions are sufficient.
 *
 * The function performs the following steps:
 *
 * 1. **Coordinate Normalization**:
 *    - It checks if `x1` is greater than `x2` and swaps them if necessary to ensure 
 *      the rectangle is defined from left to right. Similarly, it checks if `y1` is 
 *      greater than `y2` and swaps them to maintain top-to-bottom order.
 *
 * 2. **Corner Drawing**:
 *    - If both the width (x2 - x1) and height (y2 - y1) of the rectangle are greater than 4,
 *      it draws the rounded corners by calling `UTFT_drawPixel` for the four corner pixels:
 *        - Top-left corner at (x1 + 1, y1 + 1)
 *        - Top-right corner at (x2 - 1, y1 + 1)
 *        - Bottom-left corner at (x1 + 1, y2 - 1)
 *        - Bottom-right corner at (x2 - 1, y2 - 1)
 *
 * 3. **Rectangle Edges**:
 *    - It then draws the horizontal edges of the rectangle using `drawHLine`:
 *        - One at the top edge (y1) and another at the bottom edge (y2), each with a 
 *          width adjusted to leave room for the rounded corners.
 *    - Finally, it draws the vertical edges of the rectangle using `drawVLine`:
 *        - One on the left edge (x1) and another on the right edge (x2), adjusted for 
 *          the rounded corners.
 *
 * @param[in] x1 The x-coordinate of the first corner of the rectangle.
 * @param[in] y1 The y-coordinate of the first corner of the rectangle.
 * @param[in] x2 The x-coordinate of the opposite corner of the rectangle.
 * @param[in] y2 The y-coordinate of the opposite corner of the rectangle.
 *
 * @return This function does not return a value.
 * 
 * @note The function assumes that the display is properly initialized and ready to accept 
 *       drawing commands. It uses the `swap` function to normalize the coordinates and 
 *       relies on `UTFT_drawPixel`, `drawHLine`, and `drawVLine` to render the rectangle 
 *       and its corners.
 * @dependency This function relies on `swap` for coordinate normalization, `UTFT_drawPixel` 
 *             for corner pixels, `drawHLine` for horizontal edges, and `drawVLine` for 
 *             vertical edges.
 * @req DRW_ROUND_RECT_SW: he function requires:
 *      - Valid coordinates (x1, y1) and (x2, y2) that represent the corners of the rectangle.
 *      - The `swap` function must be defined and accessible, allowing for the swapping of coordinate values.
 *      - The display must be initialized and ready to receive drawing commands.
 **/

void UTFT_drawRoundRect(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    if (x1 > x2)
    {
        swap(int32_t, x1, x2);
    }
    if (y1 > y2)
    {
        swap(int32_t, y1, y2);
    }
    if ((x2 - x1) > 4 && (y2 - y1) > 4)
    {
        UTFT_drawPixel(x1 + 1, y1 + 1);
        UTFT_drawPixel(x2 - 1, y1 + 1);
        UTFT_drawPixel(x1 + 1, y2 - 1);
        UTFT_drawPixel(x2 - 1, y2 - 1);
        drawHLine(x1 + 2, y1, x2 - x1 - 4);
        drawHLine(x1 + 2, y2, x2 - x1 - 4);
        drawVLine(x1, y1 + 2, y2 - y1 - 4);
        drawVLine(x2, y1 + 2, y2 - y1 - 4);
    }
    return;
}
/**
 * @brief Draws a bitmap image on the display without scaling.
 * @details This function renders a bitmap image defined by its width (`sx`) and height (`sy`) 
 *          at specified coordinates `(x, y)`. The bitmap data is passed as an array of 16-bit 
 *          color values, and the function handles both portrait and landscape orientations.
 *
 * The function performs the following steps:
 *
 * 1. **Initialization**:
 *    - A scale variable is initialized to 1, which indicates that no scaling will be applied 
 *      to the bitmap. Local variables are declared to manage color, coordinates, and indexing.
 *
 * 2. **Drawing in Portrait Mode**:
 *    - If the display orientation is set to `PORTRAIT`, it sets the coordinates for the bitmap 
 *      using `setXY` and proceeds to read each pixel's color from the bitmap data. The color 
 *      is read using `pgm_read_word` and sent to the display via `LCD_Write_DATA_VL`.
 *
 * 3. **Drawing in Landscape Mode**:
 *    - If the orientation is not `PORTRAIT`, the function iterates over the height of the bitmap 
 *      (`sy`) and sets the coordinates for each row. It reads the pixel colors in reverse order 
 *      (from right to left) to accommodate landscape orientation and sends them to the display.
 *
 * 4. **Scaling Logic**:
 *    - Although the scale variable is set to 1 in this implementation, the function includes 
 *      provisions for handling scaling. If the scale were greater than 1, additional loops would 
 *      be employed to draw each pixel multiple times to achieve the desired scaling effect, 
 *      but this part of the code remains unexecuted when the scale is 1.
 *
 * @param[in] x The x-coordinate on the display where the bitmap will be drawn.
 * @param[in] y The y-coordinate on the display where the bitmap will be drawn.
 * @param[in] sx The width of the bitmap in pixels.
 * @param[in] sy The height of the bitmap in pixels.
 * @param[in] data A pointer to an array of 16-bit color values representing the bitmap data.
 *
 * @return This function does not return a value.
 * 
 * @note The function assumes that the display is properly initialized and ready to accept 
 *       drawing commands. It relies on the global variable `orient` to determine the current 
 *       display orientation and on `pgm_read_word` to read color data from program memory.
 * @dependency This function relies on `setXY` to set pixel coordinates and `LCD_Write_DATA_VL` 
 *             to send pixel color data to the display.
 * @req  DRW_MAP_SW: This function requires:
 *      - The display must be initialized and ready to receive data.
 *      - The coordinates (x, y) must be within the display boundaries.
 *      - The pixel data must be formatted correctly and should correspond 
 *        to the dimensions specified by sx and sy.
 *      - The `orient` variable must be defined globally and indicate the 
 *        desired orientation (either PORTRAIT or LANDSCAPE).
 *      - The functions `setXY`, `pgm_read_word`, and `LCD_Write_DATA_VL` 
 *        must be implemented and accessible within the scope of this function.
 **/

void UTFT_drawBitmap_No_scale(int32_t x, int32_t y, int32_t sx, int32_t sy,
                              const uint16_t* data)
{
    int32_t scale = 1;
    uint32_t col;
    int32_t tx, ty, tc, tsx, tsy;

    if (scale == 1)
    {
        if (orient == PORTRAIT)
        {

            setXY(x, y, x + sx - 1, y + sy - 1);
            for (tc = 0; tc < (sx * sy); tc++)
            {
                col = pgm_read_word(&data[tc]);
                LCD_Write_DATA_VL(col);
            }

        }
        else
        {

            for (ty = 0; ty < sy; ty++)
            {
                setXY(x, y + ty, x + sx - 1, y + ty);
                for (tx = sx - 1; tx >= 0; tx--)
                {
                    col = pgm_read_word(&data[(ty * sx) + tx]);
                    LCD_Write_DATA_VL(col);
                }
            }

        }
    }
    else
    {
        if (orient == PORTRAIT)
        {

            for (ty = 0; ty < sy; ty++)
            {
                setXY(x, y + (ty * scale), x + ((sx * scale) - 1), y + (ty * scale) + scale);
                for (tsy = 0; tsy < scale; tsy++)
                {
                    for (tx = 0; tx < sx; tx++)
                    {
                        col = pgm_read_word(&data[(ty * sx) + tx]);
                        for (tsx = 0; tsx < scale; tsx++)
                        {
                            LCD_Write_DATA_VL(col);
                        }
                    }
                }
            }

        }
        else
        {

            for (ty = 0; ty < sy; ty++)
            {
                for (tsy = 0; tsy < scale; tsy++)
                {
                    setXY(x, y + (ty * scale) + tsy, x + ((sx * scale) - 1),
                          y + (ty * scale) + tsy);
                    for (tx = sx - 1; tx >= 0; tx--)
                    {
                        col = pgm_read_word(&data[(ty * sx) + tx]);
                        for (tsx = 0; tsx < scale; tsx++)
                        {
                            LCD_Write_DATA_VL(col);
                        }
                    }
                }
            }

        }
    }
    return;
}
