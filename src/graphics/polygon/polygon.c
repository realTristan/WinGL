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

// steep lines get thicker sideways, and flat ones downwards
static bool is_steep(Vec2D from, Vec2D to)
{
    return llabs((int64_t)to.y - from.y) > llabs((int64_t)to.x - from.x);
}

void draw_polygon(Frame *frame, Vec2D *points, int num_points, uint32_t color, int thickness)
{
    if (num_points < MIN_POINTS)
    {
        return;
    }

    for (int i = 0; i < num_points; ++i)
    {
        // the last point goes back to the first one
        int previous = (i + num_points - 1) % num_points;
        int next = (i + 1) % num_points;
        draw_positioned_line(frame, points[i], points[next], color, thickness);

        // there's a gap in the corner between a steep line and a flat one
        if (is_steep(points[previous], points[i]) != is_steep(points[i], points[next]))
        {
            draw_block(frame, points[i], thickness, thickness, color);
        }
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
    Range columns = {.first = 0, .last = frame->width - 1};

    for (int y = rows.first; y <= rows.last; ++y)
    {
        int count = find_crossings(points, num_points, y, crossings);

        // the inside is in between every two sides
        for (int i = 0; i + 1 < count; i += 2)
        {
            Range pixels = get_overlap(columns, crossings[i], (int64_t)crossings[i + 1] - 1);
            draw_block(frame, (Vec2D){pixels.first, y}, pixels.last - pixels.first + 1, 1, color);
        }
    }

    free(crossings);
}

#endif // GRAPHICS_POLYGON_C
