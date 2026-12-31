// The part of windows.h that WinGL uses, so that the tests can run without Windows. There's
// no real window: the tests set its size, and which messages it gets

#ifndef TESTS_WIN32_WINDOWS_H
#define TESTS_WIN32_WINDOWS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

#define CALLBACK
#define WINAPI

typedef int BOOL;
typedef int INT;
typedef unsigned int UINT;
typedef char *PSTR;
typedef uint32_t DWORD;
typedef uintptr_t WPARAM;
typedef intptr_t LPARAM;
typedef intptr_t LRESULT;
typedef struct Handle *HWND;
typedef struct Handle *HDC;
typedef struct Handle *HINSTANCE;
typedef struct Handle *HICON;
typedef struct Handle *HCURSOR;
typedef struct Handle *HBRUSH;
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);

typedef struct
{
    int left;
    int top;
    int right;
    int bottom;
} RECT;

typedef struct
{
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
} MSG;

typedef struct
{
    DWORD biSize;
    int biWidth;
    int biHeight;
    int biPlanes;
    int biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
} BITMAPINFOHEADER;

typedef struct
{
    BITMAPINFOHEADER bmiHeader;
    DWORD bmiColors[1];
} BITMAPINFO;

typedef struct
{
    UINT style;
    WNDPROC lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    const wchar_t *lpszMenuName;
    const wchar_t *lpszClassName;
} WNDCLASSW, WNDCLASS;

enum
{
    WM_NULL = 0x0000,
    WM_DESTROY = 0x0002,
    WM_SIZE = 0x0005,
    WM_KILLFOCUS = 0x0008,
    WM_QUIT = 0x0012,
    WM_ERASEBKGND = 0x0014,
    WM_KEYDOWN = 0x0100,
    WM_KEYUP = 0x0101,
    WM_CHAR = 0x0102,
    WM_SYSKEYDOWN = 0x0104,
    WM_SYSKEYUP = 0x0105,
    WM_MOUSEMOVE = 0x0200,
    WM_LBUTTONDOWN = 0x0201,
    WM_LBUTTONUP = 0x0202,
    WM_RBUTTONDOWN = 0x0204,
    WM_RBUTTONUP = 0x0205,
    WM_MBUTTONDOWN = 0x0207,
    WM_MBUTTONUP = 0x0208,
    WM_MOUSEWHEEL = 0x020A,
    WM_ENTERSIZEMOVE = 0x0231,
    WM_EXITSIZEMOVE = 0x0232,
    WM_MOUSEHOVER = 0x02A1,
    WM_MOUSELEAVE = 0x02A3
};

enum
{
    VK_LBUTTON = 0x01,
    VK_RBUTTON = 0x02,
    VK_MBUTTON = 0x04,
    VK_SPACE = 0x20
};

#define MK_LBUTTON 0x01
#define MK_RBUTTON 0x02
#define MK_MBUTTON 0x10
#define WHEEL_DELTA 120

#define LOWORD(value) ((uint16_t)((uintptr_t)(value) & 0xFFFF))
#define HIWORD(value) ((uint16_t)(((uintptr_t)(value) >> 16) & 0xFFFF))

#define PM_REMOVE 1
#define BI_RGB 0
#define DIB_RGB_COLORS 0
#define SRCCOPY 0x00CC0020
#define CP_UTF8 65001
#define WS_OVERLAPPEDWINDOW 0x00CF0000
#define WS_VISIBLE 0x10000000
#define CW_USEDEFAULT ((int)0x80000000)
#define CS_VREDRAW 1
#define CS_HREDRAW 2
#define MB_ICONERROR 0x10
#define IDI_APPLICATION NULL
#define IDC_ARROW NULL

// These are in tests/win32/fake.c
extern RECT fake_client_rect;
extern int fake_open_contexts;
extern bool fake_is_captured;
void fake_post(UINT message);

BOOL GetClientRect(HWND, RECT *);
HDC GetDC(HWND);
int ReleaseDC(HWND, HDC);
HWND SetCapture(HWND);
BOOL ReleaseCapture(void);
int StretchDIBits(HDC, int, int, int, int, int, int, int, int, const void *, const BITMAPINFO *, UINT, DWORD);
BOOL PeekMessageW(MSG *, HWND, UINT, UINT, UINT);
BOOL TranslateMessage(const MSG *);
LRESULT DispatchMessageW(const MSG *);
LRESULT DefWindowProcW(HWND, UINT, WPARAM, LPARAM);
void PostQuitMessage(int);
void Sleep(DWORD);
int MultiByteToWideChar(UINT, DWORD, const char *, int, wchar_t *, int);
HWND CreateWindowW(
    const wchar_t *, const wchar_t *, DWORD, int, int, int, int, HWND, void *, HINSTANCE, void *);
BOOL ShowWindow(HWND, int);
int MessageBoxA(HWND, const char *, const char *, UINT);
uint16_t RegisterClassW(const WNDCLASSW *);
HICON LoadIcon(HINSTANCE, const void *);
HCURSOR LoadCursor(HINSTANCE, const void *);

#endif // TESTS_WIN32_WINDOWS_H
