#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_apply_slide.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393A70 */
/* the copy of func_00393690 */
extern f32 hud_slide_curve_released_00393A70[] __asm__("D_00332290");
extern f32 hud_slide_curve_held_00393A70[] __asm__("D_00332230");
typedef struct { u8 p0[0x58]; s32 f58; s32 f5C; u32 f60; u8 p64[0x18]; s32 f7C; } S_38EE58_00393A70;
/* Returns v, or 0 if it is negative. */
static __inline__ s32 lo0_00393A70(s32 value) { return (value < 0) ? 0 : value; }
/* Offsets a widget's position for its slide animation. The progress index is frame minus or plus
   delay, limited to 0..23, into one of two curves chosen by the word at +0x7C; the flags at
   +0x60 pick the edge it slides from (top, bottom, left or right). */
void hud_apply_slide(S_38EE58_00393A70 *widget, s32 *x, s32 *y, s32 frame, s32 delay) {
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
    i = lo0_00393A70(frame);
    if (i > 23) i = 23;

    if (widget->f7C) {
        amount = hud_slide_curve_held_00393A70[i];
    } else {
        amount = hud_slide_curve_released_00393A70[i];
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
/* localdecomp:end func_00393A70 */

typedef struct { u8 p0[0x58]; s32 f58; s32 f5C; u32 f60; u8 p64[0x18]; s32 f7C; } HudWidgetSlide;
extern f32 hud_slide_curve_held[];
extern f32 hud_slide_curve_released[];
