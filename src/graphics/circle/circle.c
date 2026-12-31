#ifndef GRAPHICS_CIRCLE_C
#define GRAPHICS_CIRCLE_C

#include "../../common/colors.h"
#include "../../common/vec2d.h"
#include "../pixel/pixel.h"
#include "../../window/frame.h"
#include "circle.h"
#include <stdint.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define MIN_SIDES 3

// Get the distance from the center to the side, in the direction of a pixel
static double get_distance_to_side(int x, int y, double half_side, double middle)
{
    double angle = atan2(y, x) + 2 * M_PI;
    double angle_from_middle = fmod(angle, 2 * half_side) - half_side;

    return middle / cos(angle_from_middle);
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

    int size = (int)ceil(radius);

    for (int y = -size; y <= size; y++)
    {
        for (int x = -size; x <= size; x++)
        {
            double distance = sqrt((double)x * x + (double)y * y);

            // Skip most of the pixels before doing the slow part
            if (distance > radius || distance <= middle - width)
            {
                continue;
            }

            double to_side = get_distance_to_side(x, y, half_side, middle);

            if (distance <= to_side && distance > to_side - width)
            {
                draw_pixel(frame, (Vec2D){pos.x + x, pos.y + y}, COLOR_WHITE);
            }
        }
    }
}

#endif // GRAPHICS_CIRCLE_C
