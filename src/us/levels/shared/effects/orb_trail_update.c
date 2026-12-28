#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_collision_records.h"
#include "structs/effects_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L40_003DA188 */
#include "vu0.h"

extern u8 *orb_direction_owner_us;
__asm__(".extern D_L40_002497C0, 4");
extern void vec_scale_us(void *, void *, f32);
extern s32 orb_trail_flares_update_us(void *, void *);
extern s32 rand_below_mp_us(s32);
extern void orb_trail_emit_sparks_us(void *, void *);
extern s32 timer_tick_short_us(void *);
extern void glow_destroy(struct Moby *);
extern void particle_free_us(struct OrbTrailParticle *);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern struct Particle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
extern void orb_trail_rotate_directions(void);
extern s32 sphere_visible_mp(ViewTestPoint *a0, f32 radius);

/* Per-frame update of a trail orb: four particles (pvar +0x30) fly along cubic curves from their
   start points to a spot just behind the target player (pvar +0x4C). They are freed when their
   timers run out. The orb itself ends when its own timer (pvar +0x40) runs out. */
void orb_trail_update_us(struct Moby *self) {
    vu0_v4 vB;
    vu0_v4 vA;
    vu0_v4 v20;
    vu0_v4 vC;
    vu0_v4 v40;
    struct OrbTrailVars *m;
    u8 *t;
    struct OrbTrailParticle *c;
    struct OrbTrailParticleVars *d;
    u8 **slot;
    struct Particle *p;
    s32 i;
    f32 ratio;
    f32 *src;

    m = self->pvar;
    t = m->target;
    if (t == 0) {
        return;
    }
    if (sphere_visible_mp((ViewTestPoint *)(t + 0xA0), 48.0f) == 0) {
        return;
    }
    if (orb_direction_owner_us == self) {
        orb_trail_rotate_directions();
    }
    if (m->unk_42 != 0) {
        vec_scale_us(&self->position, t + 0x250, -0.75f);
        vec_add_ab(&self->position, t + 0xA0, &self->position);
        self->rotation.w = DEG_TO_RAD(30.0f);
        if (orb_trail_flares_update_us(self, t) != 0 && rand_below_mp_us(5) == 0) {
            orb_trail_emit_sparks_us(self, t);
        }
    }
    if (timer_tick_short_us(&m->timer) != 0) {
        glow_destroy(self);
        return;
    }
    vec_scale_us(&v20, t + 0x250, -0.75f);
    vec_add_ab(&v20, t + 0xA0, &v20);
    slot = (u8 **)m->slot;
    for (i = 3; i >= 0; i--, slot++) {
        c = *slot;
        if (c == 0) {
            continue;
        }
        d = c->unk_20;
        if (timer_tick_short_us(&d->timer) != 0) {
            if (m->unk_42 == 0 && orb_direction_owner_us != 0) {
                m->unk_42 = 1;
            }
            particle_free_us(c);
            *slot = 0;
            continue;
        }
        ratio = 1.0f - (f32)d->timer / (f32)d->unk_1C;
        src = (f32 *)(c->unk_30);
        vA.x = src[0];
        vA.y = src[1];
        vA.z = src[2];
        vA.w = 0.0f;
        vB.x = vA.x - d->unk_04;
        vB.y = vA.y - d->unk_08;
        vB.z = vA.z - d->unk_0C;
        vC.x = v20.x - d->unk_04;
        vC.y = v20.y - d->unk_08;
        vC.z = v20.z - d->unk_0C;
        c->unk_10 = scalar_cubic(vB.x, vA.x, v20.x, vC.x, ratio);
        c->unk_14 = scalar_cubic(vB.y, vA.y, v20.y, vC.y, ratio);
        c->unk_18 = scalar_cubic(vB.z, vA.z, v20.z, vC.z, ratio);
        v40.x = rand_range_signed_mp_us(0.0f, 0.01f) + c->unk_10;
        v40.y = rand_range_signed_mp_us(0.0f, 0.01f) + c->unk_14;
        v40.z = rand_range_signed_mp_us(0.0f, 0.01f) + c->unk_18;
        p = particle_spawn_follow_sparkle(&v40, 0x14, 0, 0);
        if (p != 0) {
            p->color = 0x7F7F4040;
            p->size = 10000.0f;
        }
    }
}
/* localdecomp:end func_L40_003DA188 */
