#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003EB270(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
/* --- end of declarations from other files --- */

typedef struct { u8 b[16]; } V16_func_003E5D08;
extern s32 D_001D9790_func_003EB270;
extern V16_func_003E5D08 D_001D96C0_func_003EB270;
/* localdecomp:start func_003EB270 */
/* from the US decomp's draft (rac3-uya-decomp); the types and externs are the file's */
s32 func_003EB270(void *element, f32 *out_left, f32 *out_top, f32 *out_right, f32 *out_bottom) {
    /* Returns the element's left, top, right and bottom inside the full screen when it is of
       this type, with 1; otherwise returns 0. */
    V16_func_003E5D08 screen_rect;
    f32 bounds[4];
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9790_func_003EB270) != 0) {
        screen_rect = D_001D96C0_func_003EB270;
        (*(s32 (**)(void *, void *, f32 *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x20))(element, &screen_rect, bounds, 1);
        *out_left = bounds[0];
        *out_top = bounds[1];
        *out_right = bounds[2];
        *out_bottom = bounds[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB270 */
