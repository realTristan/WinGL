#include "windows.h"

RECT fake_client_rect;
int fake_open_contexts = 0;
bool fake_is_captured = false;

#define QUEUE_SIZE 16

static MSG queue[QUEUE_SIZE];
static int queue_start = 0;
static int queue_end = 0;
static WNDPROC window_process = NULL;

void fake_post(UINT message)
{
    queue[queue_end % QUEUE_SIZE] = (MSG){.message = message};
    queue_end++;
}

BOOL PeekMessageW(MSG *message, HWND wnd, UINT min, UINT max, UINT remove)
{
    (void)wnd;
    (void)min;
    (void)max;
    (void)remove;

    if (queue_start == queue_end)
    {
        return 0;
    }

    *message = queue[queue_start % QUEUE_SIZE];
    queue_start++;

    return 1;
}

LRESULT DispatchMessageW(const MSG *message)
{
    // Clicking resizes the window, which sends WM_SIZE without using the queue
    if (message->message == WM_LBUTTONDOWN)
    {
        window_process(message->hwnd, WM_SIZE, 0, 0);
    }

    return window_process(message->hwnd, message->message, message->wParam, message->lParam);
}

BOOL GetClientRect(HWND wnd, RECT *rect)
{
    (void)wnd;
    *rect = fake_client_rect;

    return 1;
}

HDC GetDC(HWND wnd)
{
    (void)wnd;
    fake_open_contexts++;

    return NULL;
}

int ReleaseDC(HWND wnd, HDC dc)
{
    (void)wnd;
    (void)dc;
    fake_open_contexts--;

    return 1;
}

HWND SetCapture(HWND wnd)
{
    (void)wnd;
    fake_is_captured = true;

    return NULL;
}

BOOL ReleaseCapture(void)
{
    fake_is_captured = false;

    return 1;
}

BOOL TranslateMessage(const MSG *message)
{
    (void)message;

    return 0;
}

LRESULT DefWindowProcW(HWND wnd, UINT message, WPARAM w, LPARAM l)
{
    (void)wnd;
    (void)message;
    (void)w;
    (void)l;

    return 0;
}

void PostQuitMessage(int code)
{
    (void)code;
    fake_post(WM_QUIT);
}

void Sleep(DWORD time)
{
    (void)time;
}

int MultiByteToWideChar(UINT page, DWORD flags, const char *in, int in_size, wchar_t *out, int out_size)
{
    (void)page;
    (void)flags;
    (void)in;
    (void)in_size;
    (void)out;
    (void)out_size;

    return 0;
}

HWND CreateWindowW(const wchar_t *class_name,
                   const wchar_t *title,
                   DWORD style,
                   int x,
                   int y,
                   int width,
                   int height,
                   HWND parent,
                   void *menu,
                   HINSTANCE instance,
                   void *param)
{
    (void)class_name;
    (void)title;
    (void)style;
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)parent;
    (void)menu;
    (void)instance;
    (void)param;

    return NULL;
}

BOOL ShowWindow(HWND wnd, int command)
{
    (void)wnd;
    (void)command;

    return 1;
}

int MessageBoxA(HWND wnd, const char *text, const char *title, UINT type)
{
    (void)wnd;
    (void)text;
    (void)title;
    (void)type;

    return 1;
}

uint16_t RegisterClassW(const WNDCLASSW *wnd_class)
{
    window_process = wnd_class->lpfnWndProc;

    return 1;
}

HICON LoadIcon(HINSTANCE instance, const void *name)
{
    (void)instance;
    (void)name;

    return NULL;
}

HCURSOR LoadCursor(HINSTANCE instance, const void *name)
{
    (void)instance;
    (void)name;

    return NULL;
}

int StretchDIBits(HDC dc,
                  int x,
                  int y,
                  int width,
                  int height,
                  int src_x,
                  int src_y,
                  int src_width,
                  int src_height,
                  const void *pixels,
                  const BITMAPINFO *info,
                  UINT usage,
                  DWORD operation)
{
    (void)dc;
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)src_x;
    (void)src_y;
    (void)src_width;
    (void)src_height;
    (void)pixels;
    (void)info;
    (void)usage;
    (void)operation;

    return height;
}
