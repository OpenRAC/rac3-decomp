#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_003B3200 */
typedef int u128_3B1528 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B1528;
typedef struct { u8 pad[2]; s16 x2; s32 x4; s32 x8; u8 alpha_c; u8 alpha_d; u8 alpha_e; u8 xF; } VidcomicExplosionVars;
typedef struct { u8 pad[0x10]; V4_3B1528 pos; u8 pad20[0x10]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x68 - 0x34]; VidcomicExplosionVars *x68; } VidcomicExplosionMoby;
extern f32 vidcomic_explosion_spawn_y_offset;
extern u8 vidcomic_explosion_ring_start_alpha;
extern u8 vidcomic_explosion_glow_start_alpha;
extern u8 vidcomic_explosion_shock_start_alpha;
extern u8 D_L30_001DEC33;
extern VidcomicExplosionMoby *moby_spawn(s32, s32);
extern void moby_set_state(VidcomicExplosionMoby *, s32, s32);
/* Spawns the explosion effect moby (class 0x1D71) a little below the position (by `vidcomic_explosion_spawn_y_offset`
   in y), with its four starting alphas and the given value in pvars+2. Returns it, or 0. */
VidcomicExplosionMoby *vidcomic_explosion_spawn(V4_3B1528 *position, s32 param) {
    VidcomicExplosionMoby *moby = moby_spawn(7537, 16);
    if (moby == 0) {
        return 0;
    } else {
        VidcomicExplosionVars *pvars;
        moby->x30 = 255;
        moby->x32 = 255;
        pvars = moby->x68;
        *(u128_3B1528 *)&moby->pos = *(u128_3B1528 *)position;
        moby->pos.y -= vidcomic_explosion_spawn_y_offset;
        pvars->alpha_c = vidcomic_explosion_ring_start_alpha;
        pvars->alpha_d = vidcomic_explosion_glow_start_alpha;
        pvars->alpha_e = vidcomic_explosion_shock_start_alpha;
        pvars->xF = D_L30_001DEC33;
        pvars->x2 = param;
        pvars->x4 = 0;
        pvars->x8 = 0;
        moby_set_state(moby, 0, -1);
    }
    return moby;
}
/* localdecomp:end func_L30_003B3200 */
