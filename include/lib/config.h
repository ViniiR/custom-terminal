#include "X11/Xft/Xft.h"
#include "X11/Xlib.h"

typedef struct FontConfig {
    char *name;
    int size;
} FontConfig;

typedef struct Config {
    FontConfig font;
} Config;

void load_config(Display *dp, Window window, GC gc);

typedef struct XftTextRenderer {
    XftColor color;
    XRenderColor xr;
    XftDraw *draw;
    XftFont *font;
} XftTextRenderer;

XftTextRenderer get_renderer();
