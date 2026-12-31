#ifndef WINDOW_H
#define WINDOW_H

#include <windows.h>
#include <stdbool.h>
#include <stdint.h>
#include "frame.h"
#include "../common/vec2d.h"

/**
 * @brief Gets a pixel of the frame
 *
 * @param frame The frame
 * @param pos The position to get
 * @return uint32_t* The pixel, or NULL if the position is outside of the frame
 */
uint32_t *frame_at(Frame *frame, Vec2D pos);

/**
 * @brief Closes the window. This posts a quit message, which ends open_message_context
 *
 * @return void
 *
 */
void close_wnd(void);

/**
 * @brief Clears the window
 *
 * @param frame The frame
 * @param color The color
 * @return void
 *
 */
void clear_wnd(Frame *frame, uint32_t color);

/**
 * @brief Get the wnd width object
 *
 * @param wnd_handle The window handle
 * @return int
 */
int get_wnd_width(HWND wnd_handle);

/**
 * @brief Get the wnd height object
 *
 * @param wnd_handle The window handle
 * @return int
 */
int get_wnd_height(HWND wnd_handle);

/**
 * @brief Get the wnd size object
 *
 * @param wnd_handle The window handle
 * @return Vec2D
 */
Vec2D get_wnd_size(HWND wnd_handle);

/**
 * @brief Handles all of the waiting messages. This is only for making your own loop, which
 * has to stop when event_quit is true. open_message_context does all of that already
 *
 * @param message Set to the last message, or to zero if there wasn't any. This stops at a quit
 * message
 */
void update_message(MSG *message);

/**
 * @brief Opens a message context. This calls the function once for every message, and with
 * an empty message whenever there aren't any. It returns after a quit message
 *
 * While the window is being resized, the function gets called in the middle of that. Drawing on
 * event_resize keeps the window filled
 *
 * @param function The message callback function
 */
void open_message_context(void (*function)(MSG));

/**
 * @brief Updates the frame via StretchDIBits
 *
 * @param frame The frame
 */
void update_frame(Frame *frame);

/**
 * @brief Makes the frame as big as the window. This also clears the frame
 *
 * @param wnd_handle The window handle
 * @param frame The frame
 */
void size_frame(HWND wnd_handle, Frame *frame);

/**
 * @brief Initializes the frame
 *
 * @param wnd_handle The window handle
 * @return Frame* The frame, or NULL if there isn't enough memory
 */
Frame *init_frame(HWND wnd_handle);

/**
 * @brief Frees the frame and releases its device context
 *
 * @param wnd_handle The window handle
 * @param frame The frame
 */
void free_frame(HWND wnd_handle, Frame *frame);

/**
 * @brief Initializes the window handle
 *
 * @param class_name The window class name
 * @param title The window title
 * @param hInstance The instance of the program
 * @param nCmdShow The command show
 * @return HWND The window handle, or NULL if it couldn't be created
 */
HWND init_wnd_handle(const wchar_t *class_name, char *title, HINSTANCE hInstance, INT nCmdShow);

/**
 * @brief Window Process Message Callback
 *
 * @param wnd_handle The window handle
 * @param message The message
 * @param wParam The wParam
 * @param lParam The lParam
 * @return LRESULT
 */
LRESULT CALLBACK WindowProcessMessage(HWND wnd_handle, UINT message, WPARAM wParam, LPARAM lParam);

/**
 * @brief Initializes the window class
 *
 * @param class_name The window class name
 * @param hInstance The instance of the program
 * @return WNDCLASS* The window class, or NULL if it couldn't be registered. The caller has to free it
 */
WNDCLASS *init_wnd_class(const wchar_t *class_name, HINSTANCE hInstance);

#endif // WINDOW_H
