#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/gui.h"

/*
 * NTSC-U version of `gui_text_draw_front` in src/boot_elf/text/ui/gui_text_center_on_rect.c: the
 * fourth argument is scale itself, no * 1.0769231f.
 */
/* localdecomp:start func_U_003F0290 */
#ifdef VERSION_ASIA
typedef struct {
     u8 pad[0x20];
     void (*unk_20)(void *, s32, f32 *, s32);
} GuiTextVtable;
typedef struct {
     u8 unk_00[8];
     GuiTextVtable *vt;
     u8 unk_0C[0x14];
     f32 shadow_dx;
     f32 shadow_dy;
     u32 shadow_color;
     u8 unk_2C[0x10];
     s32 text;
     u8 unk_40[0x10];
     u32 color;
     u8 unk_54[8];
     f32 scale_x;
     f32 scale_y;
} GuiText;
extern f32 gui_screen_width_us;
extern f32 gui_screen_height_us;
extern f32 gui_font_center_offset_us;
extern void func_0038EBC8(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern void gui_element_apply_rect_stub(void *a, f32 *b);
extern s32 gui_element_test_flags(void *, s32);
extern s32 text_widget_test_flag(void *, s32);
extern s32 font_color_codes_enabled(void);
extern void font_color_codes_on(void);
extern void font_color_codes_off(void);
void gui_text_draw_front(GuiText *p, s32 a1) {
    f32 r[4];
    f32 cy, cx, s, d;
    f32 ox, oy, z;
    s32 has;
    unsigned long a0, a5; s32 a1_; f32 e;
    u8 color_codes;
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
        color_codes = font_color_codes_enabled();
    if (text_widget_test_flag(p, 2) == 0) font_color_codes_off();
    s = p->scale_y;
    d = gui_font_center_offset_us * s;
    a5 = p->shadow_color; a1_ = p->text; e = p->scale_x; a0 = p->color;
    if (has) {
        func_0038EBC8(a0, a1_, -1, 1, has, a5,
            (f32)(s32)(cx * gui_screen_width_us), (f32)(s32)((cy - d) * gui_screen_height_us),
            e, s, ox * gui_screen_width_us, oy * gui_screen_height_us);
    } else {
        func_0038EBC8(a0, a1_, -1, 1, has, a5,
            (f32)(s32)(cx * gui_screen_width_us), (f32)(s32)((cy - d) * gui_screen_height_us),
            e, s, z, z);
    }
    if (color_codes) {
        font_color_codes_on();
    } else {
        font_color_codes_off();
    }
}
#else
extern f32 gui_font_center_offset_us;
extern f32 gui_screen_width_us;
extern f32 D_U_001D96DC;
extern s32 gui_element_test_flags(void *, s32);
extern void gui_element_apply_rect_stub();
extern void func_U_0038EB10_003F0290(f32, f32, f32, f32, unsigned long, s32, s32, s32, s32, unsigned long, f32, f32);

/* Draws a text element's string centered in its rectangle within the parent rectangle, with its
   drop shadow when flag 0x40 is set. Does nothing without a string. */
void gui_text_draw_front(struct GuiTextElement *p, s32 arg)
{
    f32 rect[4];
    f32 x, y, w, zero, h, scale, adjust;
    s32 has;
    unsigned long texture, color;
    s32 image;
    f32 z;

    if (p->text) {
        zero = 0.0f;
        w = zero;
        h = zero;
        has = 0;
        p->methods->get_bounds(p, arg, rect, 1);
        gui_element_apply_rect_stub(p, rect);
        x = rect[0] + (rect[2] - rect[0]) * 0.5f;
        y = rect[1] + (rect[3] - rect[1]) * 0.5f;
        if (gui_element_test_flags(p, 0x40)) {
            w = p->shadow_x;
            h = p->shadow_y;
            has = 1;
        }
        scale = p->scale_y;
        adjust = gui_font_center_offset_us * scale;
        color = p->shadow_colour;
        image = p->text;
        z = p->scale_x;
        texture = p->colour;
        if (has) {
            func_U_0038EB10_003F0290((f32)(s32)(x * gui_screen_width_us), (f32)(s32)((y - adjust) * D_U_001D96DC), z, scale,
                                     texture, image, -1, 1, has, color, w * gui_screen_width_us, h * D_U_001D96DC);
        } else {
            func_U_0038EB10_003F0290((f32)(s32)(x * gui_screen_width_us), (f32)(s32)((y - adjust) * D_U_001D96DC), z, scale,
                                     texture, image, -1, 1, 0, color, zero, zero);
        }
    }
}
#endif
/* localdecomp:end func_U_003F0290 */
