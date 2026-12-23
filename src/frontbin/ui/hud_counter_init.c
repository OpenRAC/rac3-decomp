#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_counter_init.h"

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

/* localdecomp:start func_00393808 */
typedef struct { u8 p0[8]; s32 f8; s32 *fC; u8 p1[0x48]; s32 f58; s32 f5C; s32 f60; u8 p2[0x10]; s32 f74; s32 f78; } S;
/* Initializes a number counter widget: reads the starting value, capped at the maximum (99999 if
   there is no usable value pointer), and enlarges the widget to fit the digits of the maximum. */
void hud_counter_init(void *widget) {
    S *counter = (S *)widget;
    s32 *value_ptr;
    s32 extra_digits, limit, flags, old_height;
    value_ptr = counter->fC;
    if (value_ptr != 0 && ((s32)value_ptr & 3) == 0) {
        counter->f78 = *value_ptr;
        if (counter->f8 < counter->f78) counter->f78 = counter->f8;
        counter->f74 = counter->f78;
    } else {
        counter->f78 = 99999;
        counter->f74 = 99999;
    }
    extra_digits = 0;
    limit = counter->f8;
    flags = counter->f60;
    old_height = counter->f5C;
    if (limit >= 10) {
        do { limit /= 10; extra_digits++; } while (limit >= 10);
    }
    if ((flags & 3) == 0 && (flags & 0xC) != 0) {
        counter->f5C = old_height + (extra_digits + 1) * 12;
        if (counter->f58 < 0xE) counter->f58 = 0xE;
    } else {
        if (old_height < 12) counter->f5C = 12;
        counter->f58 = counter->f58 + (extra_digits + 1) * 14;
    }
}
/* localdecomp:end func_00393808 */

/* US draft of `hud_counter_init_timed` (rac3-uya-decomp func_0038F0C0, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003938F8 */
extern void hud_counter_init(void *);
 
/* Initializes a number counter widget that stays up for 180 frames. */
void hud_counter_init_timed(void *widget) {
    *(s32 *)((u8 *)widget + 0x7C) = 0xB4;
    *(s16 *)((u8 *)widget + 0x48) = 0;
    *(s16 *)((u8 *)widget + 0x4A) = 0;
    hud_counter_init(widget);
}
/* localdecomp:end func_003938F8 */

LINKER_REMNANT("asm/remnants", func_00393928);

/* localdecomp:start func_00393930 */
#include "vu0.h"
extern int abs(int);
typedef struct { u8 p0[8]; s32 f8; s32 *fC; u8 p10[0x5C]; s32 f6C; u8 b70[4]; s32 f74; s32 f78; s32 f7C; } HudCounterWidget;
/* Updates a number counter: moves the shown number toward the current value in steps that grow
   with the difference (counted in halves), keeps the widget up for 150 frames after a change,
   winds its two opening steps up or down and advances its animation. */
void hud_counter_update(HudCounterWidget *counter) {
    extern s32 hud_anim_frame();
    u8 *fade = counter->b70;
    s32 difference, step;
    if (counter->fC != 0) {
        s32 value = *counter->fC;
        if (value < 0) value = 0;
        counter->f78 = value;
        if (counter->f8 < value) counter->f78 = counter->f8;
    }
    if (counter->f74 != counter->f78) {
        counter->f7C = 150;
        if (counter->f6C >= 24) {
            difference = abs(counter->f74 - counter->f78);
            if (difference != 0) {
                step = (s32)(sqrt_asm((f32)difference / 25.0f) * 5.0f);
                { s32 quarter = difference / 4; if (quarter > step) step = quarter; }
                if (step > 121) step = 121;
                else if (step < 1) step = 1;
                fade[3] += step;
                if (fade[3] >= 3) {
                    u32 half_steps = fade[3];
                    s32 shown = counter->f74;
                    step = half_steps >> 1;
                    if (counter->f78 < shown) counter->f74 = shown - step;
                    else counter->f74 = shown + step;
                    fade[3] -= step * 2;
                }
            }
        }
    }
    if (counter->f7C >= 4) {
        if (fade[0] < 7) fade[0]++;
        else if (fade[1] < 7) fade[1]++;
    } else {
        if (fade[1] != 0 || fade[0] != 0) counter->f6C = 1;
        if (fade[1] != 0) fade[1]--;
        else if (fade[0] != 0) fade[0]--;
    }
    hud_anim_frame((u8 *)counter + 0x40);
}
/* localdecomp:end func_00393930 */

typedef struct { u8 p0[8]; s32 f8; s32 *fC; u8 p10[0x5C]; s32 f6C; u8 b70[4]; s32 f74; s32 f78; s32 f7C; } S_38F0F8;
extern s32 hud_anim_frame();

LINKER_REMNANT("asm/remnants", func_00393AF0);
