#include "lib/window.h"
#include "X11/X.h"
#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>

bool on_delete(Display *display, Window window) {
    XDestroyWindow(display, window);
    return true;
}

// int xio_error_handler(Display *display) {
//     fprintf(stderr, "");
//     exit(EXIT_SUCCESS);
// }

XOrgWindow create_window() {
    // XSetIOErrorHandler(xio_error_handler);

    Display *display = XOpenDisplay(NULL);
    if (display == NULL) {
        fprintf(stderr, "Failed to initialize display");
        exit(EXIT_FAILURE);
    }

    Window root = DefaultRootWindow(display);
    if (root == None) {
        fprintf(stderr, "No root window found");
        XCloseDisplay(display);
        exit(EXIT_FAILURE);
    }

    Window window =
        XCreateSimpleWindow(display, root, 0, 0, 800, 600, 0, 0,
                            BlackPixel(display, DefaultScreen(display)));
    if (window == None) {
        fprintf(stderr, "Failed to create window");
        XCloseDisplay(display);
        exit(EXIT_FAILURE);
    }

    XMapWindow(display, window);
    // XFlush(display);

    XOrgWindow values = {
        display,
        window,
    };

    return values;
}
