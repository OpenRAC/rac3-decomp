#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U-only function (flags of its neighbours: @ps2as) */
/* localdecomp:start func_L07_003E1598 */
extern u8 hover_drone_jet_params[0x30] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DEA00, 8");
extern void moby_joint_matrix_us(void *, void *, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern void particle_spawn_jet(void *, void *, void *, void *, s32);

/* Spawns three jet particles (particle_spawn_jet) from a bone's matrix origin with small random
 * jitter, all moving along the bone's third axis scaled by a random negative length. */
void hover_drone_exhaust_us(u8 *obj, void *bone) {
    vu0_v4 m[4];
    vu0_v4 dir;
    vu0_v4 pos;
    u8 *p;
    f32 r;
    s32 i;

    moby_joint_matrix_us(obj, bone, m);
    r = rand_range_us(0.15f, 12.0f * 0.016666668f);
    vec_scale_us(&dir, &m[2], -r);
    p = hover_drone_jet_params;
    for (i = 2; i >= 0; i--) {
        pos = m[3];
        vec_jitter_us(&pos, 0.025f);
        particle_spawn_jet(obj, &pos, &dir, p, 1);
        p += 0x10;
    }
}
/* localdecomp:end func_L07_003E1598 */
