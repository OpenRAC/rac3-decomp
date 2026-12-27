#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

/* NTSC-U version of `mp_text_row_update`. Constants changed from PAL to NTSC-U: 37 -> 45. */
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_get_rect_mp(s32);

/* localdecomp:start func_L39_00681710 */
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit_us(s32, f32, f32);
extern s32 color_pulse_blend_us(u32, u32, s32, s32, s32, s32);

/* Draws a menu item's text: hides it when its id is -1, picks a colour from its mode (grey, stored,
 * or a blinking blend), and places two text widgets by the item's position function, offsetting the
 * second by the first's width. */
void mp_text_row_update_us(struct MpTextRow *arg0) {
    f32 buf[4];
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    s32 color;

    if (arg0->label_id == -1) {
        return;
    }
    gui_element_set_flags(arg0->label_id, 1, 0);
    gui_element_set_flags(arg0->label_shadow_id, 1, 0);
    if (arg0->state == 0) {
        gui_element_set_flags(arg0->value_id, 1, 0);
        return;
    }
    gui_element_set_flags(arg0->value_id, 1, 1);
    if (arg0->state == 2) {
        color = 0x80808080;
    } else if (arg0->state == 3) {
        color = arg0->colour;
    } else if (arg0->state == 4) {
        color = color_pulse_blend_us(0x8066CCFF, 0x66D6EEFA, 0x2D, 1, 0, 1);
    } else if (arg0->state == 5) {
        color = 0x66D6EEFA;
    } else {
        color = arg0->colour;
    }
    (*(void (**)(void *, f32 *, f32 *))(*(u8 **)&arg0->vtable + 0x30))(arg0, &x, &y);
    if (arg0->name[0] != 0) {
        gui_element_set_text(arg0->label_id, (s32)(&arg0->name[0]));
        gui_element_set_position(arg0->label_id, x, y);
        gui_element_set_colour(arg0->label_id, color);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(arg0->label_id, buf);
        x = buf[2] + 0.005f;
        gui_element_set_position(arg0->label_shadow_id, x, y);
        gui_element_set_colour(arg0->label_shadow_id, color);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(arg0->label_shadow_id, buf);
        x = buf[2] + 0.005f;
        gui_element_set_flags(arg0->label_id, 1, 1);
        gui_element_set_flags(arg0->label_shadow_id, 1, 1);
    }
    if (arg0->value_offset_set != 0) {
        (*(void (**)(void *, f32 *, f32 *))(*(u8 **)&arg0->vtable + 0x30))(arg0, &x2, &y2);
        if (arg0->shrink_to_fit != 0) {
            if (gui_text_set_shrink_to_fit(arg0->value_id, 1) != 0) {
                gui_text_set_fit_us(arg0->value_id, x2 + arg0->width - x, 0.0f);
            }
        }
        gui_element_set_position(arg0->value_id, x2 + arg0->width, y2);
    } else {
        gui_element_set_position(arg0->value_id, x, y);
    }
    gui_element_set_text(arg0->value_id, (s32)(&arg0->value[0]));
    gui_element_set_colour(arg0->value_id, color);
}
/* localdecomp:end func_L39_00681710 */
