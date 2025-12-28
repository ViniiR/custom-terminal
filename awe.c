#include "X11/Xft/Xft.h"
#include "X11/Xlib.h"
#include "fontconfig/fontconfig.h"
#include "sys/select.h"
#include <iso646.h>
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
#include "lib/window.h"

int32_t utf8decode(const char *s, uint32_t *out_cp);
size_t read_from_pty(void);

static int32_t masterfd;

int main(int argc, char *argv[]) {
    if (forkpty(&masterfd, NULL, NULL, NULL) == 0) {
        execlp("/run/current-system/sw/bin/bash", "bash", NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    }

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
            static char *text = "TODO: === -> console read from pty";
            XftDrawStringUtf8(renderer.draw, &renderer.color, renderer.font, 0,
                              20, (FcChar8 *)text, strlen(text));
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
    XCloseDisplay(xorg.display);

    return EXIT_SUCCESS;
}

int32_t utf8decode(const char *s, uint32_t *out_cp) {
    unsigned char c = s[0];
    if (c < 0x80) {
        *out_cp = c;
        return 1;
    } else if ((c << 5) == 0x6) {
        *out_cp = ((c & 0x1F) << 6 | (s[1] & 0x3F));
        return 2;
    } else if ((c >> 4) == 0xE) {
        *out_cp = ((c & 0x0F) << 12 | ((s[1] & 0x3F) << 6) | s[2] & 0x3F);
        return 3;
    } else if ((c >> 3) == 0x1E) {
        *out_cp = ((c & 0x07) << 18 | ((s[1] & 0x3F) << 12) |
                   ((s[2] & 0x3F) << 2) | s[3] & 0x3F);
        return 4;
    }
    return -1;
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
        iter += len;
    }

    if (iter < buflen) {
        memmove(buf, buf + iter, buflen - iter);
    }
    buflen -= iter;

    return nbytes;
}
