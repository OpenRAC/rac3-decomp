#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3E40A0;

/* localdecomp:start func_L12_003E5CA8 */
typedef struct {
    u8 pad[0x100];
} S_003E5CA8;

typedef struct {
    u8 pad00[0x54];
    s32 i54;
    s32 i58;
    f32 f5C;
    u8 b60;
    u8 b61;
    u8 b62;
} V_003E5CA8;

extern s32 func_L12_003E5F28_003E5CA8(u8 *, void *);
extern void func_L12_003E6160(u8 *m, s32 b);
extern void func_L12_003E61E0(void *);
extern s32 func_L01_00456250(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404A10(void *, void *);
extern void func_003C7C38(void *);
extern struct Obj_003E6790 *D_L12_001DFD1C;
__asm__(".extern D_L12_001DFD1C, 16");
extern S_003E5CA8 *D_L12_001DFD1C_003E5CA8;
__asm__(".extern D_L12_001DFD1C_003E5CA8, 4");
extern f32 D_L12_001DF2E0;
__asm__(".extern D_L12_001DF2E0, 4");
extern f32 D_L12_001DF2E4;
__asm__(".extern D_L12_001DF2E4, 4");
extern f32 D_L12_001DF2E8;
__asm__(".extern D_L12_001DF2E8, 4");
extern f32 D_L12_001DF2EC;
__asm__(".extern D_L12_001DF2EC, 4");

/* Update of the shield (class 0x1E6F). It grows when switched on, stays up until its off switch
   says otherwise, then shrinks; it is solid only while large enough. */
void func_L12_003E5CA8(u8 *moby) {
    V_003E5CA8 *pvars = *(V_003E5CA8 **)(moby + 0x68);

    if (moby[0x20] == 0) {
        if (func_L12_003E5F28_003E5CA8(moby, pvars) == 0) {
            return;
        }
    }
    switch (moby[0x20]) {
    /* State 1: off. 2: growing. 3: shrinking. 4: fully on. */
    case 1:
        if (func_L01_00456250((S_003E5CA8 *)D_L12_001DFD1C + pvars->i54)) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        pvars->f5C += D_L12_001DF2E0 * 0.020000001f;
        if (1.0f <= pvars->f5C) {
            pvars->f5C = 1.0f;
            func_L01_004450F0(moby, 4, -1);
        }
        if (pvars->f5C > D_L12_001DF2E8) {
            pvars->b60 = 1;
            if (pvars->b62 == 0) {
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
        func_L01_00404A10(func_L12_003E61E0, moby);
        break;
    case 3:
        pvars->f5C -= D_L12_001DF2E4 * 0.020000001f;
        if (pvars->f5C <= 0.0f) {
            pvars->f5C = 0.0f;
            func_L01_004450F0(moby, 1, -1);
            if (pvars->b61 == 0) {
                func_L12_003E6160(moby, 1);
                return;
            }
        }
        if (pvars->f5C < D_L12_001DF2EC) {
            pvars->b60 = 0;
            if (pvars->b62 == 0) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        if (moby[0x20] != 1) {
            func_L01_00404A10(func_L12_003E61E0, moby);
        }
        break;
    case 4:
        if (pvars->i58 != -1) {
            if (pvars->i54 == pvars->i58) {
                if (!func_L01_00456250(D_L12_001DFD1C_003E5CA8 + pvars->i58)) {
                    func_L01_004450F0(moby, 3, -1);
                }
            } else {
                if (func_L01_00456250(D_L12_001DFD1C_003E5CA8 + pvars->i58)) {
                    func_L01_004450F0(moby, 3, -1);
                }
            }
        }
        func_L01_00404A10(func_L12_003E61E0, moby);
        break;
    }
    if (pvars->b60) {
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        func_003C7C38(moby);
        *(s32 *)(moby + 0x98) = 0;
    }
}
/* localdecomp:end func_L12_003E5CA8 */

/* localdecomp:start func_L12_003E5F28 */
extern S_3E40A0 *func_L01_0043B548(s32, s32);
extern void func_003C7C38(void *);
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);

typedef struct {
    u8 pad00[0x30];
    s32 count;
    u8 pad34[0x40 - 0x34];
    f32 x;
    f32 y;
    f32 z;
    f32 max;
    u8 pad50[0x54 - 0x50];
    s32 i54;
    u8 pad58[0x5C - 0x58];
    f32 f5C;
    u8 b60;
    u8 pad61;
    u8 b62;
} S_003E5F28;

/* Sets up a shield: applies its three-axis scale to the moby and its matrix, then starts it off
   if it has a switch moby, else fully on. Returns 0 if class 0x19E1's routine takes the moby
   over instead. */
s32 func_L12_003E5F28(u8 *moby, S_003E5F28 *pvars) {
    f32 max_scale;

    if (pvars->count > 0) {
        S_3E40A0 *handlers = func_L01_0043B548(6625, 108);
        pvars->count = -1;
        handlers->f0(moby);
        return 0;
    }
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    if (pvars->x == 0.0f) {
        pvars->x = 1.0f;
    }
    if (pvars->y == 0.0f) {
        pvars->y = 1.0f;
    }
    if (pvars->z == 0.0f) {
        pvars->z = 1.0f;
    }
    max_scale = ((pvars->x > pvars->y ? pvars->x : pvars->y) > pvars->z) ? (pvars->x > pvars->y ? pvars->x : pvars->y) : pvars->z;
    pvars->max = max_scale;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * max_scale;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    func_003C7C38(moby);
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) |= 0x144;
    func_0038D308(moby + 0xC0, moby + 0xF0);
    func_0038CE20(moby + 0xC0, moby + 0xC0, pvars->x / pvars->max);
    func_0038CE20(moby + 0xD0, moby + 0xD0, pvars->y / pvars->max);
    func_0038CE20(moby + 0xE0, moby + 0xE0, pvars->z / pvars->max);
    if (pvars->i54 != -1) {
        pvars->b60 = 0;
        pvars->f5C = 0;
        func_L01_004450F0(moby, 1, -1);
    } else {
        pvars->b60 = 1;
        if (pvars->b62 == 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        pvars->f5C = 1.0f;
        func_L01_004450F0(moby, 4, -1);
    }
    return 1;
}
/* localdecomp:end func_L12_003E5F28 */
