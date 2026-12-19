#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013AF60 */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_12DA60;
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x80 - 0x28];
} Cd_12DA60;
extern int D_001A183C;
extern int D_001A1840;
extern char D_001B6130[];
extern char D_001B6140[];
extern char D_001B6158[];
extern char D_001B6170[];
extern char D_001B6198[];
extern Cd_12DA60 D_001CB080;
extern u8 D_001CB100[];
extern int D_001CC640_0013AF60[];
extern int func_00126260();
extern int func_00126270();
extern int func_00126280();
extern int func_001262A0();
extern int func_0013B838();
extern int func_00129490_0013AF60();
extern s32 func_00129C38(void *, s32, s32);
extern s32 func_00129E18();
extern int func_00128BF0();

int func_0013AF60(void)
{
    SemaParam_12DA60 sp;
    int i;
    int j;
    int r;

    i = 0;
    if (D_001A183C < 0) {
        sp.init_count = 1;
        sp.max_count = 1;
        sp.option = (u32)D_001B6130;
        D_001A183C = func_00126260(&sp);
        if (D_001A183C == -1) {
            return -101;
        }
        sp.max_count = 1;
        sp.init_count = 0;
        sp.option = (u32)D_001B6140;
        D_001A1840 = func_00126260(&sp);
        if (D_001A1840 == -1) {
            func_00126270(D_001A183C);
            D_001A183C = -1;
            return -101;
        }
    }
    func_0013B838(0, 0, 0);
    func_001262A0(D_001A183C);
    func_00129490_0013AF60(0);
    for (;;) {
        if (func_00129C38(&D_001CB080, 0x80000400, 0) < 0) {
            func_00128BF0(D_001B6158);
            for (;;) {
            }
        }
        if (D_001CB080.serve != 0) {
            break;
        }
        j = 0x100000;
        while (--j) {
        }
        i++;
        if (i >= 0x200) {
            func_00128BF0(D_001B6158);
            return -91;
        }
    }
    r = func_00129E18(&D_001CB080, 0xFE, 0, D_001CB100, 0x30, D_001CC640_0013AF60, 0xC, 0, 0);
    func_00126280(D_001A183C);
    if (r < 0) {
        D_001CB080.serve = 0;
        return -91;
    }
    if (D_001CC640_0013AF60[1] < 0x20A) {
        func_00128BF0(D_001B6170);
        D_001CB080.serve = 0;
        return -120;
    }
    if (D_001CC640_0013AF60[2] < 0x20E) {
        func_00128BF0(D_001B6198);
        D_001CB080.serve = 0;
        return -121;
    }
    return D_001CC640_0013AF60[0];
}
/* localdecomp:end func_0013AF60 */
