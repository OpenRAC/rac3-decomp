#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013AA78 */
extern int func_00128BF0();
extern char D_001B60C0[];
void func_0013AA78(volatile s32 *p) {
    extern int func_00128BF0();
    extern u32 func_0013AEC0(volatile s32 *);
    s32 n = 0x1000000;
    while (*p & 0x100) {
        if (--n < 0) {
            func_00128BF0(D_001B60C0);
            func_0013AEC0(p);
        }
    }
}
/* localdecomp:end func_0013AA78 */
