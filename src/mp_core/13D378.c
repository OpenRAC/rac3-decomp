#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0013D378(void);
extern s32 func_0013D3E0(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013D378 */
extern s32 func_00129E18();
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 D_001CCA00_0013D378[];
extern u8 D_001CC7C0_0013D378[];
s32 func_0013D378(void) {
    s32 r;
    D_001CCA00_0013D378[0] = 0x12;
    r = func_00129E18(D_001CC7C0_0013D378, 1, 0, D_001CCA00_0013D378, 0x80, D_001CCA00_0013D378, 0x80, 0, 0);
    if (r < 0) {
        return 0;
    }
    return D_001CCA00_0013D378[3];
}
/* localdecomp:end func_0013D378 */

/* localdecomp:start func_0013D3E0 */
extern u8 D_001CC7C0[];
typedef struct {
    s32 x0;
    s32 x4;
} Cmd_12FD50;

extern s32 D_001A1860;
extern Cmd_12FD50 D_001CCA00_0013D3E0;
extern void *D_001CCA80;
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

s32 func_0013D3E0(s32 en) {
    s32 old;
    s32 i;
    Cmd_12FD50 *p;

    old = D_001A1860;
    if (en == 0) {
        p = &D_001CCA00_0013D3E0;
        p->x0 = 0x18;
        D_001A1860 = 0;
        p->x4 = 0;
        while (func_00129E18(D_001CC7C0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        }
        return old;
    }
    if (old == 0) {
        p = &D_001CCA00_0013D3E0;
        p->x0 = 0x18;
        p->x4 = 1;
        while (func_00129E18(D_001CC7C0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        }
    }
    i = func_0012CD60();
    D_001CCA80 = CpuGp();
    D_001A1860 = en;
    if (i == 1) {
        func_0012CDB0();
    }
    return old;
}
/* localdecomp:end func_0013D3E0 */
