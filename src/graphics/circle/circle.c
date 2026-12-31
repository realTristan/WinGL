#ifndef GRAPHICS_CIRCLE_C
#define GRAPHICS_CIRCLE_C

#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include "circle.h"
#include "../../window/window.h"
#include <stdint.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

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
    if (sides < 3 || radius <= 0)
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
            // Skip most of the pixels before doing the slow part
            double distance = sqrt((double)x * x + (double)y * y);

            if (distance > radius || distance <= middle - width)
            {
                continue;
            }

            // Get the distance from the center to the side, in the direction of this pixel
            double angle = fmod(atan2(y, x) + 2 * M_PI, 2 * half_side) - half_side;
            double to_side = middle / cos(angle);

            uint32_t *pixel = frame_at(frame, (Vec2D){pos.x + x, pos.y + y});

            if (pixel != NULL && distance <= to_side && distance > to_side - width)
            {
                *pixel = 0x00FFFFFF;
            }
        }
    }
}

#endif // GRAPHICS_CIRCLE_C
