#include "common.h"

/* declared by functions of L34_0034F718.c, which this file was cut from */
extern u8 D_001A4BE0[];

/* localdecomp:start func_L34_00350710 */
extern f32 D_001A4C60[];
__asm__(".extern D_001A4C60, 16");
extern s32 func_L01_0045BD10(u8 *, f32);

/* Turns the walking enemy toward the side the hero is on (+x or -x) and returns the turn's
   result. */
s32 func_L34_00350710(u8 *moby) {
    s32 result;
    if (D_001A4C60[0] < *(f32 *)(moby + 0x10)) {
        result = func_L01_0045BD10(moby, 3.1415927f);
    } else {
        result = func_L01_0045BD10(moby, 0.0f);
    }
    return result;
}
/* localdecomp:end func_L34_00350710 */

/* localdecomp:start func_L34_00350768 */
#include "vu0.h"
__asm__(".extern D_L34_001DD720, 4");
extern f32 D_L34_001DD720 __attribute__((section(".sdata")));
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038DBA0(f32, f32);
extern u8 *func_L30_00342D98(void *, void *, void *);
extern f32 func_0038D160(f32, f32);

/* Fires a projectile from the enemy's point 0, offset toward the camera and to the side it
   faces, flying along +x or -x. */
void func_L34_00350768(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle_pos[4];
    f32 direction[4] __attribute__((aligned(16)));
    u8 *shot;

    func_003C2F58(moby, 0, muzzle_pos);
    muzzle_pos[1] = *(f32 *)(moby + 0x14);
    if (*(s32 *)(pvars + 0x254) != 0) {
        muzzle_pos[2] += D_L34_001DD720;
    }
    muzzle_pos[1] += 0.4f;
    if (func_0038DBA0(*(f32 *)(moby + 0xF8), 0.0f) < 1.5707964f) {
        muzzle_pos[1] += 0.3f;
    } else {
        muzzle_pos[1] -= 0.3f;
    }
    qzero(direction);
    if (func_0038DBA0(*(f32 *)(moby + 0xF8), 3.1415927f) < 1.5707964f) {
        direction[0] = -1.0f;
    } else {
        direction[0] = 1.0f;
    }
    shot = func_L30_00342D98(moby, muzzle_pos, direction);
    if (shot != 0) {
        *(f32 *)(shot + 0xF8) = func_0038D160(direction[0], direction[1]);
    }
}
/* localdecomp:end func_L34_00350768 */

/* localdecomp:start func_L34_003508A8 */
typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[8];
} E_003508A8;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    E_003508A8 e[1];
} T_003508A8;

typedef struct {
    u8 pad0[0x50];
    f32 health;
    u8 pad54[0xC];
    f32 f60;
    u8 pad64[0x2C];
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    u8 padA4[0x18];
    f32 fBC;
    f32 fC0;
    u8 padC4[0x260 - 0xC4];
    s32 spline_index;
    u8 pad264[8];
    s32 starts_hidden;
} V_003508A8;


extern T_003508A8 *D_L34_0021D840[];
extern void func_L01_004450F0(u8 *, s32, s32);

/* Sets up the armed enemy: health and walker settings, moves it and its spline into the hero's y
   plane, then enters state 1 (hidden, waiting for a trigger) or state 2. */
void func_L34_003508A8(u8 *moby) {
    V_003508A8 *pvars = *(V_003508A8 **)(moby + 0x68);
    u8 *hero = D_001A4BE0;
    s32 i;

    pvars->f90 = 0.5f;
    pvars->f94 = 0.5f;
    pvars->f60 = 0.75f;
    pvars->health = 3.0f;
    pvars->f98 = 0.5f;
    pvars->f9C = 1.0f;
    pvars->fA0 = 0.7853982f;
    pvars->fC0 = 0.34906584f;
    pvars->fBC = 0.00392f;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(f32 *)(moby + 0x14) = *(f32 *)(hero + 0x84);
    if (pvars->spline_index != -1) {
        T_003508A8 *spline = D_L34_0021D840[pvars->spline_index];
        for (i = 0; i < spline->count; i++) {
            spline->e[i].f4 = *(f32 *)(hero + 0x84);
        }
    }
    if (pvars->starts_hidden != 0) {
        *(u16 *)(moby + 0x34) |= 0x41;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004450F0(moby, 1, -1);
    } else {
        func_L01_004450F0(moby, 2, -1);
    }
}
/* localdecomp:end func_L34_003508A8 */
