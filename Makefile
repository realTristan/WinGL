# WinGL only runs on Windows. Everywhere else this compiles it with MinGW, and runs it with Wine
SOURCES = src/window/window.c src/window/events.c src/graphics/pixel/pixel.c \
	src/graphics/line/positioned.c src/graphics/line/angled.c src/graphics/circle/circle.c \
	src/graphics/ellipse/ellipse.c src/graphics/rect/rect.c src/graphics/polygon/polygon.c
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

.PHONY: all output execute test

all: output execute

output:
	$(MINGW) -std=c17 $(CFLAGS) -I"src" $(SOURCES) src/main.c -o build/main.exe -lgdi32

execute:
	$(EXECUTE)

test:
	$(TEST_CC) -std=c17 $(CFLAGS) $(TEST_FLAGS) -I"src" tests/test.c $(TEST_SOURCES) $(SOURCES) -o build/test $(TEST_LIBS)
	./build/test
