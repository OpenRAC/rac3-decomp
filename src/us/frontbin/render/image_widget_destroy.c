#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"

/* NTSC-U version of `gui_text_draw_front`: the size is passed unscaled (no 1.0769231 for PAL). */
/* localdecomp:start func_U_003EAAD0 */
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ void (*unk_20)(void *, s32, f32 *, s32);
} GuiTextVtable;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ GuiTextVtable *vt;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ f32 shadow_dx;
    /* 0x24 */ f32 shadow_dy;
    /* 0x28 */ u32 shadow_color;
    /* 0x2C */ u8 unk_2C[0x10];
    /* 0x3C */ s32 text;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ u32 color;
    /* 0x54 */ u8 unk_54[8];
    /* 0x5C */ f32 scale_x;
    /* 0x60 */ f32 scale_y;
} GuiText;
extern f32 gui_screen_width_us;
extern f32 gui_screen_height_us;
extern f32 gui_font_center_offset_us;
extern void func_U_00389FB8_003EAAD0(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern void gui_element_apply_rect_stub(void *a, f32 *b);
extern s32 gui_element_test_flags(void *, s32);
#ifdef VERSION_ASIA
extern s32 text_widget_test_flag(void *, s32);
#endif
extern s32 font_color_codes_enabled(void);
#ifdef VERSION_ASIA
extern void font_color_codes_on(void);
extern void font_color_codes_off(void);
#endif
/* Draws a text element's string centered in its rectangle within the parent rectangle, with its
   drop shadow when flag 0x40 is set. Does nothing without a string. */
void gui_text_draw_front_us(GuiText *p, s32 a1) {
    f32 r[4];
    f32 cy, cx, s, d;
    f32 ox, oy, z;
    s32 has;
    unsigned long a0, a5; s32 a1_; f32 e;
#ifdef VERSION_ASIA
    u8 color_codes;
#endif
    if (p->text == 0) return;
    z = 0.0f; ox = 0.0f; has = 0; oy = 0.0f;
    p->vt->unk_20(p, a1, r, 1);
    gui_element_apply_rect_stub(p, r);
    cx = r[0] + (r[2] - r[0]) * 0.5f;
    cy = r[1] + (r[3] - r[1]) * 0.5f;
    if (gui_element_test_flags(p, 0x40)) {
        ox = p->shadow_dx;
        has = 1;
        oy = p->shadow_dy;
    }
#ifdef VERSION_ASIA
    /* The color codes work only in a text that has flag 2. */
    color_codes = font_color_codes_enabled();
    if (text_widget_test_flag(p, 2) == 0) font_color_codes_off();
#endif
    s = p->scale_y;
    d = gui_font_center_offset_us * s;
    a5 = p->shadow_color; a1_ = p->text; e = p->scale_x; a0 = p->color;
    if (has) {
        func_U_00389FB8_003EAAD0(a0, a1_, -1, 1, has, a5,
            (f32)(s32)(cx * gui_screen_width_us), (f32)(s32)((cy - d) * gui_screen_height_us),
            e, s, ox * gui_screen_width_us, oy * gui_screen_height_us);
    } else {
        func_U_00389FB8_003EAAD0(a0, a1_, -1, 1, has, a5,
            (f32)(s32)(cx * gui_screen_width_us), (f32)(s32)((cy - d) * gui_screen_height_us),
            e, s, z, z);
    }
#ifdef VERSION_ASIA
    if (color_codes) {
        font_color_codes_on();
    } else {
        font_color_codes_off();
    }
#endif
}
/* localdecomp:end func_U_003EAAD0 */
