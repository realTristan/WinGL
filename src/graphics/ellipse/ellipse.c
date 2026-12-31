#ifndef GRAPHICS_ELLIPSE_C
#define GRAPHICS_ELLIPSE_C

#include "ellipse.h"
#include "../pixel/pixel.h"
#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include <stdint.h>
#include <math.h>
#include <stdbool.h>

void draw_ellipse(Frame *frame, Vec2D center, float rx, float ry, uint32_t color, int thickness)
{
    if (rx <= 0 || ry <= 0)
    {
        return;
    }

    // the inside of the border is a smaller ellipse, unless the border fills all of it
    float inner_rx = rx - thickness;
    float inner_ry = ry - thickness;
    bool filled = inner_rx <= 0 || inner_ry <= 0;

    // drawing the pixels that are inside of the outer ellipse, but not inside of the inner one
    for (int y = -(int)ceilf(ry); y <= ry; ++y)
    {
        for (int x = -(int)ceilf(rx); x <= rx; ++x)
        {
            float outer = (x * x) / (rx * rx) + (y * y) / (ry * ry);
            float inner = filled ? 2 : (x * x) / (inner_rx * inner_rx) + (y * y) / (inner_ry * inner_ry);

            if (outer <= 1 && inner > 1)
            {
                draw_pixel(frame, (Vec2D){center.x + x, center.y + y}, color);
            }
        }
    }
}

#endif // GRAPHICS_ELLIPSE_C
