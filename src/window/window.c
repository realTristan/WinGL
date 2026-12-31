#ifndef WINDOW_C
#define WINDOW_C

#include "window.h"
#include <windows.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "frame.h"
#include "../common/vec2d.h"

// Windows sends WM_SIZE straight to WindowProcessMessage instead of putting it in the message
// queue. It's saved here, so that open_message_context can pass it on
static MSG resize_message;
static bool was_resized = false;

// How long to wait when nothing happens, in milliseconds
#define IDLE_TIME 1

#define MAX_TITLE_LENGTH 255
#define BITS_PER_PIXEL 32

typedef enum MessageResult
{
    NO_MESSAGES,
    HAD_MESSAGES,
    HAD_QUIT
} MessageResult;

uint32_t *frame_at(Frame *frame, Vec2D pos)
{
    if (pos.x < 0 || pos.y < 0 || pos.x >= frame->width || pos.y >= frame->height)
    {
        return NULL;
    }

    return &frame->pixels[pos.x + pos.y * frame->width];
}

void close_wnd()
{
    PostQuitMessage(0);
}

void clear_wnd(Frame *frame, uint32_t color)
{
    for (int i = 0; i < frame->width * frame->height; i++)
    {
        frame->pixels[i] = color;
    }
}

int get_wnd_width(HWND wnd_handle)
{
    return get_wnd_size(wnd_handle).x;
}

int get_wnd_height(HWND wnd_handle)
{
    return get_wnd_size(wnd_handle).y;
}

Vec2D get_wnd_size(HWND wnd_handle)
{
    RECT client_rect;
    GetClientRect(wnd_handle, &client_rect);

    int width = client_rect.right - client_rect.left;
    int height = client_rect.bottom - client_rect.top;

    return (Vec2D){width, height};
}

// Handle the next message, if there is one. Returns false if there wasn't any
static bool handle_next_message(MSG *message)
{
    if (!PeekMessageW(message, NULL, 0, 0, PM_REMOVE))
    {
        return false;
    }

    TranslateMessage(message);
    DispatchMessageW(message);

    return true;
}

void update_message(MSG *message)
{
    // Don't leave the message from the last time in here
    *message = (MSG){0};

    bool had_message = true;

    while (had_message)
    {
        had_message = handle_next_message(message);
    }
}

// Call the function with every message that is waiting. This stops after a quit message
static MessageResult pass_on_messages(void (*function)(MSG))
{
    MessageResult result = NO_MESSAGES;
    MSG message;

    while (handle_next_message(&message))
    {
        function(message);
        result = HAD_MESSAGES;

        if (message.message == WM_QUIT)
        {
            return HAD_QUIT;
        }
    }

    return result;
}

// Call the function with the last resize. Returns false if there wasn't any
static bool pass_on_resize(void (*function)(MSG))
{
    if (!was_resized)
    {
        return false;
    }

    was_resized = false;
    function(resize_message);

    return true;
}

void open_message_context(void (*function)(MSG))
{
    for (;;)
    {
        MessageResult result = pass_on_messages(function);

        if (result == HAD_QUIT)
        {
            return;
        }

        bool had_resize = pass_on_resize(function);

        // Keep drawing when nothing happens, but don't use the whole CPU for it
        if (result == NO_MESSAGES && !had_resize)
        {
            function((MSG){0});
            Sleep(IDLE_TIME);
        }
    }
}

void update_frame(Frame *frame)
{
    StretchDIBits(frame->device_context,
                  0,
                  0,
                  frame->width,
                  frame->height,
                  0,
                  0,
                  frame->width,
                  frame->height,
                  frame->pixels,
                  frame->bitmap_info,
                  DIB_RGB_COLORS,
                  SRCCOPY);
}

void size_frame(HWND wnd_handle, Frame *frame)
{
    // Get the new width/height
    Vec2D size = get_wnd_size(wnd_handle);

    // The pixels have to fit the new size. A minimized window has a size of zero, but there
    // always has to be at least one pixel
    size_t bytes = sizeof(uint32_t) * size.x * size.y;
    size_t allocated_bytes = bytes > 0 ? bytes : sizeof(uint32_t);
    uint32_t *pixels = (uint32_t *)realloc(frame->pixels, allocated_bytes);

    if (pixels == NULL)
    {
        return;
    }

    memset(pixels, 0, bytes);
    frame->pixels = pixels;
    frame->width = size.x;
    frame->height = size.y;

    // The height is negative, since the first row of the pixels is at the top
    frame->bitmap_info->bmiHeader.biWidth = size.x;
    frame->bitmap_info->bmiHeader.biHeight = -size.y;
}

// Create the bitmap info. Returns NULL if there isn't enough memory
static BITMAPINFO *init_bitmap_info(void)
{
    // The fields that aren't set here have to be zero
    BITMAPINFO *bitmap_info = (BITMAPINFO *)calloc(1, sizeof(BITMAPINFO));

    if (bitmap_info == NULL)
    {
        return NULL;
    }

    bitmap_info->bmiHeader.biSize = sizeof(bitmap_info->bmiHeader);
    bitmap_info->bmiHeader.biPlanes = 1;
    bitmap_info->bmiHeader.biBitCount = BITS_PER_PIXEL;
    bitmap_info->bmiHeader.biCompression = BI_RGB;

    return bitmap_info;
}

Frame *init_frame(HWND wnd_handle)
{
    Frame *frame = (Frame *)calloc(1, sizeof(Frame));

    if (frame == NULL)
    {
        return NULL;
    }

    frame->bitmap_info = init_bitmap_info();

    if (frame->bitmap_info == NULL)
    {
        free(frame);

        return NULL;
    }

    frame->device_context = GetDC(wnd_handle);

    // Allocate the pixels
    size_frame(wnd_handle, frame);

    if (frame->pixels == NULL)
    {
        free_frame(wnd_handle, frame);

        return NULL;
    }

    return frame;
}

void free_frame(HWND wnd_handle, Frame *frame)
{
    ReleaseDC(wnd_handle, frame->device_context);
    free(frame->bitmap_info);
    free(frame->pixels);
    free(frame);
}

HWND init_wnd_handle(const wchar_t *class_name, char *title, HINSTANCE hInstance, INT nCmdShow)
{
    // The class name is wide, so the title has to be too
    wchar_t wide_title[MAX_TITLE_LENGTH + 1] = L"";
    MultiByteToWideChar(CP_UTF8, 0, title, -1, wide_title, MAX_TITLE_LENGTH);

    // Initialize the wnd handle
    HWND wnd_handle = CreateWindowW(class_name,
                                    wide_title,
                                    WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                                    CW_USEDEFAULT,
                                    CW_USEDEFAULT,
                                    CW_USEDEFAULT,
                                    CW_USEDEFAULT,
                                    NULL,
                                    NULL,
                                    hInstance,
                                    NULL);

    if (wnd_handle == NULL)
    {
        return NULL;
    }

    // Show the wnd
    ShowWindow(wnd_handle, nCmdShow);

    return wnd_handle;
}

// Save a resize for open_message_context
static void save_resize(HWND wnd_handle, UINT message, WPARAM wParam, LPARAM lParam)
{
    resize_message = (MSG){
        .hwnd = wnd_handle,
        .message = message,
        .wParam = wParam,
        .lParam = lParam,
    };

    was_resized = true;
}

LRESULT CALLBACK WindowProcessMessage(HWND wnd_handle, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_SIZE:
        save_resize(wnd_handle, message, wParam, lParam);

        return 0;

    case WM_DESTROY:
        close_wnd();

        return 0;

    default:
        return DefWindowProcW(wnd_handle, message, wParam, lParam);
    }
}

WNDCLASS *init_wnd_class(const wchar_t *class_name, HINSTANCE hInstance)
{
    // This has the same layout as WNDCLASS, which depends on if UNICODE is defined
    WNDCLASSW *wnd_class = (WNDCLASSW *)malloc(sizeof(WNDCLASSW));

    if (wnd_class == NULL)
    {
        return NULL;
    }

    *wnd_class = (WNDCLASSW){
        .style = CS_HREDRAW | CS_VREDRAW,
        .lpfnWndProc = WindowProcessMessage,
        .cbClsExtra = 0,
        .cbWndExtra = 0,
        .hInstance = hInstance,
        .hIcon = LoadIcon(NULL, IDI_APPLICATION),
        .hCursor = LoadCursor(NULL, IDC_ARROW),
        .hbrBackground = NULL,
        .lpszMenuName = NULL,
        .lpszClassName = class_name,
    };

    if (RegisterClassW(wnd_class) == 0)
    {
        free(wnd_class);

        return NULL;
    }

    return (WNDCLASS *)wnd_class;
}

#endif // WINDOW_C
