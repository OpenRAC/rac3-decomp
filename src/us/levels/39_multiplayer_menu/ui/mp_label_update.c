#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

/*
 * NTSC-U version of `mp_label_update` in src/levels/39_multiplayer_menu/ui/mp_label_init.c.
 * Constants changed from PAL to NTSC-U: 37 -> 45.
 */
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);

/* localdecomp:start func_L39_0067D218 */
s32 gui_element_set_text(s32, void *);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
u32 color_pulse_blend_us(u32, u32, s32, s32, s32, s32);
s32 gui_element_set_position(s32, f32, f32);

/* Draws one menu element's sprite: hides it when its state is 0, otherwise sets its colour from its
 * state and base colour (with a fade for state 4), and positions it at the point the element's
 * virtual method gives. */
void mp_label_update_us(void *arg0) {
    struct MpLabel *p = arg0;
    u32 color;
    f32 x, y;
    u32 base;
    s32 st;

    if (p->text_id == -1) {
        return;
    }
    color = 0x8066CCFF;
    gui_element_set_text(p->text_id, p->name);
    if (p->state == 0) {
        gui_element_set_flags(p->text_id, 1, 0);
        return;
    }
    gui_element_set_flags(p->text_id, 1, 1);
    base = p->colour;
    st = p->state;
    if (base == 0) {
        if (st == 2) {
            color = 0x80808080;
        } else if (st == 3) {
            /* keeps the default colour */
        } else if (st == 4) {
            color = color_pulse_blend_us(0x8066CCFF, 0x66D6EEFA, 0x2D, 1, 0, 1);
        } else if (st == 5) {
            color = 0x66D6EEFA;
        }
    } else if (st == 4) {
        color = color_pulse_blend_us(base, 0x66D6EEFA, 0x2D, 1, 0, 1);
    } else {
        color = base;
    }
    gui_element_set_colour(p->text_id, color);
    (*(void (**)(void *, f32 *, f32 *))(*(u8 **)&p->vtable + 0x30))(p, &x, &y);
    gui_element_set_position(p->text_id, x, y);
}
/* localdecomp:end func_L39_0067D218 */
