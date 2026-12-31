# WinGL ![Stars](https://img.shields.io/github/stars/realTristan/WinGL?color=brightgreen) ![Watchers](https://img.shields.io/github/watchers/realTristan/WinGL?label=Watchers)
![shapes: one of everything that WinGL can draw](.github/shapes.webp)
![paint: a drawing made with the mouse](.github/paint.webp)

# Build
WinGL only runs on Windows. It's written in C17. You need [CMake](https://cmake.org/download/) 3.21 or newer, and either Visual Studio 2022 or MinGW:

```
cmake -B out
cmake --build out --config Release --target run
```

For MinGW, add `-G "MinGW Makefiles"` to the first command. MinGW also works without CMake: `make`

On Linux, `make` compiles it with MinGW and runs it with Wine: `sudo apt install make gcc-mingw-w64-x86-64 wine`

On a Mac you can only run the tests (`make test`). Use a Windows computer or virtual machine for the demos.

# Demos
Run one by its name: `out\wingl-demo paint` or `make DEMO=paint`.

- `shapes` (default): one of everything
- `paint`: paint with the left mouse button and erase with the right one. Press 1 to 8 or click on a color to change it, use the wheel to change the size of the brush, and press C to clear

# Example
This is called with every message, and with an empty one when there's nothing to do. `src/main.c` opens the window for it.

```c
void message_callback(MSG message)
{
    if (event_quit(message))
    {
        return;
    }

    if (event_resize(message))
    {
        size_frame(message.hwnd, frame);
    }

    input_update(&input, message);

    if (input.was_pressed[VK_SPACE])
    {
        color = COLOR_RED;
    }

    // Draw everything into the frame, then show all of it at once
    clear_wnd(frame, COLOR_BLACK);
    draw_filled_circle(frame, input.mouse, 20, color);
    update_frame(frame);
    input_end_frame(&input);
}
```

Only the parts of a shape that are inside of the frame are drawn, so it doesn't matter how far a line goes past it.

# Tests
`make test`. This works on Windows, macOS and Linux, since the tests don't open a window. With CMake:

```
cmake --build out --config Release
ctest --test-dir out -C Release
```

# Style
`make format` formats the code, and `make lint` checks it (including missing curly brackets). They need `clang-format` and `clang-tidy`.

# Todo
- [X] Open a window
- [X] Messages, Message Contexts, Message Handling Functions
- [X] Drawing, Background
- [X] Lines, Angled, Positioned
- [X] Rectangles
- [X] Circles, Ellipses
- [X] Polygons
- [X] Filled Shapes
- [ ] Text
- [ ] Images
- [X] Key Input, Mouse Input
- [ ] Make C++ Implementations

# License
MIT License

Copyright (c) 2023 Tristan

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
