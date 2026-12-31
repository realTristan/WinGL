#ifndef MAIN
#define MAIN

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "window/window.h"
#include "window/events.h"
#include "window/frame.h"
#include "common/vec2d.h"
#include "graphics/line/positioned.h"
#include "graphics/line/angled.h"
#include "graphics/circle/circle.h"
#include "graphics/ellipse/ellipse.h"
#include "graphics/polygon/polygon.h"
#include "graphics/rect/rect.h"

// The frame
static Frame *frame;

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

    // If the window is resized
    if (event_resize(message))
    {
        size_frame(message.hwnd, frame);
    }

    // Clear the screen to black
    clear_wnd(frame, 0x00000000);

    // Draw positioned lines on the screen
    draw_positioned_line(frame, (Vec2D){100, 300}, (Vec2D){200, 480}, 0x00FFFFFF, 5);
    draw_positioned_line(frame, (Vec2D){600, 100}, (Vec2D){600, 300}, 0x00FFFFFF, 5);
    draw_positioned_line(frame, (Vec2D){300, 100}, (Vec2D){500, 100}, 0x00FFFFFF, 5);

    // Draw angled lines on the screen
    draw_angled_line(frame, (Vec2D){400, 400}, 45, 100, 0x00FFFFFF, 5);
    draw_angled_line(frame, (Vec2D){200, 600}, 0, 100, 0x00FFFFFF, 5);
    draw_angled_line(frame, (Vec2D){800, 500}, 135, 100, 0x00FFFFFF, 5);

    // Draw a circle and an ellipse on the screen
    draw_circle(frame, (Vec2D){400, 400}, 100, 5, 100);
    draw_ellipse(frame, (Vec2D){760, 330}, 100, 50, 0x0000FFFF, 5);

    // Draw a rectangle and a polygon on the screen
    draw_rectangle(frame, (Vec2D){700, 100}, (Vec2D){120, 80}, 0x00FF0000, 5);
    draw_polygon(frame, (Vec2D[]){{60, 100}, {200, 60}, {240, 200}}, 3, 0x0000FF00, 5);

    // Update the frame
    update_frame(frame);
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

    // Create and register a new window class
    WNDCLASS *wnd_class = init_wnd_class(L"wnd_class", hInstance);

    if (wnd_class == NULL)
    {
        printf("Failed to initialize the window class\n");

        return 1;
    }

    printf("Window class initialized\n");

    // Show the wnd
    HWND wnd_handle = init_wnd_handle(L"wnd_class", "WinGL - Win32 Graphics Library", hInstance, nCmdShow);

    if (wnd_handle == NULL)
    {
        printf("Failed to initialize the window handle\n");
        free(wnd_class);

        return 1;
    }

    printf("Window handle initialized\n");

    // Initialize the frame
    frame = init_frame(wnd_handle);

    if (frame == NULL)
    {
        printf("Failed to initialize the frame\n");
        free(wnd_class);

        return 1;
    }

    printf("Frame initialized\n");

    // Loop for handling messages
    open_message_context(message_callback);

    // Exit the program
    free_frame(wnd_handle, frame);
    free(wnd_class);

    return 0;
}

#endif // MAIN
