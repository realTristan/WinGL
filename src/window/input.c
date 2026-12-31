#ifndef WINDOW_INPUT_C
#define WINDOW_INPUT_C

#include "input.h"
#include <windows.h>
#include <string.h>

// Set if a key went down or up. Windows repeats the message while a key is held down, but it's
// only pressed the first time
static void set_key(Input *input, WPARAM key, bool is_down)
{
    if (key >= NUM_KEYS)
    {
        return;
    }

    if (is_down && !input->is_down[key])
    {
        input->was_pressed[key] = true;
    }

    input->is_down[key] = is_down;
}

// Get the position out of a mouse message. It's negative when the mouse is dragged out of the
// window to the left or the top
static Vec2D get_mouse_position(MSG message)
{
    return (Vec2D){(short)LOWORD(message.lParam), (short)HIWORD(message.lParam)};
}

static void set_mouse_button(Input *input, MSG message, int button, bool is_down)
{
    input->mouse = get_mouse_position(message);
    set_key(input, button, is_down);
}

// The window doesn't get told when a key goes up while another window is in front
static void release_all_keys(Input *input)
{
    memset(input->is_down, 0, sizeof(input->is_down));
}

void input_update(Input *input, MSG message)
{
    switch (message.message)
    {
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        set_key(input, message.wParam, true);
        break;

    case WM_KEYUP:
    case WM_SYSKEYUP:
        set_key(input, message.wParam, false);
        break;

    case WM_LBUTTONDOWN:
        set_mouse_button(input, message, VK_LBUTTON, true);
        break;

    case WM_LBUTTONUP:
        set_mouse_button(input, message, VK_LBUTTON, false);
        break;

    case WM_RBUTTONDOWN:
        set_mouse_button(input, message, VK_RBUTTON, true);
        break;

    case WM_RBUTTONUP:
        set_mouse_button(input, message, VK_RBUTTON, false);
        break;

    case WM_MBUTTONDOWN:
        set_mouse_button(input, message, VK_MBUTTON, true);
        break;

    case WM_MBUTTONUP:
        set_mouse_button(input, message, VK_MBUTTON, false);
        break;

    case WM_MOUSEMOVE:
        input->mouse = get_mouse_position(message);
        break;

    case WM_MOUSEWHEEL:
        input->wheel += (short)HIWORD(message.wParam);
        break;

    case WM_KILLFOCUS:
        release_all_keys(input);
        break;

    default:
        break;
    }
}

void input_end_frame(Input *input)
{
    memset(input->was_pressed, 0, sizeof(input->was_pressed));
    input->wheel = 0;
}

#endif // WINDOW_INPUT_C
