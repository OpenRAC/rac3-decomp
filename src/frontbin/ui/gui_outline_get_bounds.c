#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003ECBA0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
/* --- end of declarations from other files --- */

typedef struct { u8 b[16]; } V16_003E7638;
extern s32 D_001D9730_003ECBA0;
extern V16_003E7638 D_001D96C0_003ECBA0;
/* localdecomp:start func_003ECBA0 */
/* If the element is an outline, returns its left, top, right and bottom inside the full screen
   and returns 1; otherwise returns 0. */
s32 func_003ECBA0(void *element, f32 *out_left, f32 *out_top, f32 *out_right, f32 *out_bottom) {
    V16_003E7638 screen_rect;
    f32 bounds[4];
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9730_003ECBA0) != 0) {
        screen_rect = D_001D96C0_003ECBA0;
        (*(s32 (**)(void *, void *, f32 *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x20))(element, &screen_rect, bounds, 1);
        *out_left = bounds[0];
        *out_top = bounds[1];
        *out_right = bounds[2];
        *out_bottom = bounds[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECBA0 */
