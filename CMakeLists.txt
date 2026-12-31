cmake_minimum_required(VERSION 3.21)
project(wingl LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Put everything directly in the build folder, even with Visual Studio
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}>")

add_library(wingl STATIC
    src/window/window.c
    src/window/events.c
    src/window/input.c
    src/graphics/pixel/pixel.c
    src/graphics/line/positioned.c
    src/graphics/line/angled.c
    src/graphics/circle/circle.c
    src/graphics/ellipse/ellipse.c
    src/graphics/rect/rect.c
    src/graphics/polygon/polygon.c)
target_include_directories(wingl PUBLIC src)
if(NOT MSVC)
    target_compile_options(wingl PRIVATE -Wall -Wextra)
endif()

set(DEMO_SOURCES src/testing/shapes.c src/testing/paint.c)

add_executable(wingl-test tests/test.c ${DEMO_SOURCES})
target_link_libraries(wingl-test PRIVATE wingl)

if(WIN32)
    target_link_libraries(wingl PUBLIC gdi32 user32)

    add_executable(wingl-demo WIN32 src/main.c ${DEMO_SOURCES})
    target_link_libraries(wingl-demo PRIVATE wingl)
    set(DEMO "" CACHE STRING "The demo that the run target starts")
    add_custom_target(run COMMAND wingl-demo ${DEMO} USES_TERMINAL)
else()
    # There's no windows.h here, so only build the tests with the fake one
    target_include_directories(wingl PUBLIC tests/win32)
    target_sources(wingl PRIVATE tests/win32/fake.c)
    target_link_libraries(wingl PUBLIC m)
endif()

enable_testing()
add_test(NAME wingl-test COMMAND wingl-test)
