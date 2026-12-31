# WinGL only runs on Windows. Everywhere else this compiles it with MinGW, and runs it with Wine
SOURCES = src/window/window.c src/window/events.c src/window/input.c src/graphics/pixel/pixel.c \
	src/graphics/line/positioned.c src/graphics/line/angled.c src/graphics/circle/circle.c \
	src/graphics/ellipse/ellipse.c src/graphics/rect/rect.c src/graphics/polygon/polygon.c
DEMO_SOURCES = src/testing/shapes.c src/testing/paint.c
CFLAGS ?= -O2 -Wall -Wextra

ifeq ($(OS),Windows_NT)
MINGW ?= gcc
EXECUTE = ./build/main.exe
TEST_CC = gcc
TEST_LIBS = -lgdi32
else
MINGW ?= x86_64-w64-mingw32-gcc
EXECUTE = wine build/main.exe
TEST_CC = $(CC)
TEST_FLAGS = -I"tests/win32"
TEST_SOURCES = tests/win32/fake.c
TEST_LIBS = -lm
endif

# The demo to run, e.g. "make DEMO=paint"
DEMO ?=

.PHONY: all output execute test format lint

all: output execute

output:
	$(MINGW) -std=c17 $(CFLAGS) -I"src" $(SOURCES) $(DEMO_SOURCES) src/main.c -o build/main.exe -lgdi32

execute:
	$(EXECUTE) $(DEMO)

test:
	$(TEST_CC) -std=c17 $(CFLAGS) $(TEST_FLAGS) -I"src" tests/test.c $(TEST_SOURCES) $(SOURCES) $(DEMO_SOURCES) -o build/test $(TEST_LIBS)
	./build/test

# Every file that belongs to this project
FILES = $(shell git ls-files --cached --others --exclude-standard "src/*.h" "src/*.c" "tests/*.h" "tests/*.c")

# Format everything, with the style in .clang-format
format:
	clang-format -i $(FILES)

# Check the format, and look for missing curly brackets and common mistakes
lint:
	clang-format --dry-run -Werror $(FILES)
	clang-tidy --quiet $(SOURCES) $(DEMO_SOURCES) src/main.c tests/test.c tests/win32/fake.c -- -std=c17 -I"tests/win32" -I"src"
