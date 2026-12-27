#include "common.h"
#include "names/boot_elf.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393A70 */
/* the copy of `hud_apply_slide` */
extern f32 hud_slide_curve_released_00393A70[] __asm__("D_00332290");
extern f32 hud_slide_curve_held_00393A70[] __asm__("D_00332230");
/* Returns v, or 0 if it is negative. */
static __inline__ s32 lo0_00393A70(s32 value) { return (value < 0) ? 0 : value; }
/*
 * Offsets a widget's position for its slide animation. The progress index is frame minus or plus
 * delay, limited to 0..23, into one of two curves chosen by the word; the flags pick the edge it
 * slides from (top, bottom, left or right).
 */
void hud_apply_slide(HudWidgetSlide *widget, s32 *x, s32 *y, s32 frame, s32 delay) {
    s32 offset_x = 0;
    s32 offset_y = 0;
    s32 i;
    f32 amount;
    f32 *curve;

    if (widget->unk_7C) {
        frame -= delay;
    } else {
        frame += delay;
    }
    i = lo0_00393A70(frame);
    if (i > 23) i = 23;

    if (widget->unk_7C) {
        amount = hud_slide_curve_held_00393A70[i];
    } else {
        amount = hud_slide_curve_released_00393A70[i];
    }
    if (widget->unk_60 & 1) {
        offset_y = -(s32)(amount * (widget->unk_5C + 52.0f) + 0.5f);
    } else if (widget->unk_60 & 2) {
        offset_y = amount * (widget->unk_5C + 52.0f) + 0.5f;
    } else if (widget->unk_60 & 4) {
        offset_x = -(s32)(amount * (widget->unk_58 + 20.0f) + 0.5f);
    } else if (widget->unk_60 & 8) {
        offset_x = amount * (widget->unk_58 + 20.0f) + 0.5f;
    }
    *x += offset_x;
    *y += offset_y;
}
/* localdecomp:end func_00393A70 */

