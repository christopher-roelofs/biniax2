# BINIAX-2 1.3 MAKEFILE FOR UNIX/LINUX HANDHELDS (SDL2)
# (C) 2005-2009, JORDAN TUZSUZOV
# To build the game you need the development libraries of SDL2, SDL2_mixer and SDL2_image.
# To execute the game you need the runtimes of SDL2, SDL2_mixer and SDL2_image.

CC      ?= gcc
CFLAGS  ?= -O2 -Wall -W
FILES    = biniax.c hof.c desktop/cfg.c desktop/gfx.c desktop/snd.c desktop/inp.c desktop/sys.c
INCLUDES = -I . -I desktop
SDL_CFLAGS = $(shell sdl2-config --cflags)
SDL_LIBS   = $(shell sdl2-config --libs) -lSDL2_mixer -lSDL2_image
TARGET   = biniax2

all: biniax

biniax:
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(FILES) $(INCLUDES) -o $(TARGET) $(SDL_LIBS)

clean:
	rm -f $(TARGET)
