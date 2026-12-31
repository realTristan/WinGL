// The drawing tests. They never open a window. On Windows these use the real windows.h, and
// everywhere else they use the fake one in tests/win32, which can test the window as well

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

#define WHITE 0x00FFFFFF
#define SIZE 100

static int failures = 0;

#define CHECK(condition)                                                                                     \
    if (!(condition))                                                                                        \
    {                                                                                                        \
        failures++;                                                                                          \
        fprintf(stderr, "FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition);                               \
    }

// The pixels in the middle are the frame. If something is drawn outside of it, then the
// pixels around it change
static uint32_t memory[SIZE * SIZE * 3];
static Frame frame = {.width = SIZE, .height = SIZE, .pixels = memory + SIZE * SIZE};

static void clear(void)
{
    for (int i = 0; i < SIZE * SIZE * 3; i++)
    {
        memory[i] = 0;
    }
}

static bool drew_outside(void)
{
    for (int i = 0; i < SIZE * SIZE; i++)
    {
        if (memory[i] != 0 || memory[i + SIZE * SIZE * 2] != 0)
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

    for (int i = 0; i < SIZE * SIZE; i++)
    {
        total += frame.pixels[i] != 0;
    }

    return total;
}

static void test_pixel(void)
{
    CHECK(frame_at(&frame, (Vec2D){0, 0}) == frame.pixels);
    CHECK(frame_at(&frame, (Vec2D){SIZE - 1, SIZE - 1}) == frame.pixels + SIZE * SIZE - 1);
    CHECK(frame_at(&frame, (Vec2D){-1, 5}) == NULL && frame_at(&frame, (Vec2D){SIZE, 5}) == NULL);
    CHECK(frame_at(&frame, (Vec2D){5, -1}) == NULL && frame_at(&frame, (Vec2D){5, SIZE}) == NULL);

    clear();
    draw_pixel(&frame, (Vec2D){3, 4}, WHITE);
    draw_pixel(&frame, (Vec2D){-1, -1}, WHITE);
    draw_pixel(&frame, (Vec2D){SIZE, SIZE}, WHITE);
    CHECK(count() == 1 && is_set(3, 4));
    clear_wnd(&frame, WHITE);
    CHECK(count() == SIZE * SIZE && !drew_outside());
}

static void test_lines(void)
{
    // Lines in every direction have the right length, and start where they should
    for (int x = -30; x <= 30; x += 5)
    {
        for (int y = -30; y <= 30; y += 5)
        {
            clear();
            draw_positioned_line(&frame, (Vec2D){50, 50}, (Vec2D){50 + x, 50 + y}, WHITE, 1);
            int length = abs(x) > abs(y) ? abs(x) : abs(y);
            CHECK(count() == length);
            CHECK(length == 0 || (is_set(50, 50) && !is_set(50 + x, 50 + y)));
        }
    }

    // A thick line has the same amount of pixels everywhere
    clear();
    draw_positioned_line(&frame, (Vec2D){10, 10}, (Vec2D){40, 90}, WHITE, 5);
    CHECK(count() == 80 * 5);
    clear();
    draw_positioned_line(&frame, (Vec2D){90, 40}, (Vec2D){10, 10}, WHITE, 5);
    CHECK(count() == 80 * 5);
}

static void test_angled_lines(void)
{
    // 60 degrees goes half of the length to the right
    clear();
    draw_angled_line(&frame, (Vec2D){10, 10}, 60, 40, WHITE, 1);
    CHECK(is_set(10, 10) && is_set(29, 44) && !is_set(30, 45) && count() == 35);

    // More than 90 goes to the left
    clear();
    draw_angled_line(&frame, (Vec2D){50, 50}, 180, 20, WHITE, 1);
    CHECK(is_set(50, 50) && is_set(31, 50) && !is_set(51, 50) && count() == 20);
    clear();
    draw_angled_line(&frame, (Vec2D){50, 50}, 270, 20, WHITE, 1);
    CHECK(is_set(50, 50) && is_set(50, 31) && count() == 20);
}

static void test_shapes(void)
{
    // The border of a rectangle, including all of its corners
    clear();
    draw_rectangle(&frame, (Vec2D){10, 20}, (Vec2D){30, 40}, WHITE, 3);
    CHECK(count() == 33 * 43 - 27 * 37);
    CHECK(is_set(10, 20) && is_set(42, 20) && is_set(10, 62) && is_set(42, 62));
    CHECK(!is_set(25, 40));

    clear();
    draw_polygon(&frame, (Vec2D[]){{10, 10}, {80, 20}, {40, 80}}, 3, WHITE, 1);
    CHECK(is_set(10, 10) && is_set(80, 20) && is_set(40, 80) && !is_set(43, 36));
    clear();
    draw_polygon(&frame, (Vec2D[]){{10, 10}, {80, 20}}, 2, WHITE, 1);
    CHECK(count() == 0);

    // Every pixel of the circle is in between its inner and outer radius
    clear();
    draw_circle(&frame, (Vec2D){50, 50}, 40, 5, 128);

    for (int x = 0; x < SIZE; x++)
    {
        for (int y = 0; y < SIZE; y++)
        {
            double distance = hypot(x - 50, y - 50);
            CHECK(!is_set(x, y) || (distance <= 40.01 && distance >= 34.9));
            CHECK(is_set(x, y) || distance > 39.9 || distance < 35.1);
        }
    }

    // With 4 sides, the circle is a diamond
    clear();
    draw_circle(&frame, (Vec2D){50, 50}, 40, 100, 4);
    CHECK(is_set(50, 50) && is_set(88, 50) && is_set(50, 12) && is_set(68, 68) && !is_set(72, 72));
    clear();
    draw_circle(&frame, (Vec2D){50, 50}, 40, 5, 0);
    CHECK(count() == 0);

    clear();
    draw_ellipse(&frame, (Vec2D){50, 50}, 40, 20, WHITE, 2);
    CHECK(is_set(10, 50) && is_set(90, 50) && is_set(50, 30) && is_set(50, 70));
    CHECK(!is_set(50, 50) && !is_set(13, 50) && !is_set(50, 28));
}

// Nothing that is off the screen can write outside of the frame
static void test_clipping(void)
{
    clear();

    for (int x = -100; x <= 200; x += 50)
    {
        for (int y = -100; y <= 200; y += 50)
        {
            for (int angle = 0; angle < 360; angle += 45)
            {
                draw_angled_line(&frame, (Vec2D){x, y}, angle, 150, WHITE, 5);
            }

            draw_circle(&frame, (Vec2D){x, y}, 60, 5, 64);
            draw_ellipse(&frame, (Vec2D){x, y}, 60, 30, WHITE, 5);
            draw_rectangle(&frame, (Vec2D){x, y}, (Vec2D){120, 80}, WHITE, 5);
        }
    }

    CHECK(!drew_outside());
}

static void test_vectors(void)
{
    Vec2D a = {1, 2}, b = {3, 5};
    CHECK(vec2d_add(a, b).x == 4 && vec2d_sub(a, b).y == -3 && vec2d_mul(a, b).y == 10);
}

#ifndef _WIN32
static Frame *window_frame;
static int calls, clicks, keys, resizes, quits;

static void callback(MSG message)
{
    // Close the window after everything else is done
    calls++;

    if (calls == 50)
    {
        WindowProcessMessage(NULL, WM_DESTROY, 0, 0);
    }

    clicks += event_mousedown(message);
    keys += event_keydown(message);
    quits += event_quit(message);

    if (event_resize(message))
    {
        resizes++;
        fake_client_rect = (RECT){0, 0, 640, 480};
        size_frame(message.hwnd, window_frame);
    }

    clear_wnd(window_frame, WHITE);
    update_frame(window_frame);
}

static void test_window(void)
{
    WNDCLASS *wnd_class = init_wnd_class(L"test", NULL);
    CHECK(wnd_class != NULL);
    fake_client_rect = (RECT){0, 0, 20, 10};
    window_frame = init_frame(NULL);
    CHECK(window_frame->width == 20 && window_frame->height == 10);
    CHECK(window_frame->bitmap_info->bmiHeader.biClrUsed == 0);
    CHECK(fake_open_contexts == 1);

    // Every message is passed on once, even if there are more of them at the same time
    fake_post(WM_LBUTTONDOWN);
    fake_post(WM_KEYDOWN);
    fake_post(WM_MOUSEMOVE);
    open_message_context(callback);
    CHECK(clicks == 1 && keys == 1 && resizes == 1 && quits == 1);

    // The frame follows the size of the window, even if it's minimized
    CHECK(window_frame->width == 640 && window_frame->bitmap_info->bmiHeader.biHeight == -480);
    CHECK(window_frame->pixels[640 * 480 - 1] == WHITE);
    fake_client_rect = (RECT){0, 0, 0, 0};
    size_frame(NULL, window_frame);
    clear_wnd(window_frame, WHITE);
    CHECK(window_frame->width == 0 && window_frame->pixels != NULL);

    // An old message isn't kept
    MSG message;
    fake_post(WM_KEYDOWN);
    update_message(&message);
    CHECK(event_keydown(message));
    update_message(&message);
    CHECK(!event_keydown(message));

    free_frame(NULL, window_frame);
    free(wnd_class);
    CHECK(fake_open_contexts == 0);
}
#endif

int main(void)
{
    test_pixel();
    test_lines();
    test_angled_lines();
    test_shapes();
    test_clipping();
    test_vectors();
#ifndef _WIN32
    test_window();
#endif

    printf(failures == 0 ? "All tests passed\n" : "Some tests failed\n");

    return failures == 0 ? 0 : 1;
}
