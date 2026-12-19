#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int func_0013C200(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C200 */
extern s32 func_00129E18();
extern s32 D_001CC680[];
extern s32 D_001CC6C0[];
extern u8 D_001B62E0[];
extern void func_0013BF08();

s32 func_0013C200(void) {
    s32 r;
    r = func_00129E18(D_001CC680, 5, 0, D_001CC6C0, 0x80, D_001CC6C0, 0x80, 0, 0);
    if (r < 0) {
        func_0013BF08(D_001B62E0);
        return 0;
    }
    return D_001CC6C0[0];
}
/* localdecomp:end func_0013C200 */
TEXT_FILL(1);
