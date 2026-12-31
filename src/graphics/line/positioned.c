#ifndef GRAPHICS_LINE_POSITIONED_C
#define GRAPHICS_LINE_POSITIONED_C

#include "positioned.h"
#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include "../pixel/pixel.h"
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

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
    // The line doesn't include its end, so going to the left it starts one pixel later
    int x_length = abs(end.x - start.x);
    int left = end.x < start.x ? end.x + 1 : start.x;

    draw_block(frame, (Vec2D){left, start.y}, x_length, width, color);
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
    int y_length = abs(end.y - start.y);
    int top = end.y < start.y ? end.y + 1 : start.y;

    draw_block(frame, (Vec2D){start.x, top}, width, y_length, color);
}

/**
 * @brief Gets the steps of a line that are inside of the frame. Every step goes one pixel
 * further along the longest side of the line
 *
 * @param start The x or y where the line starts
 * @param length The length of the longest side. It's negative when going to the left or up
 * @param size The width or height of the frame
 * @return Range The first and last step
 */
static Range get_visible_steps(int start, int length, int size)
{
    // Going backwards, the line enters the frame from the other side
    int64_t first = length < 0 ? (int64_t)start - (size - 1) : -(int64_t)start;
    int64_t last = length < 0 ? start : (int64_t)size - 1 - start;
    Range steps = {.first = 0, .last = abs(length) - 1};

    return get_overlap(steps, first, last);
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
    bool is_steep = abs(y_length) > abs(x_length);
    int length = is_steep ? abs(y_length) : abs(x_length);

    // Thicken steep lines sideways and flat lines downwards, like the ones above
    int block_width = is_steep ? width : 1;
    int block_height = is_steep ? 1 : width;

    Range steps = is_steep ? get_visible_steps(start.y, y_length, frame->height)
                           : get_visible_steps(start.x, x_length, frame->width);

    for (int i = steps.first; i <= steps.last; i++)
    {
        int x = start.x + (int)lround((double)x_length * i / length);
        int y = start.y + (int)lround((double)y_length * i / length);

        draw_block(frame, (Vec2D){x, y}, block_width, block_height, color);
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
