/* NTSC-U counterpart of func_L04_00365438 (src/levels/shared/L04_00362CE0.c). */
#include "common.h"
#include "vu0.h"
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *D_L04_001DFACC;
extern s32 func_0037E208(s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern u8 *D_L04_001DFACC;
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *D_L04_001DFACC;
extern void func_L01_00442AA8(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern u8 *D_L04_001DFACC;
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_L01_0044AF40(void *, f32);
extern u8 *D_L04_001DFACC;
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_00452EC8();
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern u8 *D_L04_001DFACC;
extern u8 *D_L04_001DFACC;
extern s32 func_L01_00452EC8();
extern s32 func_0037E208(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_0044AF40(void *, f32);
extern void func_L01_00442AA8(s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);


/* localdecomp:start func_L04_00364350 */
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_L01_0044AF40(void *, f32);
extern void func_L04_00360940(u8 *, u8 *, s32, s32);
extern void func_L01_00442AA8(s32, s32);
extern s32 func_0037E1D8(s32);
__asm__(".extern D_L04_001DD728, 4");
extern f32 D_L04_001DD728[] __attribute__((section(".sdata")));
extern u8 *D_L04_001DFACC;

s32 func_L04_00364350(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    s32 i;
    u8 *row;
    if (func_L01_00452EC8(a0) != 0) {
        if (a0[0x43] != 6) {
            func_003BE4F0(a0, 6, 0, (func_0037E208(4, 10)));
        }
        *(s32 *)(pv + 0x368) = -1;
        do { } while (0); /* an empty (compiled-out) macro */
    }
    for (i = *(s32 *)(pv + 0x368); i < 4; i++) {
        if (func_L01_0044AF40(a0, D_L04_001DD728[i]) != 0 && a0[0x42] == 6) {
            *(s32 *)(pv + 0x368) = i;
            func_L04_00360940(a0, pv, i, 4);
        }
    }
    if (a0[0x60] & 2) {
        if (a0[0x21] != 0xFF) {
            func_L01_00442AA8(a0[0x21], 0);
        }
        if (*(s32 *)(pv + 0x38C) != -1 && (row = D_L04_001DFACC + *(s32 *)(pv + 0x38C) * 0x30, *(s16 *)(row + 0x32) != 0)) {
            func_L01_00441FB8(a0, 10, -1);
        }
        if (a0[0x95] == 4) {
            func_L01_00441FB8(a0, 10, -1);
        }
        if (func_0037E1D8(3) != 0 || *(s32 *)(pv + 0x38C) == -1) {
            func_L01_00441FB8(a0, 0x11, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364350 */
