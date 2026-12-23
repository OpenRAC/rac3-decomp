#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00393538();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } S_38ED78;
extern S_38ED78 D_00331AE0[];
extern s32 func_00392F68(s32 key);

typedef struct { u8 p0[0x58]; s32 f58; s32 f5C; u32 f60; u8 p64[0x18]; s32 f7C; } S_38EE58;
extern f32 D_00332230[];
extern f32 D_00332290[];
/* localdecomp:start func_00393690 */
/* Returns v, or 0 if it is negative. */
static __inline__ s32 lo0_00393690(s32 value) { return (value < 0) ? 0 : value; }
/* Offsets a widget's position for its slide animation. The curve index is frame minus delay
   while the hold timer runs, otherwise frame plus delay, limited to 0..23. The alignment flags
   pick the edge it slides from (top, bottom, left or right). */
void func_00393690(S_38EE58 *widget, s32 *x, s32 *y, s32 frame, s32 delay) {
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
        amount = D_00332230[i];
    } else {
        amount = D_00332290[i];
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
