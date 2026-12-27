#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/vidcomic_unnamed_records.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L30_00424D30 */
extern f32 rand_range_signed_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);


/* Spawns n smoke particles flying outwards in an even ring in the x-y plane from pos. radius is
   their outward speed, spread a random addition to it, lo and hi the size range. */
void smoke_ring_spawn_us(void *pos, s32 n, u32 colour, f32 radius, f32 spread, f32 lo, f32 hi) {
    vu0_v4 vel;
    s32 i;
    s32 k;
    f32 ang;
    f32 r;
    f32 tau;
    f32 sc;
    u8 *p;
    struct SmokeRingParticleData *q;

    *(vu0_q *)&vel = 0;
    vel.w = 1.0f;
    for (i = 0; i < n; i++) {
        tau = 6.2831855f;
        ang = (f32)i / (f32)n * tau;
        r = radius * 0.0166666675f + rand_range_signed_us(0.0f, spread * 0.0166666675f);
        vel.x = r * fast_sin_us(ang);
        vel.y = r * fast_cos_us(ang);
        k = rand_int_us(0, 2) - 1;
        sc = 210000.0f;
        p = particle_spawn_smoke_us(pos, 0.1f, 1.0f, 1.0f, rand_range_us(lo, hi) * sc, k, &vel,
                              colour | 0x7F7F7F, 0);
        if (p != 0) {
            q = p + 0x20;
            ((SmokeRingSpawnParticle *)p)->unk_0A = 0x3C;
            q->unk_04 = 2;
            q->colour = colour;
            q->unk_0B = p[0xA];
        }
    }
}
/* localdecomp:end func_L30_00424D30 */
