#ifndef GRAPHICS_CIRCLE_H
#define GRAPHICS_CIRCLE_H

#include "../../window/frame.h"
#include "../../common/vec2d.h"
#include <stdint.h>

/**
 * @brief Draws a white circle on the screen
 *
 * @param frame The frame
 * @param pos The position of the circle
 * @param radius The radius of the circle
 * @param width The width of the line
 * @param sides The amount of sides
 * @return void
 */
void draw_circle(Frame *frame, Vec2D pos, float radius, int width, int sides);

/**
 * @brief Draws a circle without a hole in it
 *
 * @param frame The frame
 * @param pos The position of the center
 * @param radius The radius of the circle
 * @param color The color of the circle
 * @return void
 */
void draw_filled_circle(Frame *frame, Vec2D pos, float radius, uint32_t color);

#endif // GRAPHICS_CIRCLE_H
