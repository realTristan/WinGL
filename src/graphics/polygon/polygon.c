#ifndef GRAPHICS_POLYGON_C
#define GRAPHICS_POLYGON_C

#include "polygon.h"
#include "../line/positioned.h"
#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include <stdint.h>

#define MIN_POINTS 3 // a polygon with less is just a line

void draw_polygon(Frame *frame, Vec2D *points, int num_points, uint32_t color, int thickness)
{
    if (num_points < MIN_POINTS)
    {
        return;
    }

    for (int i = 0; i < num_points; ++i)
    {
        // the last point goes back to the first one
        int next = (i + 1) % num_points;
        draw_positioned_line(frame, points[i], points[next], color, thickness);
    }
}

#endif // GRAPHICS_POLYGON_C
