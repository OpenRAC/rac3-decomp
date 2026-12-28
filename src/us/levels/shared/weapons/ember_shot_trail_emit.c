#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
extern void vec_scale_us(void *, void *, f32);
void ember_shot_trail_emit_us(struct Moby *, vu0_v4 *, vu0_v4 *);

/* localdecomp:start func_L40_00417490 */
#include "vu0.h"

extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void gravity_up_at_mp(void *, void *, s32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 mp_rand_us(void);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 particle_texture_table_us[];
extern u8 ranger_debris_pieces_us[1];

#define RANDF(lo, hi) ({ f32 _lo = (lo), _hi = (hi); rand_range_mp_us(_lo, _hi); })
#define JITTER(c, r) ({ f32 _c = (c), _r = (r); rand_range_signed_mp_us(_c, _r); })
#define RANDI(lo, hi) ({ s32 _lo = (lo), _hi = (hi); rand_int_mp_us(_lo, _hi); })

/* Emits the trail of an ember shot: ember particles every 0.1 along the segment from the previous
   to the current position, and 50 flame particles round the shot. @param self the shot moby.
   @param a1 the current position. @param a2 the previous position. */
void ember_shot_trail_emit_us(struct Moby *self, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    u8 *s;
    s32 n;
    s32 i;
    s32 j;
    f32 f;

    v0 = *a1;
    s = self->pvar;
    v10 = *a2;
    f = vec_length_us(s);
    v30 = v10;
    vec_sub_ab(&v40, &v0, &v10);
    n = (s32)(f / 0.1f);
    vec_set_length_us(&v40, &v40, f / (f32)n);
    gravity_up_at_mp(&self->position, &v50, 1);
    i = 0;
    while (i < n) {
        s32 spin;
        s32 k;
        s32 alpha;
        s32 col;
        struct EmberShotTrailEmitParticleTable *d = (struct EmberShotTrailEmitParticleTable *)particle_texture_table_us;
        {
            f32 sf = JITTER(1.0f, 3.0f);
            spin = (s32)sf;
        }
        {
            f32 sp = -(RANDF(0.1f, 0.2f) * NTSC_FRAME_TIME);
            vec_scale_us(&v20, &v50, sp);
        }
        {
            s32 r = RANDI(6, 9);
            k = r;
        }
        {
            s32 flags = mp_rand_us();
            if (flags & 2) {
                alpha = 0x60;
                col = 0xBB7F40;
            } else {
                alpha = 0x7F;
                col = 0xFF4040;
            }
        }
        {
            u8 *p = particle_spawn_ember_us(&v30, &v20, k, alpha, col, spin, 1050.0f, 10000.0f, 1.0f, 0.0f, 0.0f);
            vec_add_ab(&v30, &v30, &v40);
            if (p != 0) {
                p[2] = (((u8 *)d->unk_184))[7];
                p[3] = (alpha == 0x60) ? 0x48 : 0x44;
            }
        }
        i++;
    }
    for (j = 0; j < 50; j++) {
        f32 g;
        s32 k;
        u8 *p;
        struct EmberShotTrailEmitParticleTable *d = (struct EmberShotTrailEmitParticleTable *)particle_texture_table_us;
        vu0_v4 *q = &v60;
        vec3_lerp_us(q, s + 0x10, &self->position, RANDF(0.0f, 1.0f));
        k = rand_below_mp_us(0xFF);
        g = RANDF(0.2f, 0.35f);
        v60.x += JITTER(0.0f, 0.02f);
        v60.y += JITTER(0.0f, 0.02f);
        v60.z += JITTER(0.0f, 0.02f);
        p = particle_spawn_flame(q, ranger_debris_pieces_us, 9, 0xFF1010, k, 0x30, 0, g * 210000.0f, g * 0.2f * 210000.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = *(u8 *)d->unk_16C;
        }
        g *= 0.5f;
        p = particle_spawn_flame(&v60, ranger_debris_pieces_us, 9, 0x808080, k, 0x30, 0, g * 210000.0f, g * 0.2f * 210000.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = *(u8 *)d->unk_16C;
        }
    }
}
/* localdecomp:end func_L40_00417490 */
