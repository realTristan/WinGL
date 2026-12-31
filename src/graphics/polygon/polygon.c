#ifndef GRAPHICS_POLYGON_C
#define GRAPHICS_POLYGON_C

#include "polygon.h"
#include "../line/positioned.h"
#include "../pixel/pixel.h"
#include "../../common/vec2d.h"
#include "../../window/frame.h"
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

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

static int compare_ints(const void *a, const void *b)
{
    int first = *(const int *)a;
    int second = *(const int *)b;

    return (first > second) - (first < second);
}

// find where the sides of the polygon go through a row, from left to right
static int find_crossings(const Vec2D *points, int num_points, int y, int *crossings)
{
    int count = 0;

    for (int i = 0; i < num_points; ++i)
    {
        Vec2D from = points[i];
        Vec2D to = points[(i + 1) % num_points];

        // a side doesn't include its lowest pixel, or the corners would count twice
        bool goes_through = (from.y <= y) != (to.y <= y);

        if (goes_through)
        {
            double progress = ((double)y - from.y) / ((double)to.y - from.y);
            crossings[count] = (int)lround(from.x + progress * ((double)to.x - from.x));
            count++;
        }
    }

    qsort(crossings, count, sizeof(int), compare_ints);

    return count;
}

// get the rows of the frame that the polygon is in
static Range find_visible_rows(const Vec2D *points, int num_points, int frame_height)
{
    int top = points[0].y;
    int bottom = points[0].y;

    for (int i = 1; i < num_points; ++i)
    {
        top = points[i].y < top ? points[i].y : top;
        bottom = points[i].y > bottom ? points[i].y : bottom;
    }

    return (Range){
        .first = top < 0 ? 0 : top,
        .last = bottom >= frame_height ? frame_height - 1 : bottom,
    };
}

void draw_filled_polygon(Frame *frame, Vec2D *points, int num_points, uint32_t color)
{
    if (num_points < MIN_POINTS)
    {
        return;
    }

    // a row can't go through more sides than there are
    int *crossings = (int *)malloc(num_points * sizeof(int));

    if (crossings == NULL)
    {
        return;
    }

    Range rows = find_visible_rows(points, num_points, frame->height);

    for (int y = rows.first; y <= rows.last; ++y)
    {
        int count = find_crossings(points, num_points, y, crossings);

        // the inside is in between every two sides
        for (int i = 0; i + 1 < count; i += 2)
        {
            draw_block(frame, (Vec2D){crossings[i], y}, crossings[i + 1] - crossings[i], 1, color);
        }
    }

    free(crossings);
}

#endif // GRAPHICS_POLYGON_C
