#ifndef MAIN
#define MAIN

#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "window/window.h"
#include "window/events.h"
#include "window/frame.h"
#include "window/input.h"
#include "testing/paint.h"
#include "testing/shapes.h"

#define CLASS_NAME L"wnd_class"
#define WINDOW_TITLE "WinGL - Win32 Graphics Library"
#define MAX_ERROR_LENGTH 256

typedef struct Demo
{
    const char *name;
    void (*draw)(Frame *frame, const Input *input);
} Demo;

// The first one is started when there is no name given
static const Demo DEMOS[] = {
    {"shapes", draw_shapes_demo},
    {"paint", draw_paint_demo},
};

#define NUM_DEMOS ((int)(sizeof(DEMOS) / sizeof(DEMOS[0])))

// These are global since the message callback can't be given anything else
static const Demo *demo;
static Frame *frame;
static Input input = {0};
static bool has_changed = false;

// Show an error in a message box. A program with a window usually doesn't have a console, so
// nobody would see it if it was printed
static void show_error(const char *text)
{
    MessageBoxA(NULL, text, WINDOW_TITLE, MB_ICONERROR);
}

static void show_unknown_demo(const char *name)
{
    char text[MAX_ERROR_LENGTH];
    snprintf(text, sizeof(text), "Unknown demo: %s. The demos are shapes and paint", name);
    show_error(text);
}

static void draw_demo(void)
{
    demo->draw(frame, &input);
    update_frame(frame);
    input_end_frame(&input);
    has_changed = false;
}

/**
 * @brief Callback function for the message context
 *
 * @param message The message
 * @return void
 */
static void message_callback(MSG message)
{
    // The window is already gone when it quits
    if (event_quit(message))
    {
        return;
    }

    if (event_resize(message))
    {
        size_frame(message.hwnd, frame);
        draw_demo();

        return;
    }

    if (!event_none(message))
    {
        input_update(&input, message);
        has_changed = true;

        return;
    }

    // Only draw once after all of the messages, and not at all if nothing happened
    if (has_changed)
    {
        draw_demo();
    }
}

/**
 * @brief Finds a demo by its name
 *
 * @param name The name. If it's empty then this is the first demo
 * @return const Demo* The demo, or NULL if there is none
 */
static const Demo *find_demo(const char *name)
{
    if (name[0] == '\0')
    {
        return &DEMOS[0];
    }

    for (int i = 0; i < NUM_DEMOS; i++)
    {
        if (strcmp(DEMOS[i].name, name) == 0)
        {
            return &DEMOS[i];
        }
    }

    return NULL;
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
        show_error("Failed to initialize the window handle");

        return 1;
    }

    printf("Window handle initialized\n");

    frame = init_frame(wnd_handle);

    if (frame == NULL)
    {
        show_error("Failed to initialize the frame");

        return 1;
    }

    printf("Frame initialized\n");

    // This returns when the window is closed
    open_message_context(message_callback);
    free_frame(wnd_handle, frame);
    free_paint_demo();

    return 0;
}

/**
 * @brief The entry point of the program
 *
 * @param hInstance The instance of the program
 * @param hPrevInstance The previous instance of the program
 * @param lpCmdLine The command line arguments. This is the name of the demo
 * @param nCmdShow The command show
 * @return int The exit code
 */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, INT nCmdShow)
{
    // WinMain needs this, but the program doesn't
    (void)hPrevInstance;

    demo = find_demo(lpCmdLine);

    if (demo == NULL)
    {
        show_unknown_demo(lpCmdLine);

        return 1;
    }

    WNDCLASS *wnd_class = init_wnd_class(CLASS_NAME, hInstance);

    if (wnd_class == NULL)
    {
        show_error("Failed to initialize the window class");

        return 1;
    }

    printf("Window class initialized\n");

    int exit_code = run_window(hInstance, nCmdShow);
    free(wnd_class);

    return exit_code;
}

#endif // MAIN
