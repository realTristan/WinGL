#ifndef GRAPHICS_PIXEL_H
#define GRAPHICS_PIXEL_H

#include "../../common/vec2d.h"
#include "../../window/frame.h"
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
void draw_pixel(Frame *frame, Vec2D pos, uint32_t color);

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
void draw_block(Frame *frame, Vec2D top_left, int width, int height, uint32_t color);

/**
 * @brief The first and last index of something. It's empty if the last one is smaller
 *
 */
typedef struct Range
{
    int first;
    int last;
} Range;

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
Range get_overlap(Range range, int64_t first, int64_t last);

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
Range get_visible_offsets(int position, double radius, int size);

#endif // GRAPHICS_PIXEL_H
