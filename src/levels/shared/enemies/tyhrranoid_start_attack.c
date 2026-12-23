#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3AC810;

/* localdecomp:start func_L13_003AE880 */
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L13_003AE8C8(u8 *);
/* Enters state 8 if the path at pvars +0x380 exists, else starts an attack. */
void func_L13_003AE880(u8 *moby) {
    if (*(s32 *)(*(u8 **)(moby + 104) + 896) != -1) {
        func_L01_004450F0(moby, 8, -1);
    } else {
        func_L13_003AE8C8(moby);
    }
}
/* localdecomp:end func_L13_003AE880 */

/* localdecomp:start func_L13_003AE8C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L13_003ACAE0.c */
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Starts the next attack: state 16 if the flag at pvars +0x3AE is set, else state 10 (move to a
   spot) if there is an area at pvars +0x390, else state 13. */
void func_L13_003AE8C8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (pvars[0x3AE] != 0) {
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 3);
        }
        func_L01_004450F0(moby, 0x10, -1);
    } else {
        s32 area_index = *(s32 *)(pvars + 0x390);
        if (area_index != -1) {
            if (moby[0x43] != 0x18) {
                func_003C3A10(moby, 0x18, 0, 3);
            }
            func_L01_004450F0(moby, 0xA, -1);
        } else {
            if (moby[0x43] != 0x1A) {
                func_003C3A10(moby, 0x1A, 0, 7);
            }
            func_L01_004450F0(moby, 0xD, -1);
        }
    }
}
/* localdecomp:end func_L13_003AE8C8 */

/* localdecomp:start func_L13_003AE990 */
extern void func_L13_003AEA10(u8 *arg0);
extern void func_L13_003AEB48(void *);
extern void func_L13_003AEBC8(void *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* One on foot with a path at pvars +0x380 sets off along it (state 19); otherwise it goes on to
   engage the target. */
void func_L13_003AE990(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (pvars[0x3AB] == 0 && *(s32 *)(pvars + 0x380) != -1) {
        if (pvars[0x3AA] != 0) {
            func_L13_003AEB48(moby);
        } else {
            func_L13_003AEBC8(moby);
        }
        func_L01_004450F0(moby, 0x13, -1);
    } else {
        func_L13_003AEA10(moby);
    }
}
/* localdecomp:end func_L13_003AE990 */

/* localdecomp:start func_L13_003AEA10 */
extern void func_L13_003AEB48(void *);
extern void func_L13_003AEBC8(void *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Chooses how to engage: state 23 with an area at pvars +0x38C, else state 21 with one at
   +0x394, else state 22. */
void func_L13_003AEA10(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 104);

    if (*(s32 *)(pvars + 908) != -1) {
        ((void (*)(u8 *))func_L13_003AEBC8)(moby);
        func_L01_004450F0(moby, 23, -1);
    } else if (*(s32 *)(pvars + 916) != -1) {
        ((void (*)(u8 *))func_L13_003AEBC8)(moby);
        func_L01_004450F0(moby, 21, -1);
    } else {
        ((void (*)(u8 *))func_L13_003AEB48)(moby);
        func_L01_004450F0(moby, 22, -1);
    }
}
/* localdecomp:end func_L13_003AEA10 */

/* localdecomp:start func_L13_003AEA98 */
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern f32 func_L01_0040E570(u8 *, u8 *);
extern f32 D_L13_001DE6B4;

/* Picks the attack by horizontal distance to the target: melee (state 33) when close, else
   shooting (state 28). */
void func_L13_003AEA98(u8 *moby) {
    f32 distance_squared = func_L01_0040E570(moby + 0x10, *(u8 **)(moby + 0x68) + 0x130);

    if (distance_squared < D_L13_001DE6B4 * D_L13_001DE6B4) {
        if (moby[0x43] != 13) {
            func_003C3A10(moby, 13, 0, 3);
        }
        func_L01_004450F0(moby, 33, -1);
    } else {
        if (moby[0x43] != 9) {
            func_003C3A10(moby, 9, 3, 13);
        }
        func_L01_004450F0(moby, 28, -1);
    }
}
/* localdecomp:end func_L13_003AEA98 */
