#include "X11/Xft/Xft.h"
#include "freetype/freetype.h"
#include "lib/config.h"
#include "stdlib.h"
#include <X11/Xlib.h>
#include <hb-ft.h>
#include <hb.h>

// TODO: return bh font
void setup_font() {}

void render_text(const char *string, XftTextRenderer renderer) {
    hb_buffer_t *buf;
    buf = hb_buffer_create();
    hb_buffer_add_utf8(buf, string, -1, 0, -1);
    hb_buffer_set_direction(buf, HB_DIRECTION_LTR);
    // hb_buffer_set_script(buf, HB_SCRIPT_LATIN);
    // hb_buffer_set_language(buf, hb_language_from_string("en", -1));
    //
    // INFO: Use this if direction, script and language are unknown
    // hb_buffer_guess_segment_properties(buf);

    // FIXME: starting from here its all AI bs and it works
    FT_Face ft_face = XftLockFace(renderer.font);
    hb_font_t *font = hb_ft_font_create_referenced(ft_face);
    hb_font_set_scale(font, ft_face->size->metrics.x_scale,
                      ft_face->size->metrics.y_scale);

    hb_shape(font, buf, NULL, 0);

    unsigned int count;
    hb_glyph_info_t *info = hb_buffer_get_glyph_infos(buf, &count);
    hb_glyph_position_t *position = hb_buffer_get_glyph_positions(buf, &count);

    XftGlyphSpec glyphs[count];
    int x = 0;
    int y = 20;

    for (unsigned int i = 0; i < count; i++) {
        glyphs[i].glyph = info[i].codepoint;
        glyphs[i].x = x + (position[i].x_offset >> 6);
        glyphs[i].y = y + (position[i].y_offset >> 6);
        x += (position[i].x_advance >> 6);
        y += (position[i].y_advance >> 6);
    }

    XftDrawGlyphSpec(renderer.draw, &renderer.color, renderer.font, glyphs,
                     count);

    hb_buffer_destroy(buf);
    // hb_font_destroy(font); // FIXME: move this to awe.c end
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

