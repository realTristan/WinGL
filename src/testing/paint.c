#ifndef TESTING_PAINT_C
#define TESTING_PAINT_C

#include "paint.h"
#include "../common/colors.h"
#include "../common/vec2d.h"
#include "../graphics/circle/circle.h"
#include "../graphics/ellipse/ellipse.h"
#include "../graphics/rect/rect.h"
#include "../window/window.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BACKGROUND COLOR_BLACK
#define TOOLBAR_COLOR COLOR_DARK_GRAY

#define SWATCH_SIZE 30
#define SWATCH_SPACING 10
#define SWATCH_BORDER 3
#define TOOLBAR_HEIGHT (SWATCH_SIZE + SWATCH_SPACING * 2)

#define MIN_BRUSH_RADIUS 1
#define MAX_BRUSH_RADIUS 60
#define START_BRUSH_RADIUS 6
#define BRUSH_STEP 2 // How much one step of the wheel changes the radius

static const uint32_t COLORS[] = {
    COLOR_WHITE,
    COLOR_RED,
    COLOR_ORANGE,
    COLOR_YELLOW,
    COLOR_GREEN,
    COLOR_CYAN,
    COLOR_BLUE,
    COLOR_PURPLE,
};

#define NUM_COLORS ((int)(sizeof(COLORS) / sizeof(COLORS[0])))

// The picture. This isn't a part of the window's frame, since that is cleared by every resize.
// It never gets smaller, so that nothing is lost when the window does
static Frame canvas = {0};

static int color_index = 0;
static int brush_radius = START_BRUSH_RADIUS;

// Where the brush was in the last frame
static Vec2D last_position;
static bool was_painting = false;

static int clamp(int value, int min, int max)
{
    if (value < min)
    {
        return min;
    }

    return value > max ? max : value;
}

// Copy the pixels that are in both frames
static void copy_pixels(Frame *to, const Frame *from)
{
    int width = to->width < from->width ? to->width : from->width;
    int height = to->height < from->height ? to->height : from->height;

    for (int y = 0; y < height; y++)
    {
        uint32_t *to_row = &to->pixels[y * to->width];
        const uint32_t *from_row = &from->pixels[y * from->width];
        memcpy(to_row, from_row, width * sizeof(uint32_t));
    }
}

// Make the canvas at least as big as the window, without losing what is on it
static void fit_canvas(const Frame *frame)
{
    if (frame->width <= canvas.width && frame->height <= canvas.height)
    {
        return;
    }

    Frame bigger = {
        .width = frame->width > canvas.width ? frame->width : canvas.width,
        .height = frame->height > canvas.height ? frame->height : canvas.height,
    };

    bigger.pixels = (uint32_t *)malloc(sizeof(uint32_t) * bigger.width * bigger.height);

    if (bigger.pixels == NULL)
    {
        return;
    }

    clear_wnd(&bigger, BACKGROUND);
    copy_pixels(&bigger, &canvas);
    free(canvas.pixels);
    canvas = bigger;
}

// Get the top left of a color in the toolbar
static Vec2D get_swatch_position(int index)
{
    return (Vec2D){SWATCH_SPACING + index * (SWATCH_SIZE + SWATCH_SPACING), SWATCH_SPACING};
}

static bool is_on_swatch(Vec2D position, int index)
{
    Vec2D offset = vec2d_sub(position, get_swatch_position(index));

    return offset.x >= 0 && offset.x < SWATCH_SIZE && offset.y >= 0 && offset.y < SWATCH_SIZE;
}

static bool is_on_toolbar(Vec2D position)
{
    return position.y < TOOLBAR_HEIGHT;
}

// Pick a color with the mouse, or with the number keys
static void pick_color(const Input *input)
{
    for (int i = 0; i < NUM_COLORS; i++)
    {
        bool is_clicked = input->was_pressed[VK_LBUTTON] && is_on_swatch(input->mouse, i);

        if (is_clicked || input->was_pressed['1' + i])
        {
            color_index = i;
        }
    }
}

static void change_brush_size(const Input *input)
{
    // Touchpads move the wheel by less than one step at a time, so keep what is left over
    static int remaining = 0;
    int total = remaining + input->wheel * BRUSH_STEP;
    int change = total / WHEEL_DELTA;
    remaining = total % WHEEL_DELTA;

    brush_radius = clamp(brush_radius + change, MIN_BRUSH_RADIUS, MAX_BRUSH_RADIUS);
}

// Paint from one position to another one, with a round brush
static void paint_line(Vec2D from, Vec2D to, uint32_t color)
{
    Vec2D offset = vec2d_sub(to, from);
    int length = abs(offset.x) > abs(offset.y) ? abs(offset.x) : abs(offset.y);

    for (int i = 0; i <= length; i++)
    {
        // A line without a length is one dot
        int divisor = length > 0 ? length : 1;
        Vec2D position = {from.x + offset.x * i / divisor, from.y + offset.y * i / divisor};
        draw_filled_circle(&canvas, position, brush_radius, color);
    }
}

static void use_brush(const Input *input)
{
    // A click can be so short that the button is already up again
    bool was_clicked = input->was_pressed[VK_LBUTTON] || input->was_pressed[VK_RBUTTON];
    bool is_held = input->is_down[VK_LBUTTON] || input->is_down[VK_RBUTTON];

    // A stroke can go over the toolbar, but it can't start there
    bool is_starting = was_clicked && !is_on_toolbar(input->mouse);

    // Pressing a button always ends the last stroke, or a line would connect the two
    bool is_continuing = was_painting && is_held && !was_clicked;

    if (!is_starting && !is_continuing)
    {
        was_painting = false;

        return;
    }

    bool is_erasing = input->is_down[VK_RBUTTON] || input->was_pressed[VK_RBUTTON];
    Vec2D start = is_continuing ? last_position : input->mouse;
    paint_line(start, input->mouse, is_erasing ? BACKGROUND : COLORS[color_index]);
    last_position = input->mouse;
    was_painting = true;
}

static void handle_input(const Input *input)
{
    pick_color(input);
    change_brush_size(input);

    if (input->was_pressed['C'])
    {
        clear_wnd(&canvas, BACKGROUND);
    }

    use_brush(input);
}

static void draw_toolbar(Frame *frame)
{
    draw_filled_rectangle(frame, (Vec2D){0, 0}, (Vec2D){frame->width, TOOLBAR_HEIGHT}, TOOLBAR_COLOR);

    for (int i = 0; i < NUM_COLORS; i++)
    {
        Vec2D position = get_swatch_position(i);
        Vec2D size = {SWATCH_SIZE, SWATCH_SIZE};
        draw_filled_rectangle(frame, position, size, COLORS[i]);
    }

    // Draw a border around the color that is used, in the space in between them
    Vec2D border = {SWATCH_BORDER * 2, SWATCH_BORDER * 2};
    Vec2D top_left = vec2d_sub(get_swatch_position(color_index), border);
    int border_size = SWATCH_SIZE + SWATCH_BORDER * 3;
    draw_rectangle(frame, top_left, (Vec2D){border_size, border_size}, COLOR_WHITE, SWATCH_BORDER);
}

// Show how big the brush is
static void draw_cursor(Frame *frame, Vec2D position)
{
    float radius = brush_radius + 1;
    draw_ellipse(frame, position, radius, radius, COLOR_GRAY, 1);
}

void draw_paint_demo(Frame *frame, const Input *input)
{
    fit_canvas(frame);
    handle_input(input);

    copy_pixels(frame, &canvas);
    draw_cursor(frame, input->mouse);
    draw_toolbar(frame);
}

void free_paint_demo(void)
{
    free(canvas.pixels);
    canvas = (Frame){0};
}

#endif // TESTING_PAINT_C
