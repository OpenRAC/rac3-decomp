#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00138C48 */
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x40 - 0x28];
} Cd_12B800;
extern int D_0019FC10;
extern volatile int D_0019FC30;
extern int D_0019FC40;
extern int D_0019FC50;
extern char D_001B5C70[];
extern char D_001B5C90[];
extern char D_001B5CA8[];
extern Cd_12B800 D_001CB010_00138C48;
extern int D_001CB050;
extern int D_001A1680[];
extern int func_00128BF0();
extern int func_00126280();
extern int func_001262B0();
extern int func_00129490_00138C48();
extern void func_001293E0();
extern int func_00138008();
extern int func_00138A30();
extern int func_0012CD60();
extern int func_0012CDB0_00138C48();
extern s32 func_00129C38(void *, s32, s32);
extern s32 func_00129E18();

int func_00138C48(int mode)
{
    int i;
    int j;
    int r;
    int k;

    if (D_0019FC10 > 0) {
        func_00128BF0(D_001B5CA8);
    }
    func_00138008();
    if (D_0019FC30 != func_001262B0(D_0019FC30)) {
        return mode != 8 ? 6 : -1;
    }
    func_00129490_00138C48(0);
    i = 0;
    if (D_0019FC50 < 0) {
        for (;;) {
    bind:
        if (func_00129C38(&D_001CB010_00138C48, 0x8000059C, 0) < 0) {
            if (D_0019FC10 > 0) {
                func_00128BF0(D_001B5C70);
            }
            j = 0x100000;
            while (j--) {
            }
            goto bind;
        }
        if (D_001CB010_00138C48.serve != 0) {
            D_0019FC50 = 0;
            break;
        }
        if (i > 16) {
            func_00126280(D_0019FC30);
            return func_00138A30(mode);
        }
        k = i + 1;
        j = 0x100000;
        while (j--) {
        }
        i = k;
        }
    }
    r = func_0012CD60();
    D_0019FC40 = 0;
    if (r) {
        func_0012CDB0_00138C48();
    }
    D_001CB050 = mode;
    func_001293E0(&D_001CB050, 4);
    if (func_00129E18(&D_001CB010_00138C48, 0, 0, &D_001CB050, 4, D_001A1680, 4, 0, 0) < 0) {
        func_00126280(D_0019FC30);
        return mode != 8 ? 6 : -1;
    }
    if (D_0019FC10 > 0) {
        func_00128BF0(D_001B5C90);
    }
    r = *(int *)((u32)D_001A1680 | 0x20000000);
    func_00126280(D_0019FC30);
    return r;
}
/* localdecomp:end func_00138C48 */
