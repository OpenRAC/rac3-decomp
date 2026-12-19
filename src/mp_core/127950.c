#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00127950 */
extern u8 D_001C3480[];
typedef struct {
    volatile s32 f0;
    volatile s32 f4;
    volatile s32 f8;
    volatile s32 fC;
    s32 f10;
    s32 f14;
    void *f18;
} S_1204C0;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 f6;
    u8 f7;
    u32 f8;
} R_1204C0;
extern S_1204C0 D_001C3450_00127950;
extern u8 D_001C35C0[];

s32 func_00127950(void)
{
    extern void func_001264E0(s32);
    extern s32 func_00127370(u16, s32, s32);
    extern void func_00127570();
    extern void *func_001274C8(s32);
    S_1204C0 *state = &D_001C3450_00127950;
    R_1204C0 *p;
    R_1204C0 *q;

    func_001264E0(0);
    state->f0 = func_00127370(0x210, (s32)state, (s32)func_00127570);
    if (state->f0 < 0) {
        return 0;
    }
    state->fC = 0;
    state->f4 = 0;
    state->f8 = 0;
    q = (R_1204C0 *)((u32)D_001C35C0 | 0x20000000);
    p = (R_1204C0 *)((u32)D_001C3480 | 0x20000000);
    state->f14 = (s32)q;
    state->f10 = (s32)p;
    p->f4 = 0x210;
    p->f6 = 0x45;
    p->f7 = 0x48;
    p->f2 = 0;
    p->f8 = 0;
    state->f18 = func_001274C8(0x100);
    return 1;
}
/* localdecomp:end func_00127950 */
TEXT_FILL(1);
