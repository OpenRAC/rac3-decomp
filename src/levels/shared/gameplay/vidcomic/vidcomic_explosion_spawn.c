#include "common.h"

/* localdecomp:start func_L30_003B3200 */
typedef int u128_3B1528 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B1528;
typedef struct { u8 pad[2]; s16 x2; s32 x4; s32 x8; u8 alpha_c; u8 alpha_d; u8 alpha_e; u8 xF; } V_3B1528;
typedef struct { u8 pad[0x10]; V4_3B1528 pos; u8 pad20[0x10]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x68 - 0x34]; V_3B1528 *x68; } O_3B1528;
extern f32 D_L30_001DEC2C;
extern u8 D_L30_001DEC30;
extern u8 D_L30_001DEC31;
extern u8 D_L30_001DEC32;
extern u8 D_L30_001DEC33;
extern O_3B1528 *func_003C24B0(s32, s32);
extern void func_L01_004450F0(O_3B1528 *, s32, s32);
/* Spawns the explosion effect moby (class 0x1D71) a little below the position (by D_L30_001DEC2C
   in y), with its four starting alphas and the given value in pvars+2. Returns it, or 0. */
O_3B1528 *func_L30_003B3200(V4_3B1528 *position, s32 param) {
    O_3B1528 *moby = func_003C24B0(7537, 16);
    if (moby == 0) {
        return 0;
    } else {
        V_3B1528 *pvars;
        moby->x30 = 255;
        moby->x32 = 255;
        pvars = moby->x68;
        *(u128_3B1528 *)&moby->pos = *(u128_3B1528 *)position;
        moby->pos.y -= D_L30_001DEC2C;
        pvars->alpha_c = D_L30_001DEC30;
        pvars->alpha_d = D_L30_001DEC31;
        pvars->alpha_e = D_L30_001DEC32;
        pvars->xF = D_L30_001DEC33;
        pvars->x2 = param;
        pvars->x4 = 0;
        pvars->x8 = 0;
        func_L01_004450F0(moby, 0, -1);
    }
    return moby;
}
/* localdecomp:end func_L30_003B3200 */
