#ifndef GRAPHICS_LINE_POSITIONED_C
#define GRAPHICS_LINE_POSITIONED_C

#include "positioned.h"
#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include "../pixel/pixel.h"
#include <stdint.h>
#include <math.h>
#include <stdlib.h>

/**
 * @brief Gets the pixels of a line that are inside of the frame, along one of its sides
 *
 * @param start The x or y where the line starts
 * @param end The x or y where the line ends. The line doesn't include this pixel
 * @param size The width or height of the frame
 * @return Range The first and last pixel
 */
static Range get_visible_pixels(int start, int end, int size)
{
    Range pixels = {.first = 0, .last = size - 1};

    if (end < start)
    {
        return get_overlap(pixels, (int64_t)end + 1, start);
    }

    return get_overlap(pixels, start, (int64_t)end - 1);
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
static void draw_positioned_line_horizontal(Frame *frame, Vec2D start, Vec2D end, uint32_t color, int width)
{
    Range pixels = get_visible_pixels(start.x, end.x, frame->width);
    int length = pixels.last - pixels.first + 1;

    draw_block(frame, (Vec2D){pixels.first, start.y}, length, width, color);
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
static void draw_positioned_line_vertical(Frame *frame, Vec2D start, Vec2D end, uint32_t color, int width)
{
    Range pixels = get_visible_pixels(start.y, end.y, frame->height);
    int length = pixels.last - pixels.first + 1;

    draw_block(frame, (Vec2D){start.x, pixels.first}, width, length, color);
}

/**
 * @brief Gets where a line is on its shortest side
 *
 * @param step How far the line went on its longest side
 * @param length The length of the longest side
 * @param start The x or y where the shortest side starts
 * @param end The x or y where the shortest side ends
 * @return int The x or y
 */
static int get_position_at(int64_t step, int64_t length, int start, int end)
{
    double offset = (double)end - start;

    return (int)(start + llround(offset * (double)step / (double)length));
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
static void draw_positioned_line_diagonal(Frame *frame, Vec2D start, Vec2D end, uint32_t color, int width)
{
    // The distance between two ints doesn't always fit in an int
    int64_t x_length = llabs((int64_t)end.x - start.x);
    int64_t y_length = llabs((int64_t)end.y - start.y);

    // Go along the longest side, so that there aren't any gaps in the line. Steep lines get
    // thicker sideways and flat lines downwards, like the ones above
    if (y_length > x_length)
    {
        Range rows = get_visible_pixels(start.y, end.y, frame->height);

        for (int y = rows.first; y <= rows.last; y++)
        {
            int x = get_position_at(llabs((int64_t)y - start.y), y_length, start.x, end.x);
            draw_block(frame, (Vec2D){x, y}, width, 1, color);
        }
    }
    else
    {
        Range columns = get_visible_pixels(start.x, end.x, frame->width);

        for (int x = columns.first; x <= columns.last; x++)
        {
            int y = get_position_at(llabs((int64_t)x - start.x), x_length, start.y, end.y);
            draw_block(frame, (Vec2D){x, y}, 1, width, color);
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
