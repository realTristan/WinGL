#ifndef GRAPHICS_ELLIPSE_C
#define GRAPHICS_ELLIPSE_C

#include "ellipse.h"
#include "../pixel/pixel.h"
#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include <stdint.h>
#include <math.h>
#include <stdbool.h>

// how far a position is from the center. this is 1 on the ellipse, and more outside of it
static float get_ellipse_distance(int x, int y, float rx, float ry)
{
    return (x * x) / (rx * rx) + (y * y) / (ry * ry);
}

void draw_ellipse(Frame *frame, Vec2D center, float rx, float ry, uint32_t color, int thickness)
{
    if (rx <= 0 || ry <= 0)
    {
        return;
    }

    // the inside of the border is a smaller ellipse, unless the border fills all of it
    float inner_rx = rx - thickness;
    float inner_ry = ry - thickness;
    bool is_filled = inner_rx <= 0 || inner_ry <= 0;

    int first_x = -(int)ceilf(rx);
    int first_y = -(int)ceilf(ry);

    // drawing the pixels that are inside of the outer ellipse, but not inside of the inner one
    for (int y = first_y; y <= ry; ++y)
    {
        for (int x = first_x; x <= rx; ++x)
        {
            bool is_inside = get_ellipse_distance(x, y, rx, ry) <= 1;
            bool is_border = is_filled || get_ellipse_distance(x, y, inner_rx, inner_ry) > 1;

            if (is_inside && is_border)
            {
                draw_pixel(frame, (Vec2D){center.x + x, center.y + y}, color);
            }
        }
    }
}

#endif // GRAPHICS_ELLIPSE_C
