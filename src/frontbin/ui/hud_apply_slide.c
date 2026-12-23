#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_apply_slide.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void hud_widget_set_anim();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } HudWidgetSlot;
extern HudWidgetSlot front_hud_widget_slots[];
extern s32 hud_anim_find(s32 key);

typedef struct { u8 p0[0x58]; s32 f58; s32 f5C; u32 f60; u8 p64[0x18]; s32 f7C; } HudWidgetSlide;
extern f32 front_hud_slide_curve_held[];
extern f32 front_hud_slide_curve_released[];
/* localdecomp:start func_00393690 */
/* Returns v, or 0 if it is negative. */
static __inline__ s32 lo0_00393690(s32 value) { return (value < 0) ? 0 : value; }
/* Offsets a widget's position for its slide animation. The curve index is frame minus delay
   while the hold timer runs, otherwise frame plus delay, limited to 0..23. The alignment flags
   pick the edge it slides from (top, bottom, left or right). */
void hud_apply_slide(HudWidgetSlide *widget, s32 *x, s32 *y, s32 frame, s32 delay) {
    s32 offset_x = 0;
    s32 offset_y = 0;
    s32 i;
    f32 amount;
    f32 *curve;

    if (widget->f7C) {
        frame -= delay;
    } else {
        frame += delay;
    }
    i = lo0_00393690(frame);
    if (i > 23) i = 23;

    if (widget->f7C) {
        amount = front_hud_slide_curve_held[i];
    } else {
        amount = front_hud_slide_curve_released[i];
    }
    if (widget->f60 & 1) {
        offset_y = -(s32)(amount * (widget->f5C + 52.0f) + 0.5f);
    } else if (widget->f60 & 2) {
        offset_y = amount * (widget->f5C + 52.0f) + 0.5f;
    } else if (widget->f60 & 4) {
        offset_x = -(s32)(amount * (widget->f58 + 20.0f) + 0.5f);
    } else if (widget->f60 & 8) {
        offset_x = amount * (widget->f58 + 20.0f) + 0.5f;
    }
    *x += offset_x;
    *y += offset_y;
}
/* localdecomp:end func_00393690 */
