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
    RECT client_rect;
    GetClientRect(wnd_handle, &client_rect);

    return client_rect.right - client_rect.left;
}

int get_wnd_height(HWND wnd_handle)
{
    RECT client_rect;
    GetClientRect(wnd_handle, &client_rect);

    return client_rect.bottom - client_rect.top;
}

Vec2D get_wnd_size(HWND wnd_handle)
{
    RECT client_rect;
    GetClientRect(wnd_handle, &client_rect);

    return (Vec2D){client_rect.right - client_rect.left, client_rect.bottom - client_rect.top};
}

void update_message(MSG *message)
{
    // Don't leave the message from the last time in here
    *message = (MSG){0};
    while (PeekMessageW(message, NULL, 0, 0, PM_REMOVE))
    {
        TranslateMessage(message);
        DispatchMessageW(message);
    }
}

void open_message_context(void (*function)(MSG))
{
    for (;;)
    {
        bool had_message = false;
        MSG message;

        while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&message);
            DispatchMessageW(&message);
            function(message);
            had_message = true;

            if (message.message == WM_QUIT)
            {
                return;
            }
        }

        if (was_resized)
        {
            was_resized = false;
            function(resize_message);
            had_message = true;
        }

        // Keep drawing when nothing happens, but don't use the whole CPU for it
        if (!had_message)
        {
            function((MSG){0});
            Sleep(1);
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

    // The pixels have to fit the new size. A minimized window has a size of zero
    size_t bytes = sizeof(uint32_t) * size.x * size.y;
    uint32_t *pixels = (uint32_t *)realloc(frame->pixels, bytes > 0 ? bytes : sizeof(uint32_t));

    if (pixels == NULL)
    {
        return;
    }

    memset(pixels, 0, bytes);
    frame->pixels = pixels;
    frame->width = size.x;
    frame->height = size.y;

    // Update the bitmap info
    frame->bitmap_info->bmiHeader.biWidth = size.x;
    frame->bitmap_info->bmiHeader.biHeight = -size.y;
}

Frame *init_frame(HWND wnd_handle)
{
    Frame *frame = (Frame *)calloc(1, sizeof(Frame));

    if (frame == NULL)
    {
        return NULL;
    }

    // The fields that aren't set here have to be zero
    frame->bitmap_info = (BITMAPINFO *)calloc(1, sizeof(BITMAPINFO));

    if (frame->bitmap_info == NULL)
    {
        free(frame);

        return NULL;
    }

    frame->bitmap_info->bmiHeader.biSize = sizeof(frame->bitmap_info->bmiHeader);
    frame->bitmap_info->bmiHeader.biPlanes = 1;
    frame->bitmap_info->bmiHeader.biBitCount = 32;
    frame->bitmap_info->bmiHeader.biCompression = BI_RGB;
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
    wchar_t wide_title[256] = L"";
    MultiByteToWideChar(CP_UTF8, 0, title, -1, wide_title, 255);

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

LRESULT CALLBACK WindowProcessMessage(HWND wnd_handle, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_SIZE:
        resize_message = (MSG){.hwnd = wnd_handle, .message = message, .wParam = wParam, .lParam = lParam};
        was_resized = true;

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

    *wnd_class = (WNDCLASSW){.style = CS_HREDRAW | CS_VREDRAW,
                             .lpfnWndProc = WindowProcessMessage,
                             .cbClsExtra = 0,
                             .cbWndExtra = 0,
                             .hInstance = hInstance,
                             .hIcon = LoadIcon(NULL, IDI_APPLICATION),
                             .hCursor = LoadCursor(NULL, IDC_ARROW),
                             .hbrBackground = (HBRUSH)(0x00000000),
                             .lpszMenuName = NULL,
                             .lpszClassName = class_name};

    if (RegisterClassW(wnd_class) == 0)
    {
        free(wnd_class);

        return NULL;
    }

    return (WNDCLASS *)wnd_class;
}

#endif // WINDOW_C
