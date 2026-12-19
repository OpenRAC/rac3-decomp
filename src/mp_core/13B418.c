#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013B418 */
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12B1A8;
extern int func_00126280();
extern int func_001262B0();
extern s32 D_001A1838[];
typedef struct {
    s32 x0;
    u8 pad4[0xC];
    s32 x10;
    s32 x14;
    u8 pad18[0x18];
} McCmd_12DEC0;

extern Cd_12B1A8 D_001CB080_0013B418;
extern McCmd_12DEC0 D_001CB100_0013B418;
extern s32 D_001A183C;
extern u8 D_001CC640[];
extern void func_0013B1E0(void);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_0013B418(s32 a, s32 b, s32 c) {
    if (D_001CB080_0013B418.serve == 0) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    D_001CB100_0013B418.x0 = a;
    D_001CB100_0013B418.x10 = b;
    D_001CB100_0013B418.x14 = c;
    if (func_00129E18(&D_001CB080_0013B418, 4, 1, &D_001CB100_0013B418, 0x30, D_001CC640, 4, func_0013B1E0, 0) != 0) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838[0] = 4;
    return 0;
}
/* localdecomp:end func_0013B418 */
