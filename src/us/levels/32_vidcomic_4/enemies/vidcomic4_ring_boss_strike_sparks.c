#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern u8 *D_L32_0021F918_003A2428[];
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);

/* localdecomp:start func_L32_003A2428 */

extern f32 ring_strike_particle_radius_us;
__asm__(".extern D_L32_001DE8D8, 4");
extern f32 D_L32_001DE8DC_003A2428;
__asm__(".extern D_L32_001DE8DC_003A2428, 4");
extern s32 D_L32_001DE8E0_003A2428;
__asm__(".extern D_L32_001DE8E0_003A2428, 4");
extern f32 rand_angle_us(void);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns sprite particles at the beam's strike point (pvars +0x1C0), scattered over a half disc
   and thrown upwards, faster nearer the middle. */
void vidcomic4_ring_boss_strike_sparks_us(struct Moby *moby) {
    u8 *o = moby->pvar;
    s32 i;
    f32 ang;
    f32 r;
    f32 k;
    s32 n;
    struct Particle *p;
    vu0_v4 v;
    vu0_v4 w;

    for (i = 0; i < D_L32_001DE8E0_003A2428; i++) {
        ang = rand_angle_us();
        r = rand_range_us(0.0f, ring_strike_particle_radius_us);
        qzero(&w);
        k = rand_range_us(D_L32_001DE8DC_003A2428 * 0.5f, D_L32_001DE8DC_003A2428) * NTSC_FRAME_TIME;
        qzero(&v);
        w.z = (ring_strike_particle_radius_us - r) * k;
        v.x = r * fast_cos_us(ang);
        v.y = fabs_asm(r * fast_sin_us(ang) * 0.6f) - 0.2f;
        vec_add_ab(&v, &v, o + 0x1C0);
        n = rand_int_us(10, 30);
        /* BUG: the limits are the wrong way round, so this is always -2. */
        p = particle_spawn_sprite_us(&v, &w, n, 0x804020, rand_int_us(-2, -4), 0x7F, 0, 210000.0f,
                              84000.0f, 0.0f, 0);
        if (p != 0) {
            p->texture = D_L32_0021F918_003A2428[23][0];
        }
    }
}
/* localdecomp:end func_L32_003A2428 */
