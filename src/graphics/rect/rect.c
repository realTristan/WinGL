#ifndef GRAPHICS_RECT_C
#define GRAPHICS_RECT_C

#include "../../common/vec2d.h" //for Vec2D type
#include "../../window/frame.h" //for frame type
#include "../line/positioned.h" //for the draw_positioned_line function
#include "../pixel/pixel.h"     //for the draw_block function
#include <limits.h>             //for INT_MIN and INT_MAX
#include <stdint.h>             //for uint32_t type
#include "rect.h"               //function declaration for draw_rectangle

// add a length to a position. a position that doesn't fit in an int is far outside of the frame, so
// it can stop at the last one that does
static int add_length(int position, int length)
{
    int64_t end = (int64_t)position + length;

    if (end < INT_MIN)
    {
        return INT_MIN;
    }

    return end > INT_MAX ? INT_MAX : (int)end;
}

/**
 * @brief draws a rectangle on the screen
 *
 * @param frame the frame where to draw the rectangle
 * @param top_left the top left corner of the rectangle
 * @param size the size of the rectangle (width x height)
 * @param color the color of the rectangle
 * @param thickness the thickness of the rectangle's border
 * @return void
 */
void draw_rectangle(Frame *frame, Vec2D top_left, Vec2D size, uint32_t color, int thickness)
{
    Vec2D bottom_right = {add_length(top_left.x, size.x), add_length(top_left.y, size.y)};
    Vec2D top_right = {bottom_right.x, top_left.y};
    Vec2D bottom_left = {top_left.x, bottom_right.y};

    // the lines don't include their end, so the bottom one has to fill the corner
    Vec2D bottom_end = {add_length(bottom_right.x, thickness), bottom_right.y};

    draw_positioned_line(frame, top_left, top_right, color, thickness);
    draw_positioned_line(frame, bottom_left, bottom_end, color, thickness);
    draw_positioned_line(frame, top_left, bottom_left, color, thickness);
    draw_positioned_line(frame, top_right, bottom_right, color, thickness);
}

/**
 * @brief draws a rectangle without a hole in it
 *
 * @param frame the frame where to draw the rectangle
 * @param top_left the top left corner of the rectangle
 * @param size the size of the rectangle (width x height)
 * @param color the color of the rectangle
 * @return void
 */
void draw_filled_rectangle(Frame *frame, Vec2D top_left, Vec2D size, uint32_t color)
{
    draw_block(frame, top_left, size.x, size.y, color);
}

#endif // GRAPHICS_RECT_C
