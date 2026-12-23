#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AD270 */
/* Does nothing (the draw routine for message boxes of kind 2). */
s32 func_003AD270(void) {
}
/* localdecomp:end func_003AD270 */

void func_003873C0();
void func_003ACC38(void *);
typedef struct { u8 pad0[0xB0]; f32 fB0; } S_00225980_003A7CD0_003A7CD0;
extern S_00225980_003A7CD0_003A7CD0 D_00225900[];
/* localdecomp:start func_003AD278 */
/* from boot_elf's func_003AD630 */
extern s32 func_003AD270();
/* Draws a visible message box according to its kind, with the view's field of view set to 0.62
   while drawing. */
void func_003AD278(void *box) {
    f32 saved_fov;
    s32 kind;

    if (*(*(f32 **)((u8 *)(box) + 4)) != 0.0f) {
        saved_fov = D_00225900->fB0;
        D_00225900->fB0 = 0.62f;
        func_003873C0();
        kind = (*(s32 *)((u8 *)(box) + 0x1A8));
        switch (kind) {                          /* irregular */
        case 0:
            func_003ACC38(box);
            break;
        case 2:
            ((void (*)(void *))func_003AD270)(box);
            break;
        }
        D_00225900->fB0 = saved_fov;
        func_003873C0();
    }
}
/* localdecomp:end func_003AD278 */
