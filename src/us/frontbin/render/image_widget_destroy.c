#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003F0038 (src/frontbin/3EE160.c): the size is passed unscaled (no 1.0769231 for PAL) */
/* localdecomp:start func_U_003EAAD0 */
typedef struct { u8 pad[0x20]; void (*f20)(void *, s32, f32 *, s32); } GuiTextVtable;
typedef struct {
    u8 p0[8]; GuiTextVtable *vt; u8 pC[0x14]; f32 f20, f24; u32 f28; u8 p2C[0x10]; s32 f3C; u8 p40[0x10]; u32 f50; u8 p54[8]; f32 f5C, f60;
} GuiText;
extern f32 gui_screen_width_us;
extern f32 gui_screen_height_us;
extern f32 gui_font_center_offset_us;
extern void func_U_00389FB8_003EAAD0(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern void gui_element_apply_rect_stub(void *a, f32 *b);
extern s32 gui_element_test_flags(void *, s32);
void gui_text_draw_front_us(GuiText *p, s32 a1) {
    f32 r[4];
    f32 cy, cx, s, d;
    f32 ox, oy, z;
    s32 has;
    unsigned long a0, a5; s32 a1_; f32 e;
    if (p->f3C == 0) return;
    z = 0.0f; ox = 0.0f; has = 0; oy = 0.0f;
    p->vt->f20(p, a1, r, 1);
    gui_element_apply_rect_stub(p, r);
    cx = r[0] + (r[2] - r[0]) * 0.5f;
    cy = r[1] + (r[3] - r[1]) * 0.5f;
    if (gui_element_test_flags(p, 0x40)) {
        ox = p->f20;
        has = 1;
        oy = p->f24;
    }
    s = p->f60;
    d = gui_font_center_offset_us * s;
    a5 = p->f28; a1_ = p->f3C; e = p->f5C; a0 = p->f50;
    if (has) {
        func_U_00389FB8_003EAAD0(a0, a1_, -1, 1, has, a5,
            (f32)(s32)(cx * gui_screen_width_us), (f32)(s32)((cy - d) * gui_screen_height_us),
            e, s, ox * gui_screen_width_us, oy * gui_screen_height_us);
    } else {
        func_U_00389FB8_003EAAD0(a0, a1_, -1, 1, has, a5,
            (f32)(s32)(cx * gui_screen_width_us), (f32)(s32)((cy - d) * gui_screen_height_us),
            e, s, z, z);
    }
}
/* localdecomp:end func_U_003EAAD0 */
