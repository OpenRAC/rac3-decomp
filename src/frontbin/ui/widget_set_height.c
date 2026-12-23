#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */


/* localdecomp:start func_003ABD10 */
/* Stores `value` at +0x2C of a bar widget (the bars here are given 1). */
void func_003ABD10(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 0x2C) = value;
}
/* localdecomp:end func_003ABD10 */

/* localdecomp:start func_003ABD18 */
/* Sets the height of a widget (second float of its size block). */
void func_003ABD18(void *widget, s32 height) {
    *(f32 *)(*(u8 **)((u8 *)widget + 4) + 4) = (f32)height;
}
/* localdecomp:end func_003ABD18 */

/* localdecomp:start func_003ABD30 */
/* Sets the bar widget's background color. */
void func_003ABD30(void *widget, s32 color) {
    *(s32 *)((u8 *)widget + 0x38) = color;
}
/* localdecomp:end func_003ABD30 */
