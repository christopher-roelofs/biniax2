# BINIAX-2 MAKEFILE - SDL2 (desktop + handheld variants)
# (C) 2005-2009, JORDAN TUZSUZOV
#
# Build dependencies: libsdl2-dev, libsdl2-image-dev, libsdl2-mixer-dev.
#
# Targets:
#   make            -> biniax2           (default 800x600 desktop, data/graphics/)
#   make handheld   -> biniax2-handheld  (640x480 handheld, data/graphics_handheld/)
#   make all        -> both binaries
#   make clean      -> remove both
#
# Both binaries are SDL2 + SDL_RenderSetLogicalSize, so the logical canvas
# scales/letterboxes onto whatever real panel resolution is detected at
# runtime - 640x480 is just the layout the handheld assets are authored for.

CC         ?= gcc
CFLAGS     ?= -O2 -Wall -W
FILES       = biniax.c hof.c desktop/cfg.c desktop/gfx.c desktop/snd.c desktop/inp.c desktop/sys.c
INCLUDES    = -I . -I desktop
SDL_CFLAGS  = $(shell sdl2-config --cflags)
SDL_LIBS    = $(shell sdl2-config --libs) -lSDL2_mixer -lSDL2_image

DESKTOP_BIN  = biniax2
HANDHELD_BIN = biniax2-handheld

.PHONY: all desktop handheld clean

all: desktop handheld

desktop: $(DESKTOP_BIN)

handheld: $(HANDHELD_BIN)

$(DESKTOP_BIN):
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(FILES) $(INCLUDES) -o $@ $(SDL_LIBS)

$(HANDHELD_BIN):
	$(CC) $(CFLAGS) -DBNX_HANDHELD $(SDL_CFLAGS) $(FILES) $(INCLUDES) -o $@ $(SDL_LIBS)

clean:
	rm -f $(DESKTOP_BIN) $(HANDHELD_BIN)
