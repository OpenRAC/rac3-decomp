#include "common.h"

typedef struct {
    u8 pad[4];
    s32 (*f4)(void *);
    s32 (*f8)(void *);
} V_003CDA30;

typedef struct {
    s32 (*f0)(void *);
    u8 pad[4];
    s32 (*f8)(void *);
} V_003CD520;

/* localdecomp:start func_L09_003CD520 */
extern u16 *D_L09_0021CDA0[];
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern u8 *D_L09_001E009C_sda;
extern s32 D_L09_001E00D8_sda;
extern u8 D_001BBC40[][16];
extern s32 func_L01_004561B8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern V_003CD520 *func_L01_0043B568(s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern f32 func_003C3BE8(f32, f32, f32);

/* Update of a hinged hatch that swings open, activates the mobys of a group and swings shut
   again once none that are still active remain in its cuboids. A linked moby is told whether the
   first cuboid is occupied. */
void func_L09_003CD520(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 first_clear;
    u8 all_clear;
    u16 *member;
    u8 *enemy;
    V_003CD520 *methods;
    s32 t;

    switch (moby[0x20]) {
    case 0: {
        s32 t0;
        s32 level;
        u8 *q;
        *(s16 *)(moby + 0x32) = 200;
        moby[0x30] = 200;
        t0 = *(s32 *)(pvars + 4);
        if (t0 != -1) {
            q = D_L09_001E009C_sda + (t0 << 8);
            *(s16 *)(q + 0x32) = 200;
            q[0x30] = 200;
        }
        level = *(s32 *)0x1D545C;
        *(f32 *)(pvars + 0xC) = 0.01f;
        if ((D_001BBC40[level][moby[0xB0]] & 0x80) && *(s32 *)(pvars + 0x1C) != 0) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            *(f32 *)(moby + 0xF0) = -1.5707964f;
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(pvars + 8) = 100;
            func_003A52A0(0, 0, moby);
        }
        if (func_0038CAD0(pvars + 8) != 0) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            *(f32 *)(moby + 0xF0) = func_003C3BE8(0.0f, -1.5707964f, (f32)*(s32 *)(pvars + 8) * *(f32 *)(pvars + 0xC));
        }
        break;
    case 3:
        first_clear = 1;
        all_clear = 1;
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(moby + 0xF0) = 0;
            if (moby[0xBC] == 1) {
                V_003CD520 *wake_methods;
                u8 *woken;
                for (member = D_L09_0021CDA0[*(s32 *)(pvars + 0x10)];
                     (*(s32 *)(pvars + 0x10) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x10) <= D_L09_001E00D8_sda && member != 0 &&
                     ((s16)member[-1] >= 0 || member == D_L09_0021CDA0[*(s32 *)(pvars + 0x10)]);
                     member++) {
                    woken = D_L09_001E009C + ((*member & 0x7FFF) << 8);
                    if (woken == 0) {
                        break;
                    }
                    wake_methods = func_L01_0043B568(*(s16 *)(woken + 0xAA), 5, 0xC);
                    if (wake_methods != 0) {
                        if (wake_methods->f8(woken) != 0) {
                            wake_methods->f0(woken);
                        }
                    }
                }
            }
        }
        if (moby[0xBC] == 1) {
            for (member = D_L09_0021CDA0[*(s32 *)(pvars + 0x10)];
                 (*(s32 *)(pvars + 0x10) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x10) <= D_L09_001E00D8_sda && member != 0 &&
                 ((s16)member[-1] >= 0 || member == D_L09_0021CDA0[*(s32 *)(pvars + 0x10)]);
                 member++) {
                enemy = D_L09_001E009C + ((*member & 0x7FFF) << 8);
                if (enemy == 0) {
                    break;
                }
                methods = func_L01_0043B568(*(s16 *)(enemy + 0xAA), 5, 0xC);
                if (methods != 0) {
                    if (methods->f8(enemy) == 0) {
                        if (func_00382380(enemy + 0x10, *(s32 *)(pvars + 0x14), 0) != 0) {
                            first_clear = 0;
                        }
                    }
                    if (first_clear == 0 ||
                        (*(s16 *)(enemy + 0xAA) != 0x18AD && methods->f8(enemy) == 0 &&
                         func_00382380(enemy + 0x10, *(s32 *)(pvars + 0x18), 0) != 0)) {
                        all_clear = 0;
                    }
                }
            }
        } else {
            first_clear = 0;
            all_clear = 0;
        }
        {
            s32 t2;
            u8 *e2;
            t2 = *(s32 *)(pvars + 4);
            if (t2 != -1) {
                e2 = D_L09_001E009C_sda + (t2 << 8);
                if (*(s16 *)(e2 + 0xAA) == 0x1A77) {
                    *(s32 *)(*(u8 **)(e2 + 0x68) + 0xC) = (u8)(first_clear ^ 1);
                }
            }
        }
        if (all_clear != 0) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            s32 t3;
            u8 *e3;
            *(s32 *)(pvars + 8) = 100;
            t3 = *(s32 *)(pvars + 4);
            if (t3 != -1) {
                e3 = D_L09_001E009C + (t3 << 8);
                if (*(s16 *)(e3 + 0xAA) == 0x1A77) {
                    *(s32 *)(*(u8 **)(e3 + 0x68) + 0xC) = 0;
                }
            }
        }
        if (func_0038CAD0(pvars + 8) != 0) {
            func_L01_004450F0(moby, 1, -1);
        } else {
            *(f32 *)(moby + 0xF0) = func_003C3BE8(-1.5707964f, 0.0f, (f32)*(s32 *)(pvars + 8) * *(f32 *)(pvars + 0xC));
        }
        break;
    }
}
/* localdecomp:end func_L09_003CD520 */
