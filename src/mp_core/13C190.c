#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C190 */
extern s32 func_00129E18();
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void func_0013BF08();
extern s32 D_001CC6C0_0013C190[];
extern u8 D_001CC680_0013C190[];
extern u8 D_001B6290_0013C190[];
s32 func_0013C190(s32 a) {
    s32 r;
    D_001CC6C0_0013C190[0] = a;
    r = func_00129E18(D_001CC680_0013C190, 3, 0, D_001CC6C0_0013C190, 0x80, D_001CC6C0_0013C190, 0x80, 0, 0);
    if (r < 0) {
        func_0013BF08(D_001B6290_0013C190);
        return 0;
    }
    return D_001CC6C0_0013C190[1];
}
/* localdecomp:end func_0013C190 */
