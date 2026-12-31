#ifndef WINDOW_INPUT_H
#define WINDOW_INPUT_H

#include <windows.h>
#include <stdbool.h>
#include "../common/vec2d.h"

// Every virtual key code is below this
#define NUM_KEYS 256

/**
 * @brief The keys and the mouse. Set everything to zero before using it: Input input = {0};
 *
 * The keys are the virtual key codes of Windows, e.g. 'A', '1', VK_SPACE or VK_LEFT. The
 * buttons of the mouse are in there too: VK_LBUTTON, VK_RBUTTON and VK_MBUTTON
 *
 * @param is_down The keys that are held down
 * @param was_pressed The keys that went down since input_end_frame
 * @param mouse The position of the mouse, from the top left of the window
 * @param wheel How far the wheel moved since input_end_frame. WHEEL_DELTA is one step up
 *
 */
typedef struct Input
{
    bool is_down[NUM_KEYS];
    bool was_pressed[NUM_KEYS];
    Vec2D mouse;
    int wheel;
} Input;

/**
 * @brief Updates the keys and the mouse. Call this with every message
 *
 * @param input The input
 * @param message The message
 */
void input_update(Input *input, MSG message);

/**
 * @brief Forgets everything that only counts for one frame. Call this after drawing
 *
 * @param input The input
 */
void input_end_frame(Input *input);

#endif // WINDOW_INPUT_H
