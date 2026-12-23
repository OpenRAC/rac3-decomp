#include "common.h"

/* localdecomp:start func_L39_0052B400 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern void func_003C2F58(s32, s32, void *);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_003C7C38(u8 *);
/* Spawns the swingshot's claw moby (class 6369) for the weapon, at its attach point 0 and with
   its orientation, storing the weapon and f in the pvars. Returns the claw, or 0 when none is
   free. */
u8 *func_L39_0052B400(u8 *weapon, f32 f) {
    u8 *claw;
    u8 *pvars;
    claw = func_003C24B0(6369, 128);
    if (claw != 0) {
        pvars = *(u8 **)(claw + 104);
        *(f32 *)(pvars + 4) = f;
        *(u8 **)pvars = weapon;
        claw[48] = 255;
        *(s16 *)(claw + 50) = 255;
        claw[49] = 1;
        func_L01_0043B9E8(claw, 128, 128, 128);
        func_003C2F58((s32)weapon, 0, claw + 16);
        *(u128_t *)(claw + 192) = *(u128_t *)(weapon + 192);
        *(u128_t *)(claw + 208) = *(u128_t *)(weapon + 208);
        *(u128_t *)(claw + 224) = *(u128_t *)(weapon + 224);
        if (claw[67] != 0) {
            func_003C3A10(claw, 0, 0, 8);
        }
        func_003C7C38(claw);
        claw[32] = 0;
        *(u16 *)(claw + 52) |= 5;
    }
    return claw;
}
/* localdecomp:end func_L39_0052B400 */

/* localdecomp:start func_L39_0052B4E0 */
struct O_0052B4E0;
typedef struct {
    u8 pad0[0x14];
    struct O_0052B4E0 *f14;
    u8 pad18[0xC];
    s32 f24;
} R_0052B4E0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x68 - 0x21];
    R_0052B4E0 *f68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} Q_0052B4E0;
typedef struct {
    Q_0052B4E0 *f0;
} S_0052B4E0;
typedef struct O_0052B4E0 {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x43 - 0x21];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 b60;
    u8 pad61[7];
    S_0052B4E0 *f68;
} O_0052B4E0;
extern void func_003C2880(void *);
extern void func_003C7DD8(void *);

/* Update of the claw: removes it when its weapon (class 0x18DF) is gone or no longer owns it,
   and otherwise switches its animation to follow the weapon's state. */
void func_L39_0052B4E0(O_0052B4E0 *claw) {
    S_0052B4E0 *pvars;

    if (claw != 0) {
        pvars = claw->f68;
        if (pvars != 0) {
            if (pvars->f0 == 0 || pvars->f0->hAA != 0x18DF || pvars->f0->b20 == 0xFE || pvars->f0->b20 == 0xFD ||
                pvars->f0->f68->f14 != claw) {
                func_003C2880(claw);
            } else if (pvars->f0->f68->f24 != 0) {
                switch (claw->b20) {
                case 0:
                    if (claw->b60 & 2) {
                        if (claw->b43 != 1) {
                            func_003C3A10((u8 *)claw, 1, 0, 8);
                        }
                        claw->b20 = 1;
                        claw->f48 = 1.0f;
                    }
                    break;
                case 1:
                    if (pvars->f0->b20 == 2) {
                        if (claw->b43 != 3) {
                            func_003C3A10((u8 *)claw, 3, 0, 8);
                        }
                        claw->b20 = 3;
                        claw->f48 = 1.0f;
                    } else if (pvars->f0->b20 == 8) {
                        if (claw->b43 != 2) {
                            func_003C3A10((u8 *)claw, 2, 0, 8);
                        }
                        claw->b20 = 2;
                        claw->f48 = 1.0f;
                    }
                    break;
                case 2:
                    if (claw->b60 & 2) {
                        func_003C2880(claw);
                        return;
                    }
                    break;
                case 3:
                    if (claw->b60 & 2) {
                        if (claw->b43 != 4) {
                            func_003C3A10((u8 *)claw, 4, 0, 8);
                        }
                        claw->b20 = 4;
                    }
                    break;
                case 4:
                    if (pvars->f0->b20 >= 3 && pvars->f0->b20 <= 5) {
                        if (claw->b43 != 5) {
                            func_003C3A10((u8 *)claw, 5, 0, 8);
                        }
                        claw->b20 = 5;
                    }
                    break;
                case 5:
                    if (claw->b60 & 2) {
                        claw->f48 = 0.0f;
                    }
                    if (pvars->f0->b20 >= 6 && pvars->f0->b20 <= 7) {
                        claw->f48 = 1.0f;
                        if (claw->b43 != 7) {
                            func_003C3A10((u8 *)claw, 7, 0, 8);
                        }
                        claw->b20 = 7;
                    }
                    break;
                case 6:
                    break;
                case 7:
                    if (!(claw->b60 & 2)) {
                        break;
                    }
                default:
                    if (claw->b43 != 1) {
                        func_003C3A10((u8 *)claw, 1, 0, 8);
                    }
                    claw->b20 = 1;
                    break;
                }
                func_003C7DD8(claw);
            }
        }
    }
}
/* localdecomp:end func_L39_0052B4E0 */
