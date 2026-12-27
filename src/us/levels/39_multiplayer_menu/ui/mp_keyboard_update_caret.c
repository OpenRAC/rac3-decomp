#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `mp_keyboard_update_caret`. Constants changed from PAL to NTSC-U: 37 -> 45; 18
 * -> 22.
 */
/* localdecomp:start func_L39_006A9130 */
extern void mp_memset_us(void *, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);

typedef struct KeyboardWidgetMethods KeyboardWidgetMethods;
typedef struct KeyboardWidget {
    u8 pad[0x60];
    KeyboardWidgetMethods *vt;
} KeyboardWidget;
struct KeyboardWidgetMethods {
    u8 pad[0x58];
    s32 (*unk_58)(KeyboardWidget *, f32 *);
};

typedef struct KeyboardLengthData {
    u8 pad0[0x114];
    KeyboardWidget *obj;
    u8 pad118[0x1B0];
    u8 buf[0xC8];
    s32 idx;
    u8 pad394[4];
    s32 timer;
    u8 pad39C[0x10];
    s32 text;
} KeyboardLengthData;

/* Draws a blinking text cursor for a text-entry field: while the entry is under 199 chars it places
 * a text widget after the last typed character (a bit further after a space), blinking its color
 * every 22 of 45 frames. */
void mp_keyboard_update_caret_us(KeyboardLengthData *p) {
    f32 r[4];
    f32 x;
    f32 y;
    s32 color;

    if (p->idx < 199 && p->text >= 0) {
        color = 0x8066CCFF;
        if (p->timer % 45 >= 22) {
            color = 0x66CCFF;
        }
        mp_memset_us(r, 0, 16);
        if (p->obj->vt->unk_58(p->obj, r)) {
            x = r[2] + 0.01f;
            y = (r[1] + r[3]) * 0.5f;
            if (p->idx > 0 && p->buf[p->idx - 1] == ' ') {
                x += 0.02f;
            }
        } else {
            x = 0.2f;
            y = 0.555f;
        }
        gui_element_set_position(p->text, x, y);
        gui_element_set_size(p->text, 0.005f, 0.034f);
        gui_element_set_colour(p->text, color);
    }
}
/* localdecomp:end func_L39_006A9130 */
