#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_00149C90(void *);
extern s32 func_00127108(s32);
extern s32 func_00148508(void *, s32, void *, s32, s32);
extern s32 func_00147FF0(void *);
extern void *D_001A1B28;
extern void *D_001A1B2C;

/* localdecomp:start func_00149F88 */
s32 func_00149F88(void *arg0, void *arg1) {
    s32 i;
    s32 res;

    i = 1000;
    while (i-- != 0) {
        func_00149C90(arg0);
        func_00127108(100);
    }
    res = func_00148508(arg0, 0x38, arg1, 0, 4);
    if (res < 0) {
        return -0x21E;
    }
    i = 1000;
    while (i-- != 0) {
        func_00149C90(arg0);
        func_00127108(100);
    }
    if (func_00147FF0(D_001A1B28) != 0) {
        return -0x21C;
    }
    if (func_00147FF0(D_001A1B2C) != 0) {
        return -0x21C;
    }
    D_001A1B2C = 0;
    D_001A1B28 = 0;
    return 0;
}
/* localdecomp:end func_00149F88 */
