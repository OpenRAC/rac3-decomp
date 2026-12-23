#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
} S_003CD938;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void func_L07_003CD2E8(void *, s32);

/* localdecomp:start func_L07_003CD2E8 */
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L07_003CE320(void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Changes the bladed robot's state, setting the walker speeds or animation that go with it. */
void func_L07_003CD2E8(void *moby_ptr, s32 state) {
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);

    switch (state) {
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        break;
    case 5:
    case 6:
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 4);
        }
        break;
    case 7:
        *(f32 *)(vars + 0x170) = 0.00320000015f;
        *(f32 *)(vars + 0x178) = 0.0500000045f;
        *(f32 *)(vars + 0x174) = 0.00320000015f;
        if (moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, 2);
        }
        break;
    case 8:
        *(f32 *)(vars + 0x170) = 0.00800000038f;
        *(f32 *)(vars + 0x178) = 0.100000009f;
        *(f32 *)(vars + 0x174) = 0.00800000038f;
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 2);
        }
        break;
    case 9:
        *(f32 *)(vars + 0x170) = 0.00720000034f;
        *(f32 *)(vars + 0x178) = 0.160000011f;
        *(f32 *)(vars + 0x174) = 0.00720000034f;
        if (moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, 2);
        }
        break;
    case 10:
        if (moby[0x43] != 5) {
            func_003C3A10(moby, 5, 0, 2);
        }
        break;
    case 11:
        if (moby[0x43] != 6) {
            func_003C3A10(moby, 6, 0, 7);
        }
        break;
    case 12:
        if (moby[0x43] != 0xA) {
            func_003C3A10(moby, 0xA, 0, 2);
        }
        break;
    case 13:
        if (moby[0x43] != 0xB) {
            func_003C3A10(moby, 0xB, 0, 2);
        }
        break;
    case 14:
        func_L07_003CE320(moby);
        vars[0x407] = 1;
        if (moby[0x43] != 0xC) {
            func_003C3A10(moby, 0xC, 0, 2);
        }
        break;
    case 15:
        func_L07_003CE320(moby);
        vars[0x407] = 1;
        if (moby[0x43] != 0xD) {
            func_003C3A10(moby, 0xD, 0, 2);
        }
        break;
    case 16:
        func_L07_003CE320(moby);
        vars[0x407] = 1;
        if (moby[0x43] != 0xD) {
            func_003C3A10(moby, 0xD, 0, 2);
        }
        break;
    case 17:
        if (moby[0x43] != 0xE) {
            func_003C3A10(moby, 0xE, 0, 2);
        }
        break;
    case 18:
        if (moby[0x43] != 8) {
            func_003C3A10(moby, 8, 0, 2);
        }
        break;
    case 19:
        if (moby[0x43] != 7) {
            func_003C3A10(moby, 7, 0, 2);
        }
        break;
    case 20:
        if (moby[0x43] != 9) {
            func_003C3A10(moby, 9, 0, 2);
        }
        break;
    case 21:
        func_L07_003CE320(moby);
        vars[0x407] = 1;
        if (moby[0x43] != 0xF) {
            func_003C3A10(moby, 0xF, 0, 2);
        }
        break;
    case 22:
        if (moby[0x43] != 0x10) {
            func_003C3A10(moby, 0x10, 0, 2);
        }
        break;
    case 23:
        if (moby[0x43] != 0x11) {
            func_003C3A10(moby, 0x11, 0, 2);
        }
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003CD2E8 */

/* localdecomp:start func_L07_003CD610 */
#include "structs/moby.h"
typedef int TI_003CD610 __attribute__((mode(TI)));
extern S_003CD938 D_L07_001DE6F4[1];

/* Walks the robot around its target toward its assigned angle, at just inside the current
   attack's maximum range. */
void func_L07_003CD610(struct Moby *moby) {
    extern void func_L07_003BB2A8(f32 *, f32 *, f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern s32 func_L01_0045A7A8(void *, f32 *, f32);
    extern void func_L07_003CEA60(void *);
    TI_003CD610 goal[2];
    u8 *vars = moby->pvar;
    f32 weave;
    func_L07_003BB2A8((f32 *)goal, (f32 *)(vars + 0x130), *(f32 *)(vars + 0x410), D_L07_001DE6F4[vars[0x404]].f0 - 0.5f);
    weave = func_0038DB00(*(f32 *)(vars + 0x414), *(f32 *)(vars + 0x410)) * 0.15f;
    goal[1] = *(TI_003CD610 *)&moby->position;
    func_L01_0045A7A8(moby, (f32 *)goal, weave);
    func_L07_003CEA60(moby);
}
/* localdecomp:end func_L07_003CD610 */
