#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */


typedef struct { s32 f0; s32 f4; u8 p8[0x18]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; u8 p3C[0x28]; s32 f64; s32 f68; u8 p6C[4]; s32 f70; u8 p74[8]; s32 f7C; u8 p80[0x10]; } S_EB;
extern S_EB D_00331AE0_00393728[];
extern s32 D_001D5B94_00393728;
extern s32 D_001D9E88_00393728;
/* localdecomp:start func_00393728 */
/* the copy of func_00393348 */
extern void func_00393830();
/* Configures the HUD widget slot given by the low four bits of slot_flags with its callbacks and
   settings, unless they are unchanged, and returns the slot's id. While D_001D5B94 is 5, only
   slots 0 and 2 are accepted (others return 0). Matching flag bits start the widget at once. */
s32 func_00393728(s32 slot_flags, s32 arg, void *init, void *update, void *draw, s32 f, s32 g) {
    s32 slot = slot_flags & 0xF;
    s32 flags = slot_flags & 0xFFF0;
    S_EB *widget = &D_00331AE0_00393728[slot];
    if (D_001D5B94_00393728 == 5 && slot != 2 && slot != 0) return 0;
    if (widget->f2C != f || widget->f28 != g || widget->f20 != arg || widget->f24 != flags || widget->f30 != (s32)init || widget->f34 != (s32)update || widget->f38 != (s32)draw) {
        widget->f2C = f;
        widget->f28 = g;
        widget->f20 = arg;
        widget->f30 = (s32)init;
        widget->f34 = (s32)update;
        widget->f38 = (s32)draw;
        widget->f64 = D_001D9E88_00393728++;
        widget->f68 = 1;
        widget->f24 = flags;
        widget->f7C = 0;
        widget->f70 = 0;
        if (flags & widget->f4 & 0x20) func_00393830(widget);
    }
    return widget->f64;
}
/* localdecomp:end func_00393728 */
