#ifndef GRAPHICS_PIXEL_C
#define GRAPHICS_PIXEL_C

#include "pixel.h"
#include "../../window/window.h"
#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include <limits.h>
#include <math.h>
#include <stdint.h>

/**
 * @brief Draws a pixel. Nothing happens if it's outside of the frame
 *
 * @param frame The frame
 * @param pos The position
 * @param color The color
 * @return void
 *
 */
void draw_pixel(Frame *frame, Vec2D pos, uint32_t color)
{
    // Get the pixel position
    uint32_t *pixel = frame_at(frame, pos);

    if (pixel != NULL)
    {
        *pixel = color;
    }
}

static int64_t clamp(int64_t value, int64_t min, int64_t max)
{
    if (value < min)
    {
        return min;
    }

    return value > max ? max : value;
}

/**
 * @brief Draws a solid block of pixels. The parts that are outside of the frame are skipped
 *
 * @param frame The frame
 * @param top_left The position of the top left pixel
 * @param width The amount of pixels from left to right
 * @param height The amount of pixels from top to bottom
 * @param color The color
 * @return void
 *
 */
void draw_block(Frame *frame, Vec2D top_left, int width, int height, uint32_t color)
{
    // The ends don't have to fit in an int when the block is far away
    int left = (int)clamp(top_left.x, 0, frame->width);
    int top = (int)clamp(top_left.y, 0, frame->height);
    int right = (int)clamp((int64_t)top_left.x + width, 0, frame->width);
    int bottom = (int)clamp((int64_t)top_left.y + height, 0, frame->height);

    for (int y = top; y < bottom; y++)
    {
        uint32_t *row = &frame->pixels[y * frame->width];

        for (int x = left; x < right; x++)
        {
            row[x] = color;
        }
    }
}

/**
 * @brief Gets the part of a range that is inside of another range. The other one can go past
 * what fits in an int
 *
 * @param range The range
 * @param first The start of the other range
 * @param last The end of the other range
 * @return Range The part that is in both, or an empty range
 *
 */
Range get_overlap(Range range, int64_t first, int64_t last)
{
    if (range.first > last || range.last < first)
    {
        return (Range){.first = 0, .last = -1};
    }

    return (Range){
        .first = range.first < first ? (int)first : range.first,
        .last = range.last > last ? (int)last : range.last,
    };
}

/**
 * @brief Gets the offsets around a position that are inside of the frame. This is for going
 * over the pixels of a round shape without the ones that can't be seen
 *
 * @param position The x or y of the center
 * @param radius How far the shape goes in both directions. It can be more than what fits in an int
 * @param size The width or height of the frame
 * @return Range The offsets, from -radius to radius if everything is visible
 *
 */
Range get_visible_offsets(int position, double radius, int size)
{
    int furthest = (int)fmin(radius, INT_MAX);
    Range offsets = {.first = -furthest, .last = furthest};

    return get_overlap(offsets, -(int64_t)position, (int64_t)size - 1 - position);
}

#endif // GRAPHICS_PIXEL_C
