#ifndef GRAPHICS_LINE_POSITIONED_C
#define GRAPHICS_LINE_POSITIONED_C

#include "positioned.h"
#include "../../common/vec2d.h"
#include "../../window/window.h"
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

// Draw a pixel, unless it's outside of the frame
static void draw_line_pixel(Frame *frame, int x, int y, uint32_t color)
{
    uint32_t *pixel = frame_at(frame, (Vec2D){x, y});

    if (pixel != NULL)
    {
        *pixel = color;
    }
}

/**
 * @brief Draws a line on the screen horizontal
 *
 * @param frame The frame
 * @param start The start position
 * @param end The end position
 * @param color The color of the line
 * @param width The width of the line
 * @return void
 */
void draw_positioned_line_horizontal(Frame *frame, Vec2D start, Vec2D end, uint32_t color, int width)
{
    // Calculate the x length (absolute value)
    int x_length = abs(end.x - start.x);
    int direction = end.x < start.x ? -1 : 1;

    for (int w = 0; w < width; w++)
    {
        // Draw the pixels
        for (int i = 0; i < x_length; i++)
        {
            draw_line_pixel(frame, start.x + i * direction, start.y + w, color);
        }
    }
}

/**
 * @brief Draws a line on the screen vertical
 *
 * @param frame The frame
 * @param start The start position
 * @param end The end position
 * @param color The color of the line
 * @param width The width of the line
 * @return void
 */
void draw_positioned_line_vertical(Frame *frame, Vec2D start, Vec2D end, uint32_t color, int width)
{
    // Calculate the y length (absolute value)
    int y_length = abs(end.y - start.y);
    int direction = end.y < start.y ? -1 : 1;

    for (int w = 0; w < width; w++)
    {
        // Draw the pixels
        for (int i = 0; i < y_length; i++)
        {
            draw_line_pixel(frame, start.x + w, start.y + i * direction, color);
        }
    }
}

/**
 * @brief Draws a line on the screen diagonal
 *
 * @param frame The frame
 * @param start The start position
 * @param end The end position
 * @param color The color of the line
 * @param width The width of the line
 * @return void
 */
void draw_positioned_line_diagonal(Frame *frame, Vec2D start, Vec2D end, uint32_t color, int width)
{
    // Go along the longest side, so that there aren't any gaps in the line
    int x_length = end.x - start.x;
    int y_length = end.y - start.y;
    bool steep = abs(y_length) > abs(x_length);
    int length = steep ? abs(y_length) : abs(x_length);

    for (int i = 0; i < length; i++)
    {
        int x = start.x + (int)lround((double)x_length * i / length);
        int y = start.y + (int)lround((double)y_length * i / length);

        // Thicken steep lines sideways and flat lines downwards, like the ones above
        for (int w = 0; w < width; w++)
        {
            draw_line_pixel(frame, steep ? x + w : x, steep ? y : y + w, color);
        }
    }
}

/**
 * @brief Draws a line on the screen whether it be horizontal, vertical, or diagonal. The start
 * is a part of the line, but the end isn't
 *
 * @param frame The frame
 * @param start The start position
 * @param end The end position
 * @param color The color of the line
 * @param width The width of the line
 * @return void
 */
void draw_positioned_line(Frame *frame, Vec2D start, Vec2D end, uint32_t color, int width)
{
    if (start.x == end.x)
    {
        draw_positioned_line_vertical(frame, start, end, color, width);
    }
    else if (start.y == end.y)
    {
        draw_positioned_line_horizontal(frame, start, end, color, width);
    }
    else
    {
        draw_positioned_line_diagonal(frame, start, end, color, width);
    }
}

#endif // GRAPHICS_LINE_POSITIONED_C
