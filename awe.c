#include "X11/Xft/Xft.h"
#include "X11/Xlib.h"
#include "sys/select.h"
#include <limits.h>
#include <pty.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "lib/config.h"
#include "lib/font_rendering.h"
#include "lib/window.h"

typedef struct Cell {
    uint32_t codepoint;
} Cell;

typedef struct TerminalCursor {
    uint32_t x;
    uint32_t y;
} TerminalCursor;

static Cell *cells;
static TerminalCursor cursor;
static uint32_t rows = 20;
static uint32_t columns = 80;

static int32_t masterfd;

size_t read_from_pty(void);
void set_cell(uint32_t x, uint32_t y, uint32_t codepoint);
void handle_codepoint(uint32_t codepoint);

void render_rows(XftTextRenderer renderer) {
    for (int i = 0; i < rows; i++) {
        char *row = malloc(columns * sizeof(uint32_t) + 1);
        char *row_ptr = row;
        for (int j = 0; j < rows; j++) {
            char *col = malloc(rows * sizeof(uint32_t) + 1);
            row_ptr += cells[i * columns].codepoint;
            free(col);
        }
        *row_ptr = '\0';
        render_text(row_ptr, renderer);
        free(row);
    }
}

int main(int argc, char *argv[]) {
    if (forkpty(&masterfd, NULL, NULL, NULL) == 0) {
        execlp("/run/current-system/sw/bin/bash", "bash", NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    }

    cells = malloc(sizeof(Cell) * rows * columns);

    bool running = true;
    fd_set fdset;
    XEvent event;

    XOrgWindow xorg = create_window();

    Atom wm_delete_window =
        XInternAtom(xorg.display, "WM_DELETE_WINDOW", False);
    if (!XSetWMProtocols(xorg.display, xorg.window, &wm_delete_window, 1)) {
        fprintf(stderr, "Failed to register WM_DELETE_WINDOW property\n");
        exit(EXIT_FAILURE);
    }

    GC graphics_context = XCreateGC(xorg.display, xorg.window, 0, NULL);

    int sc = DefaultScreen(xorg.display);
    Visual *vs = DefaultVisual(xorg.display, sc);
    Colormap cm = DefaultColormap(xorg.display, sc);

    // Load aweterm config file
    load_config(xorg.display, xorg.window, graphics_context);
    XftTextRenderer renderer = get_renderer();

    while (running) {
        FD_ZERO(&fdset);
        FD_SET(masterfd, &fdset);

        select(masterfd + 1, &fdset, NULL, NULL, NULL);
        if (FD_ISSET(masterfd, &fdset)) {
            read_from_pty();
            // FIXME: only renders once
            // static char *text = "TODO: === -> console read from pty";
            // render_text(text, renderer);
            render_rows(renderer);
        }

        XNextEvent(xorg.display, &event);
        switch (event.type) {
        case ClientMessage:
            if ((Atom)event.xclient.data.l[0] == wm_delete_window) {
                running = false;
            }
            break;
        }
    }

    XDestroyWindow(xorg.display, xorg.window);
    XftDrawDestroy(renderer.draw);
    XftFontClose(xorg.display, renderer.font);
    XftUnlockFace(renderer.font);
    XCloseDisplay(xorg.display);
    // hb_font_destroy(hb_font);

    free(cells);

    return EXIT_SUCCESS;
}

size_t read_from_pty(void) {
    static char buf[SHRT_MAX];
    static uint32_t buflen = 0;

    int32_t nbytes = read(masterfd, buf + buflen, sizeof(buf) - buflen);
    buflen += nbytes;

    uint32_t iter = 0;
    while (iter < buflen) {
        uint32_t codepoint;
        int32_t len = utf8decode(&buf[iter], &codepoint);
        if (len == -1 || len > buflen) {
            break;
        }
        handle_codepoint(codepoint);
        iter += len;
    }

    if (iter < buflen) {
        memmove(buf, buf + iter, buflen - iter);
    }
    buflen -= iter;

    return nbytes;
}

void set_cell(uint32_t x, uint32_t y, uint32_t codepoint) {
    cells[x * columns + y].codepoint = codepoint;
}

void handle_codepoint(uint32_t codepoint) {
    set_cell(cursor.x, cursor.y, codepoint);
    cursor.x++;
}
