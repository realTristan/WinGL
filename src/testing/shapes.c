#ifndef TESTING_SHAPES_C
#define TESTING_SHAPES_C

#include "shapes.h"
#include "../common/colors.h"
#include "../common/vec2d.h"
#include "../graphics/circle/circle.h"
#include "../graphics/ellipse/ellipse.h"
#include "../graphics/line/angled.h"
#include "../graphics/line/positioned.h"
#include "../graphics/polygon/polygon.h"
#include "../graphics/rect/rect.h"
#include "../window/window.h"

#define LINE_WIDTH 5
#define LINE_LENGTH 100
#define CIRCLE_SIDES 100

static void draw_positioned_lines(Frame *frame)
{
    draw_positioned_line(frame, (Vec2D){100, 300}, (Vec2D){200, 480}, COLOR_WHITE, LINE_WIDTH);
    draw_positioned_line(frame, (Vec2D){600, 100}, (Vec2D){600, 300}, COLOR_WHITE, LINE_WIDTH);
    draw_positioned_line(frame, (Vec2D){300, 100}, (Vec2D){500, 100}, COLOR_WHITE, LINE_WIDTH);
}

static void draw_angled_lines(Frame *frame)
{
    draw_angled_line(frame, (Vec2D){400, 400}, 45, LINE_LENGTH, COLOR_WHITE, LINE_WIDTH);
    draw_angled_line(frame, (Vec2D){200, 600}, 0, LINE_LENGTH, COLOR_WHITE, LINE_WIDTH);
    draw_angled_line(frame, (Vec2D){800, 500}, 135, LINE_LENGTH, COLOR_WHITE, LINE_WIDTH);
}

static void draw_outlines(Frame *frame)
{
    Vec2D triangle[] = {{60, 100}, {200, 60}, {240, 200}};
    int num_points = sizeof(triangle) / sizeof(triangle[0]);

    draw_circle(frame, (Vec2D){400, 400}, 100, LINE_WIDTH, CIRCLE_SIDES);
    draw_ellipse(frame, (Vec2D){760, 330}, 100, 50, COLOR_CYAN, LINE_WIDTH);
    draw_rectangle(frame, (Vec2D){700, 100}, (Vec2D){120, 80}, COLOR_RED, LINE_WIDTH);
    draw_polygon(frame, triangle, num_points, COLOR_GREEN, LINE_WIDTH);
}

static void draw_filled_shapes(Frame *frame)
{
    Vec2D triangle[] = {{900, 420}, {1000, 440}, {930, 520}};
    int num_points = sizeof(triangle) / sizeof(triangle[0]);

    draw_filled_circle(frame, (Vec2D){950, 140}, 50, COLOR_YELLOW);
    draw_filled_ellipse(frame, (Vec2D){950, 330}, 70, 40, COLOR_PURPLE);
    draw_filled_rectangle(frame, (Vec2D){900, 220}, (Vec2D){100, 50}, COLOR_BLUE);
    draw_filled_polygon(frame, triangle, num_points, COLOR_ORANGE);
}

void draw_shapes_demo(Frame *frame, const Input *input)
{
    (void)input;
    clear_wnd(frame, COLOR_BLACK);

    draw_positioned_lines(frame);
    draw_angled_lines(frame);
    draw_outlines(frame);
    draw_filled_shapes(frame);
}

#endif // TESTING_SHAPES_C
