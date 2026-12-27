#include "common.h"
#include "structs/moby.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `breakable_smoke_puffs` in
 * src/levels/23_holostar_studios_clank/gameplay/breakable_update_a.c. Constants changed from PAL
 * to NTSC-U: 0.006 -> 0.005; 0.01 -> 0.00833333; 75 -> 90.
 */
void breakable_smoke_puffs_us(void *, f32, f32, f32);
extern void breakable_smoke_puffs_us(void *, f32, f32, f32);

/* localdecomp:start func_L23_003BD6A0 */
#include "vu0.h"
extern s32 func_00382468(s32);
extern void vec_jitter_us(f32 *v, f32 r);
extern f32 rand_range_us(f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);

/* Spawns 30 smoke puffs around the moby using particle_spawn_smoke_puff, with positions spread by
 * the given radius and height plus random upward drift and random lifetimes. */
void breakable_smoke_puffs_us(void *self, f32 spread, f32 height, f32 base) {
    vu0_v4 pos;
    vu0_v4 vel;
    s32 i;
    s32 r;

    for (i = 0; i < 30; i++) {
        r = func_00382468(30);
        qzero(&pos);
        vec_jitter_us(&pos.x, spread);
        pos.z = rand_range_us(-height, height) + base;
        vec_add_ab(&pos, &((struct Moby *)self)->position, &pos);
        qzero(&vel);
        vec_jitter_us(&vel.x, 0.00500000035f);
        vel.z += rand_range_us(0.0f, 0.00833333377f);
        particle_spawn_smoke_puff(&pos, &vel, 0x70507080, 0, 0x5A, r + 0x1E, r + 0x6E, i < 26);
    }
}
/* localdecomp:end func_L23_003BD6A0 */
