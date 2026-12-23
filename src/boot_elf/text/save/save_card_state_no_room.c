#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39BCB0.c's earlier functions */
extern s32 D_00142438[];

extern s32 D_00142438[];
extern s32 D_001D4CE8_0039BD20;
/* localdecomp:start func_0039BD20 */
/* from frontbin's func_0039B940 */
extern s32 D_001D4CE8_0039BD20;
__asm__(".extern D_001D4CE8_0039BD20, 16");
extern s32 D_00142438[];
/* Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. */
void func_0039BD20(void) {
    if (D_00142438[0] != 2) {
        D_001D4CE8_0039BD20 = 4;
    }
}
/* localdecomp:end func_0039BD20 */
