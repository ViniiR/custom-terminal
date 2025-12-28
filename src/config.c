#include "X11/X.h"
#include "X11/Xft/Xft.h"
#include "X11/Xlib.h"
#include <stdio.h>
#include <stdlib.h>

#include "lib/config.h"

// clang-format off
XftTextRenderer renderer = {
    .color = 0,
    .xr = {
        .red = 0xffff,
        .green = 0xffff,
        .blue = 0xffff,
        .alpha = 0xffff,
    },
    .draw = NULL,
    .font = NULL,
}; // clang-format on

XftTextRenderer get_renderer() { return renderer; }

// TODO: move these to different file separate from config.c ^^^^^

void load_font_config(Display *dp, GC gc, Window window, Config config);

void load_config(Display *dp, Window window, GC gc) {
    const char *path = "~/.config/awe/config.ml";
    // TODO: load font from config

    // clang-format off
    Config config = {
        .font = {
            //TODO: true being equivalent to config.font != null
            .name = true ? "CaskaydiaCove Nerd Font Mono" : "Monospace",
            .size = true ? 16 : 16,
        }
    }; // clang-format on

    load_font_config(dp, gc, window, config);
}

void load_font_config(Display *dp, GC gc, Window window, Config config) {
    int size =
        snprintf(NULL, 0, "%s:size=%i", config.font.name, config.font.size) + 1;
    char *font_string = malloc(size);
    if (font_string == NULL) {
        fprintf(stderr, "Malloc failed for font_string");
        free(font_string);
        exit(EXIT_FAILURE);
    }
    snprintf(font_string, size, "%s:size=%i", config.font.name,
             config.font.size);

    XftFont *font = XftFontOpenName(dp, DefaultScreen(dp), font_string);
    if (font == NULL) {
        fprintf(stderr, "Failed to load font");
        exit(EXIT_FAILURE);
    }
    renderer.font = font;

    int sc = DefaultScreen(dp);
    Visual *vs = DefaultVisual(dp, sc);
    Colormap cm = DefaultColormap(dp, sc);

    // renderer.color = ...;
    XftColorAllocValue(dp, vs, cm, &renderer.xr, &renderer.color);

    renderer.draw = XftDrawCreate(dp, window, vs, cm);
    free(font_string);
}
