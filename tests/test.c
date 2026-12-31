// The drawing tests. They never open a window. On Windows these use the real windows.h, and
// everywhere else they use the fake one in tests/win32, which can test the window as well

#include "common/colors.h"
#include "window/window.h"
#include "window/events.h"
#include "window/input.h"
#include "graphics/circle/circle.h"
#include "graphics/ellipse/ellipse.h"
#include "graphics/line/angled.h"
#include "graphics/line/positioned.h"
#include "graphics/pixel/pixel.h"
#include "graphics/polygon/polygon.h"
#include "graphics/rect/rect.h"
#include "testing/paint.h"
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100
#define PIXEL_COUNT (SIZE * SIZE)

static int failures = 0;

#define CHECK(condition)                                                                                     \
    if (!(condition))                                                                                        \
    {                                                                                                        \
        failures++;                                                                                          \
        fprintf(stderr, "FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition);                               \
    }

// The pixels in the middle are the frame. If something is drawn outside of it, then the
// pixels around it change
static uint32_t memory[PIXEL_COUNT * 3];
static Frame frame = {.width = SIZE, .height = SIZE, .pixels = memory + PIXEL_COUNT};

static void clear(void)
{
    for (int i = 0; i < PIXEL_COUNT * 3; i++)
    {
        memory[i] = 0;
    }
}

static bool drew_outside(void)
{
    for (int i = 0; i < PIXEL_COUNT; i++)
    {
        if (memory[i] != 0 || memory[i + PIXEL_COUNT * 2] != 0)
        {
            return true;
        }
    }

    return false;
}

static bool is_set(int x, int y)
{
    return *frame_at(&frame, (Vec2D){x, y}) != 0;
}

static int count(void)
{
    int total = 0;

    for (int i = 0; i < PIXEL_COUNT; i++)
    {
        if (frame.pixels[i] != 0)
        {
            total++;
        }
    }

    return total;
}

static void test_frame_at(void)
{
    CHECK(frame_at(&frame, (Vec2D){0, 0}) == frame.pixels);
    CHECK(frame_at(&frame, (Vec2D){SIZE - 1, SIZE - 1}) == frame.pixels + PIXEL_COUNT - 1);

    // Outside of the frame there are no pixels
    CHECK(frame_at(&frame, (Vec2D){-1, 5}) == NULL);
    CHECK(frame_at(&frame, (Vec2D){SIZE, 5}) == NULL);
    CHECK(frame_at(&frame, (Vec2D){5, -1}) == NULL);
    CHECK(frame_at(&frame, (Vec2D){5, SIZE}) == NULL);
}

static void test_pixel(void)
{
    clear();
    draw_pixel(&frame, (Vec2D){3, 4}, COLOR_WHITE);
    draw_pixel(&frame, (Vec2D){-1, -1}, COLOR_WHITE);
    draw_pixel(&frame, (Vec2D){SIZE, SIZE}, COLOR_WHITE);
    CHECK(count() == 1);
    CHECK(is_set(3, 4));

    clear_wnd(&frame, COLOR_WHITE);
    CHECK(count() == PIXEL_COUNT);
    CHECK(!drew_outside());
}

static void test_line_to(int x, int y)
{
    clear();
    draw_positioned_line(&frame, (Vec2D){50, 50}, (Vec2D){50 + x, 50 + y}, COLOR_WHITE, 1);

    int length = abs(x) > abs(y) ? abs(x) : abs(y);
    CHECK(count() == length);

    // It includes the start, but not the end
    if (length > 0)
    {
        CHECK(is_set(50, 50));
        CHECK(!is_set(50 + x, 50 + y));
    }
}

static void test_lines_in_every_direction(void)
{
    for (int x = -30; x <= 30; x += 5)
    {
        for (int y = -30; y <= 30; y += 5)
        {
            test_line_to(x, y);
        }
    }
}

static void test_thick_lines(void)
{
    // A thick line has the same amount of pixels everywhere
    clear();
    draw_positioned_line(&frame, (Vec2D){10, 10}, (Vec2D){40, 90}, COLOR_WHITE, 5);
    CHECK(count() == 80 * 5);

    clear();
    draw_positioned_line(&frame, (Vec2D){90, 40}, (Vec2D){10, 10}, COLOR_WHITE, 5);
    CHECK(count() == 80 * 5);
}

static void test_angled_lines(void)
{
    // 60 degrees goes half of the length to the right
    clear();
    draw_angled_line(&frame, (Vec2D){10, 10}, 60, 40, COLOR_WHITE, 1);
    CHECK(count() == 35);
    CHECK(is_set(10, 10));
    CHECK(is_set(29, 44));
    CHECK(!is_set(30, 45));

    // More than 90 goes to the left
    clear();
    draw_angled_line(&frame, (Vec2D){50, 50}, 180, 20, COLOR_WHITE, 1);
    CHECK(count() == 20);
    CHECK(is_set(50, 50));
    CHECK(is_set(31, 50));
    CHECK(!is_set(51, 50));

    // 270 goes up
    clear();
    draw_angled_line(&frame, (Vec2D){50, 50}, 270, 20, COLOR_WHITE, 1);
    CHECK(count() == 20);
    CHECK(is_set(50, 50));
    CHECK(is_set(50, 31));
}

static void test_rectangle(void)
{
    // The border includes all of the corners
    clear();
    draw_rectangle(&frame, (Vec2D){10, 20}, (Vec2D){30, 40}, COLOR_WHITE, 3);
    CHECK(count() == 33 * 43 - 27 * 37);
    CHECK(is_set(10, 20));
    CHECK(is_set(42, 20));
    CHECK(is_set(10, 62));
    CHECK(is_set(42, 62));
    CHECK(!is_set(25, 40));

    // This is off the frame, even though its right side doesn't fit in an int
    clear();
    draw_rectangle(&frame, (Vec2D){2000000000, 20}, (Vec2D){2000000000, 40}, COLOR_WHITE, 3);
    CHECK(count() == 0);
}

static void test_polygon(void)
{
    Vec2D points[] = {{10, 10}, {80, 20}, {40, 80}};

    clear();
    draw_polygon(&frame, points, 3, COLOR_WHITE, 1);
    CHECK(is_set(10, 10));
    CHECK(is_set(80, 20));
    CHECK(is_set(40, 80));
    CHECK(!is_set(43, 36));

    // The border includes all of the corners
    Vec2D square[] = {{10, 10}, {60, 10}, {60, 60}, {10, 60}};
    clear();
    draw_polygon(&frame, square, 4, COLOR_WHITE, 5);
    CHECK(count() == 55 * 55 - 45 * 45);
    CHECK(is_set(64, 64));

    // Nothing sticks out of a corner between two flat lines
    Vec2D diamond[] = {{50, 10}, {90, 45}, {50, 80}, {10, 45}};
    clear();
    draw_polygon(&frame, diamond, 4, COLOR_WHITE, 5);
    CHECK(is_set(89, 45));
    CHECK(!is_set(91, 45));

    // It needs at least 3 points
    clear();
    draw_polygon(&frame, points, 2, COLOR_WHITE, 1);
    CHECK(count() == 0);
}

// Check that a pixel is only set when it's in between the inner and outer radius
static void check_circle_pixel(int x, int y, double inner_radius, double outer_radius)
{
    // Right at the edge it can be either one
    const double TOLERANCE = 0.1;
    double distance = hypot(x - 50, y - 50);

    if (distance > outer_radius + TOLERANCE || distance < inner_radius - TOLERANCE)
    {
        CHECK(!is_set(x, y));
    }

    if (distance < outer_radius - TOLERANCE && distance > inner_radius + TOLERANCE)
    {
        CHECK(is_set(x, y));
    }
}

static void test_circle(void)
{
    clear();
    draw_circle(&frame, (Vec2D){50, 50}, 40, 5, 128);

    for (int x = 0; x < SIZE; x++)
    {
        for (int y = 0; y < SIZE; y++)
        {
            check_circle_pixel(x, y, 35, 40);
        }
    }
}

static void test_circle_sides(void)
{
    // With 4 sides, the circle is a diamond
    clear();
    draw_circle(&frame, (Vec2D){50, 50}, 40, 100, 4);
    CHECK(is_set(50, 50));
    CHECK(is_set(88, 50));
    CHECK(is_set(50, 12));
    CHECK(is_set(68, 68));
    CHECK(!is_set(72, 72));

    clear();
    draw_circle(&frame, (Vec2D){50, 50}, 40, 5, 0);
    CHECK(count() == 0);
}

static void test_circle_border(void)
{
    // The left side of a triangle is straight, and has the same width everywhere
    clear();
    draw_circle(&frame, (Vec2D){50, 50}, 40, 5, 3);

    for (int y = 20; y <= 80; y++)
    {
        CHECK(!is_set(29, y));

        for (int x = 30; x < 35; x++)
        {
            CHECK(is_set(x, y));
        }
    }

    CHECK(!is_set(35, 50));
}

static void test_ellipse(void)
{
    clear();
    draw_ellipse(&frame, (Vec2D){50, 50}, 40, 20, COLOR_WHITE, 2);
    CHECK(is_set(10, 50));
    CHECK(is_set(90, 50));
    CHECK(is_set(50, 30));
    CHECK(is_set(50, 70));

    CHECK(!is_set(50, 50));
    CHECK(!is_set(13, 50));
    CHECK(!is_set(50, 28));
}

static void draw_everything_at(Vec2D position)
{
    for (int angle = 0; angle < 360; angle += 45)
    {
        draw_angled_line(&frame, position, angle, 150, COLOR_WHITE, 5);
    }

    draw_circle(&frame, position, 60, 5, 64);
    draw_ellipse(&frame, position, 60, 30, COLOR_WHITE, 5);
    draw_rectangle(&frame, position, (Vec2D){120, 80}, COLOR_WHITE, 5);

    draw_filled_circle(&frame, position, 60, COLOR_WHITE);
    draw_filled_ellipse(&frame, position, 60, 30, COLOR_WHITE);
    draw_filled_rectangle(&frame, position, (Vec2D){120, 80}, COLOR_WHITE);

    Vec2D triangle[] = {position, {position.x + 150, position.y + 20}, {20, 150}};
    draw_filled_polygon(&frame, triangle, 3, COLOR_WHITE);
}

static void test_far_away_shapes(void)
{
    // These cross the whole frame, but most of them is far away from it
    const int FAR_AWAY = 1000000;

    clear();
    draw_positioned_line(&frame, (Vec2D){-FAR_AWAY, -FAR_AWAY}, (Vec2D){FAR_AWAY, FAR_AWAY}, COLOR_WHITE, 1);
    CHECK(count() == SIZE);
    CHECK(is_set(0, 0));
    CHECK(is_set(SIZE - 1, SIZE - 1));

    clear();
    draw_positioned_line(&frame, (Vec2D){FAR_AWAY, 50}, (Vec2D){-FAR_AWAY, 50}, COLOR_WHITE, 1);
    CHECK(count() == SIZE);

    // The length of these doesn't fit in an int
    const int FURTHER_AWAY = 2000000000;

    clear();
    draw_positioned_line(&frame, (Vec2D){FURTHER_AWAY, 50}, (Vec2D){-FURTHER_AWAY, 50}, COLOR_WHITE, 1);
    CHECK(count() == SIZE);

    clear();
    draw_positioned_line(&frame, (Vec2D){50, -FURTHER_AWAY}, (Vec2D){50, FURTHER_AWAY}, COLOR_WHITE, 1);
    CHECK(count() == SIZE);

    clear();
    draw_positioned_line(
        &frame, (Vec2D){-FURTHER_AWAY, -FURTHER_AWAY}, (Vec2D){FURTHER_AWAY, FURTHER_AWAY}, COLOR_WHITE, 1);
    CHECK(count() == SIZE);
    CHECK(is_set(0, 0));

    clear();
    draw_filled_circle(&frame, (Vec2D){50, FAR_AWAY}, FAR_AWAY, COLOR_WHITE);
    CHECK(count() > PIXEL_COUNT * 9 / 10);

    // These are around the whole frame, and their size doesn't fit in an int
    clear();
    draw_filled_circle(&frame, (Vec2D){50, 50}, 3e9F, COLOR_WHITE);
    CHECK(count() == PIXEL_COUNT);

    Vec2D triangle[] = {{-FURTHER_AWAY, -FURTHER_AWAY}, {FURTHER_AWAY, -FURTHER_AWAY}, {0, FURTHER_AWAY}};
    clear();
    draw_filled_polygon(&frame, triangle, 3, COLOR_WHITE);
    CHECK(count() == PIXEL_COUNT);

    // A very long line keeps its angle
    clear();
    draw_angled_line(&frame, (Vec2D){50, 50}, 0, 3e9F, COLOR_WHITE, 1);
    CHECK(count() == 50);
    CHECK(is_set(SIZE - 1, 50));

    clear();
    draw_angled_line(&frame, (Vec2D){10, 10}, 30, 9e9F, COLOR_WHITE, 1);
    CHECK(is_set(80, 50));

    // The positions don't overflow, even at the end of what fits in an int
    clear();
    draw_block(&frame, (Vec2D){INT_MAX - 5, INT_MAX - 5}, 100, 100, COLOR_WHITE);
    draw_block(&frame, (Vec2D){INT_MIN, INT_MIN}, 100, 100, COLOR_WHITE);
    draw_filled_circle(&frame, (Vec2D){INT_MIN, INT_MAX}, 100, COLOR_WHITE);
    CHECK(count() == 0);
    CHECK(!drew_outside());
}

// Draw a line the simple way, by checking every pixel
static void draw_simple_line(Vec2D start, Vec2D end, int width)
{
    Vec2D offset = vec2d_sub(end, start);
    bool is_steep = abs(offset.y) > abs(offset.x);
    int length = is_steep ? abs(offset.y) : abs(offset.x);

    for (int i = 0; i < length * width; i++)
    {
        int step = i / width;
        int x = start.x + (int)lround((double)offset.x * step / length);
        int y = start.y + (int)lround((double)offset.y * step / length);
        draw_pixel(&frame, is_steep ? (Vec2D){x + i % width, y} : (Vec2D){x, y + i % width}, COLOR_WHITE);
    }
}

static int random_position(void)
{
    return rand() % (SIZE * 3) - SIZE;
}

static void test_clipped_lines(void)
{
    static uint32_t expected[PIXEL_COUNT];

    for (int i = 0; i < 2000; i++)
    {
        // Every tenth one is horizontal
        Vec2D start = {random_position(), random_position()};
        Vec2D end = {random_position(), i % 10 == 0 ? start.y : random_position()};
        int width = rand() % 5;

        clear();
        draw_simple_line(start, end, width);
        memcpy(expected, frame.pixels, sizeof(expected));

        clear();
        draw_positioned_line(&frame, start, end, COLOR_WHITE, width);
        CHECK(memcmp(expected, frame.pixels, sizeof(expected)) == 0);
    }
}

static void test_filled_rectangle(void)
{
    clear();
    draw_filled_rectangle(&frame, (Vec2D){10, 20}, (Vec2D){30, 40}, COLOR_WHITE);
    CHECK(count() == 30 * 40);
    CHECK(is_set(10, 20));
    CHECK(is_set(39, 59));

    clear();
    draw_filled_rectangle(&frame, (Vec2D){50, 50}, (Vec2D){-10, 10}, COLOR_WHITE);
    CHECK(count() == 0);
}

static void test_filled_ellipse(void)
{
    // It fills up to the outside of the border
    clear();
    draw_filled_ellipse(&frame, (Vec2D){50, 50}, 40, 20, COLOR_WHITE);
    int filled = count();
    CHECK(is_set(50, 50));
    CHECK(is_set(10, 50));
    CHECK(is_set(90, 50));
    CHECK(is_set(50, 30));
    CHECK(!is_set(50, 29));

    draw_ellipse(&frame, (Vec2D){50, 50}, 40, 20, COLOR_WHITE, 3);
    CHECK(abs(count() - filled) <= 4);

    clear();
    draw_filled_circle(&frame, (Vec2D){50, 50}, 30, COLOR_WHITE);
    CHECK(abs(count() - 2827) < 40);
}

static void test_filled_polygon(void)
{
    Vec2D square[] = {{10, 10}, {30, 10}, {30, 30}, {10, 30}};
    clear();
    draw_filled_polygon(&frame, square, 4, COLOR_WHITE);
    CHECK(count() == 20 * 20);
    CHECK(is_set(10, 10));
    CHECK(is_set(29, 29));

    // An arrow, which goes inwards at the bottom
    Vec2D arrow[] = {{50, 10}, {80, 80}, {50, 50}, {20, 80}};
    clear();
    draw_filled_polygon(&frame, arrow, 4, COLOR_WHITE);
    CHECK(is_set(50, 40));
    CHECK(!is_set(50, 60));
    CHECK(is_set(27, 70));
    CHECK(is_set(72, 70));

    clear();
    draw_filled_polygon(&frame, square, 2, COLOR_WHITE);
    CHECK(count() == 0);
}

static MSG create_message(UINT message, WPARAM w_param, int x, int y)
{
    // The position of the mouse is two 16 bit numbers
    uint32_t position = ((uint32_t)(uint16_t)y << 16) | (uint16_t)x;

    return (MSG){.message = message, .wParam = w_param, .lParam = (LPARAM)position};
}

static void test_keys(void)
{
    Input input = {0};
    input_update(&input, create_message(WM_KEYDOWN, 'A', 0, 0));
    CHECK(input.is_down['A']);
    CHECK(input.was_pressed['A']);
    CHECK(!input.is_down['B']);

    // Holding a key repeats the message, but it's only pressed once
    input_end_frame(&input);
    input_update(&input, create_message(WM_KEYDOWN, 'A', 0, 0));
    CHECK(input.is_down['A']);
    CHECK(!input.was_pressed['A']);

    // A short press still counts, even if the key is already up
    input_update(&input, create_message(WM_KEYDOWN, VK_SPACE, 0, 0));
    input_update(&input, create_message(WM_KEYUP, VK_SPACE, 0, 0));
    CHECK(!input.is_down[VK_SPACE]);
    CHECK(input.was_pressed[VK_SPACE]);

    // The keys don't get stuck when another window is opened
    input_update(&input, create_message(WM_KILLFOCUS, 0, 0, 0));
    CHECK(!input.is_down['A']);

    // This isn't a real key
    input_update(&input, create_message(WM_KEYDOWN, 100000, 0, 0));
}

static void test_mouse(void)
{
    Input input = {0};
    input_update(&input, create_message(WM_MOUSEMOVE, 0, 20, 30));
    CHECK(input.mouse.x == 20);
    CHECK(input.mouse.y == 30);

    // Outside of the window
    input_update(&input, create_message(WM_LBUTTONDOWN, MK_LBUTTON, -5, -10));
    CHECK(input.mouse.x == -5);
    CHECK(input.mouse.y == -10);
    CHECK(input.is_down[VK_LBUTTON]);
    CHECK(!input.is_down[VK_RBUTTON]);

    // The wheel is negative when it's turned down
    input_update(&input, create_message(WM_MOUSEWHEEL, (WPARAM)(uint16_t)(-WHEEL_DELTA) << 16, 0, 0));
    input_update(&input, create_message(WM_MOUSEWHEEL, (WPARAM)(uint16_t)(-WHEEL_DELTA) << 16, 0, 0));
    CHECK(input.wheel == -2 * WHEEL_DELTA);

    input_end_frame(&input);
    CHECK(input.wheel == 0);
    CHECK(input.is_down[VK_LBUTTON]);
}

static uint32_t get_color(int x, int y)
{
    return *frame_at(&frame, (Vec2D){x, y});
}

static void press(Input *input, int key, int x, int y)
{
    *input = (Input){.mouse = {x, y}};
    input->is_down[key] = true;
    input->was_pressed[key] = true;
    draw_paint_demo(&frame, input);
    input_end_frame(input);
}

static void drag_to(Input *input, int x, int y)
{
    input->mouse = (Vec2D){x, y};
    draw_paint_demo(&frame, input);
}

static void release(Input *input)
{
    *input = (Input){0};
    draw_paint_demo(&frame, input);
}

static void test_paint(void)
{
    // There are no gaps in a fast stroke
    Input input;
    press(&input, VK_LBUTTON, 10, 70);
    drag_to(&input, 90, 70);
    release(&input);

    for (int x = 10; x <= 90; x++)
    {
        CHECK(get_color(x, 70) == COLOR_WHITE);
    }

    CHECK(get_color(50, 85) == COLOR_BLACK);

    // Pick red, by clicking on it. That doesn't paint behind the toolbar
    press(&input, VK_LBUTTON, 60, 20);
    drag_to(&input, 60, 90);
    release(&input);
    CHECK(get_color(60, 90) == COLOR_BLACK);

    press(&input, VK_LBUTTON, 50, 90);
    release(&input);
    CHECK(get_color(50, 90) == COLOR_RED);

    // Two quick clicks don't get connected, not even when the second one is on the toolbar
    press(&input, VK_LBUTTON, 20, 90);
    press(&input, VK_LBUTTON, 80, 90);
    CHECK(get_color(35, 90) == COLOR_BLACK);
    press(&input, VK_LBUTTON, 60, 20);
    release(&input);
    CHECK(get_color(70, 55) == COLOR_BLACK);

    // The right button erases
    press(&input, VK_RBUTTON, 50, 70);
    release(&input);
    CHECK(get_color(50, 70) == COLOR_BLACK);
    CHECK(get_color(20, 70) == COLOR_WHITE);

    press(&input, 'C', 0, 0);
    release(&input);
    CHECK(get_color(20, 70) == COLOR_BLACK);
    CHECK(!drew_outside());

    free_paint_demo();
}

// Nothing that is off the screen can write outside of the frame
static void test_clipping(void)
{
    clear();

    for (int x = -100; x <= 200; x += 50)
    {
        for (int y = -100; y <= 200; y += 50)
        {
            draw_everything_at((Vec2D){x, y});
        }
    }

    CHECK(!drew_outside());
}

static void test_vectors(void)
{
    Vec2D a = {1, 2};
    Vec2D b = {3, 5};
    CHECK(vec2d_add(a, b).x == 4);
    CHECK(vec2d_sub(a, b).y == -3);
    CHECK(vec2d_mul(a, b).y == 10);
}

#ifndef _WIN32
// The amount of calls after which the window closes
#define CLOSE_AFTER 50

static Frame *window_frame;
static int calls = 0;
static int clicks = 0;
static int keys = 0;
static int resizes = 0;
static int quits = 0;
static int focus_losses = 0;

static void set_window_size(int width, int height)
{
    fake_client_rect = (RECT){0, 0, width, height};
}

static void count_message(MSG message)
{
    calls++;
    clicks += event_mousedown(message);
    keys += event_keydown(message);
    resizes += event_resize(message);
    quits += event_quit(message);
    focus_losses += message.message == WM_KILLFOCUS;
}

// Dragging the border of a window doesn't return to the message loop until it's done, so the
// callback has to be called in the meantime
static void test_live_resize(void)
{
    int old_resizes = resizes;
    WindowProcessMessage(NULL, WM_ENTERSIZEMOVE, 0, 0);
    WindowProcessMessage(NULL, WM_SIZE, 0, 0);
    WindowProcessMessage(NULL, WM_SIZE, 0, 0);
    CHECK(resizes == old_resizes + 2);
    WindowProcessMessage(NULL, WM_EXITSIZEMOVE, 0, 0);
}

static void callback(MSG message)
{
    count_message(message);

    if (calls == CLOSE_AFTER / 2)
    {
        test_live_resize();
        WindowProcessMessage(NULL, WM_KILLFOCUS, 0, 0);
    }

    if (calls == CLOSE_AFTER)
    {
        WindowProcessMessage(NULL, WM_DESTROY, 0, 0);
    }

    if (event_resize(message))
    {
        set_window_size(640, 480);
        size_frame(message.hwnd, window_frame);
    }

    clear_wnd(window_frame, COLOR_WHITE);
    update_frame(window_frame);
}

static void test_new_frame(void)
{
    set_window_size(20, 10);
    window_frame = init_frame(NULL);
    CHECK(window_frame->width == 20);
    CHECK(window_frame->height == 10);
    CHECK(window_frame->bitmap_info->bmiHeader.biClrUsed == 0);
    CHECK(fake_open_contexts == 1);
}

static void test_message_context(void)
{
    // Every message is passed on once, even if there are more of them at the same time.
    // Clicking also resizes the window
    fake_post(WM_LBUTTONDOWN);
    fake_post(WM_KEYDOWN);
    fake_post(WM_MOUSEMOVE);
    open_message_context(callback);

    CHECK(clicks == 1);
    CHECK(keys == 1);
    CHECK(resizes == 1 + 2);
    CHECK(quits == 1);
    CHECK(focus_losses == 1);
}

static void test_mouse_capture(void)
{
    // The mouse is captured until every button is released
    WindowProcessMessage(NULL, WM_LBUTTONDOWN, MK_LBUTTON, 0);
    CHECK(fake_is_captured);
    WindowProcessMessage(NULL, WM_RBUTTONUP, MK_LBUTTON, 0);
    CHECK(fake_is_captured);
    WindowProcessMessage(NULL, WM_LBUTTONUP, 0, 0);
    CHECK(!fake_is_captured);

    // The background isn't cleared before drawing
    CHECK(WindowProcessMessage(NULL, WM_ERASEBKGND, 0, 0) == 1);
}

static void test_resized_frame(void)
{
    // The frame follows the size of the window
    CHECK(window_frame->width == 640);
    CHECK(window_frame->bitmap_info->bmiHeader.biHeight == -480);
    CHECK(window_frame->pixels[640 * 480 - 1] == COLOR_WHITE);

    // Even if it's minimized
    set_window_size(0, 0);
    size_frame(NULL, window_frame);
    clear_wnd(window_frame, COLOR_WHITE);
    CHECK(window_frame->width == 0);
    CHECK(window_frame->pixels != NULL);
}

static void test_update_message(void)
{
    MSG message;
    fake_post(WM_KEYDOWN);
    update_message(&message);
    CHECK(event_keydown(message));

    // An old message isn't kept
    update_message(&message);
    CHECK(!event_keydown(message));

    // A message after the quit one doesn't replace it, or the window's loop would never stop
    fake_post(WM_QUIT);
    fake_post(WM_KEYDOWN);
    update_message(&message);
    CHECK(event_quit(message));
    update_message(&message);
    CHECK(event_keydown(message));
}

static void test_window(void)
{
    WNDCLASS *wnd_class = init_wnd_class(L"test", NULL);
    CHECK(wnd_class != NULL);

    test_new_frame();
    test_message_context();
    test_resized_frame();
    test_update_message();
    test_mouse_capture();

    free_frame(NULL, window_frame);
    free(wnd_class);
    CHECK(fake_open_contexts == 0);
}
#endif

int main(void)
{
    test_vectors();
    test_frame_at();
    test_pixel();

    test_lines_in_every_direction();
    test_thick_lines();
    test_angled_lines();

    test_rectangle();
    test_polygon();
    test_circle();
    test_circle_sides();
    test_circle_border();
    test_ellipse();
    test_filled_rectangle();
    test_filled_ellipse();
    test_filled_polygon();
    test_clipping();
    test_clipped_lines();
    test_far_away_shapes();

    test_keys();
    test_mouse();
    test_paint();

#ifndef _WIN32
    test_window();
#endif

    bool passed = failures == 0;
    printf("%s\n", passed ? "All tests passed" : "Some tests failed");

    return passed ? 0 : 1;
}
