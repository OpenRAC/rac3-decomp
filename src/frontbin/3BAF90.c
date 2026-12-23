#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003BB0B0(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003BB0C0();
extern void func_003BB0C8();
extern s32 func_003BB0C0(void);
extern void func_003BB0C8(void);
/* --- end of declarations from other files --- */

extern s32 func_0038E548(f32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 D_001D9698;
extern void func_003BAF90(s32, s32, s32);
/* localdecomp:start func_003BAF90 */
/* Fits a title string: writes its text scale (1.2, reduced if the title would be wider than
   0.49) and a value from 6 to 11 that grows with its width, probably the frame's angle. Does
   nothing without a string. */
void func_003BAF90(s32 title, s32 scale_out, s32 angle_out) {
    f32 *scale = (f32 *)scale_out;
    f32 *angle = (f32 *)angle_out;
    f32 value;
    f32 width;
    f32 text_scale;
    f32 max_width;
    f32 lo;
    f32 hi;
    if (title != 0) {
        max_width = 0.49f;
        width = (f32)func_0038E548(1.2f, title, -1) / D_001D9698;
        text_scale = 1.2f;
        lo = 6.0f;
        hi = 11.0f;
        if (max_width < width) {
            text_scale = 0.588000059f / width;
            width = max_width;
        }
        value = func_003C4088(lo, hi, (width - 0.0f) / max_width);
        *angle = value;
        if (hi < value) {
            *angle = hi;
        } else if (value < lo) {
            *angle = lo;
        }
        *scale = text_scale;
    }
}
/* localdecomp:end func_003BAF90 */

extern s32 D_001D8BE8[];
/* localdecomp:start func_003BB0B0 */
extern s32 D_001D8BE8_003BB0B0;
/* Requests that the save slot screen close. */
void func_003BB0B0(void) {
    *(u8 *)&D_001D8BE8_003BB0B0 = 1;
}
/* localdecomp:end func_003BB0B0 */

/* localdecomp:start func_003BB0C0 */
extern u8 D_001D8BE8_003BB0C0;
/* Returns whether a close of the save slot screen has been requested. */
s32 func_003BB0C0(void) {
    return D_001D8BE8_003BB0C0;
}
/* localdecomp:end func_003BB0C0 */

/* localdecomp:start func_003BB0C8 */
extern u8 D_001D8BE8_003BB0C8;
/* Clears the save slot screen's close request. */
void func_003BB0C8(void) {
    D_001D8BE8_003BB0C8 = 0;
}
/* localdecomp:end func_003BB0C8 */

LINKER_REMNANT("asm/remnants", func_003BB0D0);
