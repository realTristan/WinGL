#ifndef TESTING_PAINT_H
#define TESTING_PAINT_H

#include "../window/frame.h"
#include "../window/input.h"

/**
 * @brief A small paint program. Call this once per frame, it handles the input and then draws
 * the picture and the toolbar.
 *
 * Paint with the left mouse button and erase with the right one. The colors are at the top, or
 * press 1 to 8. The wheel changes the size of the brush, and C clears the picture
 *
 * @param frame The frame
 * @param input The input
 */
void draw_paint_demo(Frame *frame, const Input *input);

/**
 * @brief Deletes the picture
 *
 */
void free_paint_demo(void);

#endif // TESTING_PAINT_H
