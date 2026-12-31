#ifndef GRAPHICS_CIRCLE_C
#define GRAPHICS_CIRCLE_C

#include "../../common/colors.h"
#include "../../common/vec2d.h"
#include "../ellipse/ellipse.h"
#include "../pixel/pixel.h"
#include "../../window/frame.h"
#include "circle.h"
#include <stdint.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define MIN_SIDES 3
#define ROUNDING_TOLERANCE 0.001 // So that every pixel at the edge of a side is treated the same

// Get how far a pixel is from the center, measured straight towards the side that it's closest to
static double get_distance_towards_side(int x, int y, double distance, double half_side)
{
    double angle = atan2(y, x) + 2 * M_PI;
    double angle_from_middle = fmod(angle, 2 * half_side) - half_side;

    return distance * cos(angle_from_middle);
}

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
void draw_circle(Frame *frame, Vec2D pos, float radius, int width, int sides)
{
    if (sides < MIN_SIDES || radius <= 0)
    {
        return;
    }

    // Half of the angle of a side, and the distance from the center to the middle of it
    double half_side = M_PI / sides;
    double middle = radius * cos(half_side);
    double outer = middle + ROUNDING_TOLERANCE;
    double inner = outer - width;

    Range rows = get_visible_offsets(pos.y, ceil(radius), frame->height);
    Range columns = get_visible_offsets(pos.x, ceil(radius), frame->width);

    for (int y = rows.first; y <= rows.last; y++)
    {
        for (int x = columns.first; x <= columns.last; x++)
        {
            double distance = sqrt((double)x * x + (double)y * y);

            // Skip most of the pixels before doing the slow part
            if (distance > radius || distance <= inner)
            {
                continue;
            }

            double towards_side = get_distance_towards_side(x, y, distance, half_side);

            if (towards_side <= outer && towards_side > inner)
            {
                draw_pixel(frame, (Vec2D){pos.x + x, pos.y + y}, COLOR_WHITE);
            }
        }
    }
}

/**
 * @brief Draws a circle without a hole in it
 *
 * @param frame The frame
 * @param pos The position of the center
 * @param radius The radius of the circle
 * @param color The color of the circle
 * @return void
 */
void draw_filled_circle(Frame *frame, Vec2D pos, float radius, uint32_t color)
{
    draw_filled_ellipse(frame, pos, radius, radius, color);
}

#endif // GRAPHICS_CIRCLE_C
