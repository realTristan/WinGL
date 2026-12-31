#ifndef MAIN
#define MAIN

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "window/window.h"
#include "window/events.h"
#include "window/frame.h"
#include "common/colors.h"
#include "common/vec2d.h"
#include "graphics/line/positioned.h"
#include "graphics/line/angled.h"
#include "graphics/circle/circle.h"
#include "graphics/ellipse/ellipse.h"
#include "graphics/polygon/polygon.h"
#include "graphics/rect/rect.h"

#define CLASS_NAME L"wnd_class"
#define WINDOW_TITLE "WinGL - Win32 Graphics Library"

#define LINE_WIDTH 5
#define LINE_LENGTH 100
#define CIRCLE_SIDES 100

// The frame. This is global since the message callback can't be given anything else
static Frame *frame;

static void draw_positioned_lines(void)
{
    draw_positioned_line(frame, (Vec2D){100, 300}, (Vec2D){200, 480}, COLOR_WHITE, LINE_WIDTH);
    draw_positioned_line(frame, (Vec2D){600, 100}, (Vec2D){600, 300}, COLOR_WHITE, LINE_WIDTH);
    draw_positioned_line(frame, (Vec2D){300, 100}, (Vec2D){500, 100}, COLOR_WHITE, LINE_WIDTH);
}

static void draw_angled_lines(void)
{
    draw_angled_line(frame, (Vec2D){400, 400}, 45, LINE_LENGTH, COLOR_WHITE, LINE_WIDTH);
    draw_angled_line(frame, (Vec2D){200, 600}, 0, LINE_LENGTH, COLOR_WHITE, LINE_WIDTH);
    draw_angled_line(frame, (Vec2D){800, 500}, 135, LINE_LENGTH, COLOR_WHITE, LINE_WIDTH);
}

static void draw_shapes(void)
{
    Vec2D triangle[] = {{60, 100}, {200, 60}, {240, 200}};
    int num_points = sizeof(triangle) / sizeof(triangle[0]);

    draw_circle(frame, (Vec2D){400, 400}, 100, LINE_WIDTH, CIRCLE_SIDES);
    draw_ellipse(frame, (Vec2D){760, 330}, 100, 50, COLOR_CYAN, LINE_WIDTH);
    draw_rectangle(frame, (Vec2D){700, 100}, (Vec2D){120, 80}, COLOR_RED, LINE_WIDTH);
    draw_polygon(frame, triangle, num_points, COLOR_GREEN, LINE_WIDTH);
}

/**
 * @brief Callback function for the message context
 *
 * @param message The message
 * @return void
 */
void message_callback(MSG message)
{
    // The window is already gone when it quits
    if (event_quit(message))
    {
        return;
    }

    if (event_resize(message))
    {
        size_frame(message.hwnd, frame);
    }

    clear_wnd(frame, COLOR_BLACK);

    draw_positioned_lines();
    draw_angled_lines();
    draw_shapes();

    update_frame(frame);
}

/**
 * @brief Opens the window, and draws in it until it's closed
 *
 * @param hInstance The instance of the program
 * @param nCmdShow The command show
 * @return int The exit code
 */
static int run_window(HINSTANCE hInstance, INT nCmdShow)
{
    HWND wnd_handle = init_wnd_handle(CLASS_NAME, WINDOW_TITLE, hInstance, nCmdShow);

    if (wnd_handle == NULL)
    {
        printf("Failed to initialize the window handle\n");

        return 1;
    }

    printf("Window handle initialized\n");

    frame = init_frame(wnd_handle);

    if (frame == NULL)
    {
        printf("Failed to initialize the frame\n");

        return 1;
    }

    printf("Frame initialized\n");

    // This returns when the window is closed
    open_message_context(message_callback);
    free_frame(wnd_handle, frame);

    return 0;
}

/**
 * @brief The entry point of the program
 *
 * @param hInstance The instance of the program
 * @param hPrevInstance The previous instance of the program
 * @param lpCmdLine The command line arguments
 * @param nCmdShow The command show
 * @return int The exit code
 */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, INT nCmdShow)
{
    // WinMain needs these, but the program doesn't
    (void)hPrevInstance;
    (void)lpCmdLine;

    WNDCLASS *wnd_class = init_wnd_class(CLASS_NAME, hInstance);

    if (wnd_class == NULL)
    {
        printf("Failed to initialize the window class\n");

        return 1;
    }

    printf("Window class initialized\n");

    int exit_code = run_window(hInstance, nCmdShow);
    free(wnd_class);

    return exit_code;
}

#endif // MAIN
