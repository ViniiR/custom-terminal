#include "lib/config.h"
#include <X11/Xlib.h>
#include <stdint.h>

void render_text(const char *string, XftTextRenderer renderer);

int32_t utf8decode(const char *s, uint32_t *out_cp);
