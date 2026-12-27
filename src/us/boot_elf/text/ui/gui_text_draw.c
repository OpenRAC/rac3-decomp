#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/gui.h"

/*
 * NTSC-U version of `gui_text_draw_front` in src/boot_elf/text/ui/gui_text_center_on_rect.c: the
 * fourth argument is scale itself, no * 1.0769231f.
 */
/* localdecomp:start func_U_003F0290 */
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
/* localdecomp:end func_U_003F0290 */
