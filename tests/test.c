// The drawing tests. They never open a window. On Windows these use the real windows.h, and
// everywhere else they use the fake one in tests/win32, which can test the window as well

#include "common/colors.h"
#include "window/window.h"
#include "window/events.h"
#include "graphics/circle/circle.h"
#include "graphics/ellipse/ellipse.h"
#include "graphics/line/angled.h"
#include "graphics/line/positioned.h"
#include "graphics/pixel/pixel.h"
#include "graphics/polygon/polygon.h"
#include "graphics/rect/rect.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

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
}

static void callback(MSG message)
{
    count_message(message);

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
    CHECK(resizes == 1);
    CHECK(quits == 1);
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
}

static void test_window(void)
{
    WNDCLASS *wnd_class = init_wnd_class(L"test", NULL);
    CHECK(wnd_class != NULL);

    test_new_frame();
    test_message_context();
    test_resized_frame();
    test_update_message();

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
    test_ellipse();
    test_clipping();

#ifndef _WIN32
    test_window();
#endif

    bool passed = failures == 0;
    printf("%s\n", passed ? "All tests passed" : "Some tests failed");

    return passed ? 0 : 1;
}
