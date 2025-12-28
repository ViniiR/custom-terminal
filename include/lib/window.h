#include "X11/X.h"
#include "X11/Xlib.h"

typedef struct XOrgWindow {
    Display *display;
    Window window;
} XOrgWindow;

bool on_delete(Display *display, Window window);

XOrgWindow create_window();
