#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/effects_types.h"
extern vu0_v4 camera_position_l40_us;

/* localdecomp:start func_L40_003D9C70 */
#include "vu0.h"
extern const f32 orb_flare_spin_steps_us[] __attribute__((section(".sdata")));
extern const f32 orb_flare_sizes_us[] __attribute__((section(".sdata")));
extern const f32 orb_flare_heights_us[] __attribute__((section(".sdata")));
extern u8 particle_texture_table_us[];
extern void vec_set_length_us(void *, void *, f32);
extern s32 timer_tick_short_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern struct Particle *particle_spawn_still_mp(void *, s32, u8, s32, s32, s32, s32, f32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ u8 *unk_F8;
} OrbTrailFlaresUpdateTbl;


/*
 * Updates the four flare sprites of a trail orb: ticks their timers (pvar +0x44), spins their
 * angles, fades their color and draws two billboards each. Returns 1 when at least one flare still
 * has 0x31 or more ticks left.
 */
s32 orb_trail_flares_update_us(struct Moby *self, OrbTrailOwner *a1) {
    vu0_v4 v;
    vu0_v4 step;
    OrbTrailFlares *m = self->pvar;
    s32 k;
    s32 result = 0;
    f32 z;
    f32 t;
    f32 size;
    s32 c;
    s32 alpha;
    struct Particle *p;

    vec_sub_ab(&v, &camera_position_l40_us, &self->position);
    vec_set_length_us(&v, &v, -0.3f);
    vec_set_length_us(&step, &v, 0.1f);
    vec_add_ba(&v, &v, &self->position);
    z = v.z;
    for (k = 0; k < 4; k++) {
        OrbTrailFlaresUpdateTbl *tbl = particle_texture_table_us;

        if (timer_tick_short_us(&m->timer[k]) != 0) {
            continue;
        }
        if (m->timer[k] >= 0x31) {
            result = 1;
        }
        m->angle[k] += orb_flare_spin_steps_us[k];
        if (m->angle[k] >= 255.0f) {
            m->angle[k] -= 255.0f;
        } else if (m->angle[k] <= 0.0f) {
            m->angle[k] += 255.0f;
        }
        c = colour_lerp_us(0x407F2020, 0x107F2020, fabs_asm(0.5f - (f32)(0xFF - m->timer[k]) / 255.0f));
        t = 1.0f - (f32)m->timer[k] / 90.0f;
        v.z = z + orb_flare_heights_us[k];
        size = orb_flare_sizes_us[k];
        alpha = c >> 24;
        alpha = (s32)((f32)alpha * (1.0f - t));
        c = (alpha << 24) | (c & 0xFFFFFF);
        p = particle_spawn_still_mp(&v, c, (s32)m->angle[k], 0x35, 0, 2, 1, size * t, a1->vt->get(a1));
        if (p != 0) {
            p->texture = *tbl->unk_F8;
        }
        p = particle_spawn_still_mp(&v, (alpha << 24) | 0xFFFFFF, (s32)m->angle[k], 0x35, 0, 2, 1, size * (t * 0.7f), a1->vt->get(a1));
        if (p != 0) {
            p->texture = *tbl->unk_F8;
        }
        vec_add_ab(&v, &v, &step);
    }
    return result;
}
/* localdecomp:end func_L40_003D9C70 */
