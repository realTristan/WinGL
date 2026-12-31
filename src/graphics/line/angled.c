#ifndef GRAPHICS_LINE_ANGLED_C
#define GRAPHICS_LINE_ANGLED_C

#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include "angled.h"
#include "positioned.h"
#include <limits.h>
#include <stdint.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define HALF_TURN 180 // Degrees

// Get how much of a length can be added to a position until it doesn't fit in an int, from 0 to 1
static double get_fitting_part(int position, double length)
{
    double space = length > 0 ? (double)INT_MAX - position : position - (double)INT_MIN;

    return fabs(length) > space ? space / fabs(length) : 1;
}

/**
 * @brief Draws a line on the screen
 *
 * @param frame The frame
 * @param start The start position
 * @param angle The angle of the line in degrees, going clockwise from the right
 * @param length The length of the line
 * @param color The color of the line
 * @param width The width of the line
 * @return void
 */
void draw_angled_line(Frame *frame, Vec2D start, float angle, float length, uint32_t color, int width)
{
    double radians = angle * (M_PI / HALF_TURN);
    double x_length = length * cos(radians);
    double y_length = length * sin(radians);

    // Make both sides shorter by the same amount, so that the angle stays the same
    double part = fmin(get_fitting_part(start.x, x_length), get_fitting_part(start.y, y_length));
    Vec2D end = {
        (int)(start.x + llround(x_length * part)),
        (int)(start.y + llround(y_length * part)),
    };

    draw_positioned_line(frame, start, end, color, width);
}

#endif // GRAPHICS_LINE_ANGLED_C
