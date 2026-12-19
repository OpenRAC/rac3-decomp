#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012C6C8 */
extern u32 func_00126670(s32);
s32 func_0012C6C8(void) {
    u32 r = func_00126670(4) & 0x10000;
    return r != 0;
}
/* localdecomp:end func_0012C6C8 */

/* localdecomp:start func_0012C6F0 */
extern u32 func_00126670(s32);
extern void func_001266E0(void);
extern void func_0012E6C0(s32, s32);
s32 func_0012C6F0(void) {
    if (func_00126670(4) & 0x40000) {
        func_001266E0();
        func_0012E6C0(1, 1);
        func_0012E6C0(0, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0012C6F0 */
