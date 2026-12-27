#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */

/* localdecomp:start func_00393808 */
/* Initializes a number counter widget: reads the starting value, capped at the maximum (99999 if
   there is no usable value pointer), and enlarges the widget to fit the digits of the maximum. */
void hud_counter_init(void *widget) {
    HudCounterInitView *counter = widget;
    s32 *value_ptr;
    s32 extra_digits, limit, flags, old_height;
    value_ptr = counter->unk_0C;
    if (value_ptr != 0 && ((s32)value_ptr & 3) == 0) {
        counter->limit2 = *value_ptr;
        if (counter->limit < counter->limit2) counter->limit2 = counter->limit;
        counter->limit3 = counter->limit2;
    } else {
        counter->limit2 = 99999;
        counter->limit3 = 99999;
    }
    extra_digits = 0;
    limit = counter->limit;
    flags = counter->flags;
    old_height = counter->height;
    if (limit >= 10) {
        do { limit /= 10; extra_digits++; } while (limit >= 10);
    }
    if ((flags & 3) == 0 && (flags & 0xC) != 0) {
        counter->height = old_height + (extra_digits + 1) * 12;
        if (counter->unk_58 < 0xE) counter->unk_58 = 0xE;
    } else {
        if (old_height < 12) counter->height = 12;
        counter->unk_58 = counter->unk_58 + (extra_digits + 1) * 14;
    }
}
/* localdecomp:end func_00393808 */


/* localdecomp:start func_003938F8 */
extern void hud_counter_init(void *);
 
/* Initializes a number counter widget that stays up for 180 frames. */
void hud_counter_init_timed(struct HudCounterWidget2 *widget) {
    widget->unk_7C = 0xB4;
    widget->unk_48 = 0;
    widget->unk_4A = 0;
    hud_counter_init(widget);
}
/* localdecomp:end func_003938F8 */

LINKER_REMNANT("asm/remnants", func_00393928);

/* localdecomp:start func_00393930 */
#include "vu0.h"
extern int abs(int);
/* Updates a number counter: moves the shown number toward the current value in steps that grow
   with the difference (counted in halves), keeps the widget up for 150 frames after a change,
   winds its two opening steps up or down and advances its animation. */
void hud_counter_update(HudCounterInitHudCounterWidget *counter) {
    extern s32 hud_anim_frame();
    u8 *fade = counter->fade;
    s32 difference, step;
    if (counter->unk_0C != 0) {
        s32 value = *counter->unk_0C;
        if (value < 0) value = 0;
        counter->unk_78 = value;
        if (counter->unk_08 < value) counter->unk_78 = counter->unk_08;
    }
    if (counter->shown != counter->unk_78) {
        counter->unk_7C = 150;
        if (counter->unk_6C >= 24) {
            difference = abs(counter->shown - counter->unk_78);
            if (difference != 0) {
                step = (s32)(sqrt_asm((f32)difference / 25.0f) * 5.0f);
                { s32 quarter = difference / 4; if (quarter > step) step = quarter; }
                if (step > 121) step = 121;
                else if (step < 1) step = 1;
                fade[3] += step;
                if (fade[3] >= 3) {
                    u32 half_steps = fade[3];
                    s32 shown = counter->shown;
                    step = half_steps >> 1;
                    if (counter->unk_78 < shown) counter->shown = shown - step;
                    else counter->shown = shown + step;
                    fade[3] -= step * 2;
                }
            }
        }
    }
    if (counter->unk_7C >= 4) {
        if (fade[0] < 7) fade[0]++;
        else if (fade[1] < 7) fade[1]++;
    } else {
        if (fade[1] != 0 || fade[0] != 0) counter->unk_6C = 1;
        if (fade[1] != 0) fade[1]--;
        else if (fade[0] != 0) fade[0]--;
    }
    hud_anim_frame(counter->unk_40);
}
/* localdecomp:end func_00393930 */

extern s32 hud_anim_frame();

LINKER_REMNANT("asm/remnants", func_00393AF0);
