#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003EC870(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
/* --- end of declarations from other files --- */

typedef struct { u8 b[16]; } V16_003E6F50;
extern s32 D_001D9760_003EC870;
extern V16_003E6F50 D_001D96C0_003EC870;
/* localdecomp:start func_003EC870 */
typedef struct {
    u8 pad[0x10];
    s32 (*isA)(void *, s32);
    u8 pad14[0xC];
    s32 (*get)(void *, void *, f32 *, s32);
} VT_003EC870;
/* If the element is a sprite, asks it for its aligned rectangle within D_001D96C0 (probably the
   whole screen) and writes the four edges out. Returns 1 if it was, else 0. */
s32 func_003EC870(void *element, f32 *out_left, f32 *out_top, f32 *out_right, f32 *out_bottom) {
    V16_003E6F50 screen_rect;
    f32 bounds[4];
    if ((*(VT_003EC870 **)((u8 *)element + 8))->isA(element, D_001D9760_003EC870) != 0) {
        screen_rect = D_001D96C0_003EC870;
        (*(VT_003EC870 **)((u8 *)element + 8))->get(element, &screen_rect, bounds, 1);
        *out_left = bounds[0];
        *out_top = bounds[1];
        *out_right = bounds[2];
        *out_bottom = bounds[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC870 */
