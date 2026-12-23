#include "common.h"

/* localdecomp:start func_L48_003E05D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3E05D0;
typedef struct { f32 x, y; } F2_3E05D0;
typedef struct { u8 p0[0x14]; s32 f14; f32 f18; u8 p1C[0x30]; s32 f4C; u8 p50[0x10]; V4_3E05D0 v60; } S_3E05D0;
typedef struct { u8 p0[0x30]; u8 b30; } O_3E05D0;
extern s32 D_L48_002412DC;
extern s32 *D_L48_00241120;
extern F2_3E05D0 D_L48_00249310[1];
extern V4_3E05D0 D_L48_00249B40;
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_L02_00327960(void *, void *);

/* water_plane_init_sewers: first-frame set-up of the sewers' water plane: state 1, draw distance 0xFF, doubles the layer count (pVar +0x14, capped at 4; 1 in level 0x30 with 3 or more players), limits the tile size to 32, gives each layer a random scroll offset,
 * clears +0x4C and remembers the camera position (+0x60).
 * @param moby the plane
 * @param vars its var block */
void func_L48_003E05D0(O_3E05D0 *moby, S_3E05D0 *vars) {
    s32 i;
    func_L01_004450F0(moby, 1, -1);
    moby->b30 = 0xFF;
    vars->f14 = vars->f14 << 1;
    if (D_L48_002412DC == 0x30) {
        if (D_L48_00241120[0] >= 3) vars->f14 = 1;
    }
    if (vars->f14 > 4) vars->f14 = 4;
    else if (vars->f14 < 0) vars->f14 = 0;
    if (32.0f < vars->f18) vars->f18 = 32.0f;
    for (i = 0; i < vars->f14; i++) {
        D_L48_00249310[i].x = func_L39_005B4410(0.0f, 1.0f);
        D_L48_00249310[i].y = func_L39_005B4410(0.0f, 1.0f);
    }
    vars->f4C = 0;
    func_L02_00327960(moby, vars);
    vars->v60 = D_L48_00249B40;
}
/* localdecomp:end func_L48_003E05D0 */
