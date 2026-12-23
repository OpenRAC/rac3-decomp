#include "common.h"

/* localdecomp:start func_L01_0042C740 */
typedef struct {
    s32 w0;
    s32 w4;
} S_429998e;

typedef struct {
    s32 a;
    s32 b;
} S_429998p;

typedef struct {
    u8 pad0[0x1284];
    s32 w1284;
    S_429998p e[1];
} S_429998t;

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad34[0x6C - 0x34];
    S_429998e *p6C;
    u8 pad70[0x90 - 0x70];
    u32 arr90[68];
} S_429998;

extern S_429998t D_00160C40;
extern S_429998 D_L01_001E6D80;
extern void func_003A2598(S_429998e *a0, s32 a1, s32 a2);
extern void func_003A2750(s32 a0);
extern void func_0038A238(s32 a0);

/* Reads entry idx of the table at D_00160C40+0x1288 into the buffer at cutscene state +0x6C,
   then fills up to 68 pointers at +0x90 to the blocks listed at its start. A nonzero a1 also
   waits for the read and starts a screen fade of that kind. */
void func_L01_0042C740(s32 index, s32 fade) {
    S_429998 *cutscene;
    S_429998e *entry;
    s32 i;

    cutscene = &D_L01_001E6D80;
    func_003A2598(cutscene->p6C, D_00160C40.e[index].a + D_00160C40.w1284, D_00160C40.e[index].b);
    if (fade != 0) {
        func_003A2750(0);
        func_0038A238(fade);
    }
    cutscene->w30 = index;
    func_003A2750(1);
    entry = cutscene->p6C;
    for (i = 0; i < 68 && entry->w4 != 0; i++, entry++) {
        D_L01_001E6D80.arr90[i] = (u32)((u8 *)D_L01_001E6D80.p6C + (entry->w0 + 0x800));
    }
}
/* localdecomp:end func_L01_0042C740 */
