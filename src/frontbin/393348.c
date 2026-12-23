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

typedef struct { s32 f0; s32 f4; u8 p8[0x18]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; u8 p3C[0x28]; s32 handle; s32 pending; u8 p6C[4]; s32 f70; u8 p74[8]; s32 hold_timer; u8 p80[0x10]; } S_EB;
extern S_EB D_00331AE0_00393348[];
extern s32 D_001D5B94_00393348;
extern s32 D_001D9E88_00393348;
/* localdecomp:start func_00393348 */
extern void func_00393450();
/* Configures the HUD widget slot given by the low four bits of slot_flags with its animation,
   callbacks, value pointer and maximum, unless they are unchanged, and returns the slot's
   handle. While D_001D5B94 is 5 only slots 0 and 2 are accepted (others return 0). If a flag bit
   matches the widget's current flags, the new settings take effect at once. */
s32 func_00393348(s32 slot_flags, s32 anim_key, void *init, void *update, void *draw, s32 value_ptr, s32 max_value) {
    s32 slot = slot_flags & 0xF;
    s32 flags = slot_flags & 0xFFF0;
    S_EB *widget = &D_00331AE0_00393348[slot];
    if (D_001D5B94_00393348 == 5 && slot != 2 && slot != 0) return 0;
    if (widget->f2C != value_ptr || widget->f28 != max_value || widget->f20 != anim_key || widget->f24 != flags || widget->f30 != (s32)init || widget->f34 != (s32)update || widget->f38 != (s32)draw) {
        widget->f2C = value_ptr;
        widget->f28 = max_value;
        widget->f20 = anim_key;
        widget->f30 = (s32)init;
        widget->f34 = (s32)update;
        widget->f38 = (s32)draw;
        widget->handle = D_001D9E88_00393348++;
        widget->pending = 1;
        widget->f24 = flags;
        widget->hold_timer = 0;
        widget->f70 = 0;
        if (flags & widget->f4 & 0x20) func_00393450(widget);
    }
    return widget->handle;
}
/* localdecomp:end func_00393348 */
