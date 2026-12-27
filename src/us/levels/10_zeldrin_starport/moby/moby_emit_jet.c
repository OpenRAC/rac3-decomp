#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L10_00358BC0 */
__asm__(".extern D_L10_001DD790, 4");
__asm__(".extern D_L10_001DD798, 4");
__asm__(".extern D_L10_001DD79C, 4");
__asm__(".extern D_L10_001DD7A0, 4");
__asm__(".extern D_L10_001DD7A4, 4");
__asm__(".extern D_L10_001DD7A8, 4");
__asm__(".extern D_L10_001DD7AC, 4");
__asm__(".extern D_L10_001DD7B0, 4");
__asm__(".extern D_L10_001DD7B4, 4");
__asm__(".extern D_L10_001DD7B8, 4");
__asm__(".extern D_L10_001DD7BC, 4");
extern s32 vent_jet_sprites_per_frame_us;
extern s32 vent_jet_particle_life_us;
extern s32 vent_jet_streak_life_us;
extern s32 vent_jet_color_us;
extern s32 D_L10_001DD7A4;
extern s32 vent_jet_color_alt_us;
extern f32 vent_jet_start_size_us;
extern f32 vent_jet_end_size_us;
extern f32 vent_jet_spread_us;
extern f32 vent_jet_speed_us;
extern f32 D_L10_001DD7BC;
extern struct ParticleTextureLists particle_texture_lists_zeldrin_us;
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);

/* Emits one frame of a jet from pos along direction, sized and sped by scale: several spinning
   sprites with randomized velocity and, one time in six, a glare streak. The sprites fade out
   over the last 50 frames of the moby's timer (pvars+0). */
void moby_emit_jet_us(struct Moby *m, void *pos, void *c, f32 s) {
    vu0_v4 p;
    vu0_v4 q;
    s32 t;
    u8 a;
    s32 i;
    s32 col;
    s32 life;
    s32 r;
    f32 s0;
    f32 s1;
    struct Particle *e;

    {
        struct BreakableVentVars *tp = m->pvar;
        p = *(vu0_v4 *)pos;
        t = tp->frames_left;
    }
    if (t < 50) {
        a = (s32)((f32)t * 127.0f / 50.0f);
    } else {
        a = 0x7F;
    }
    for (i = 0; i < vent_jet_sprites_per_frame_us; i++) {
        rand_direction_us(&q, vent_jet_spread_us * s * 0.5f, vent_jet_spread_us * s);
        vec_add_ab(&q, &q, c);
        vec_set_length_us(&q, &q, rand_range_us(vent_jet_speed_us * 0.5f * s, vent_jet_speed_us * s) * 0.016666668f);
        if (rand_below_us(4) != 0) {
            col = vent_jet_color_alt_us;
        } else {
            col = vent_jet_color_us;
        }
        col |= a << 24;
        r = rand_int_us(-2, 2);
        s0 = vent_jet_start_size_us * s * 210000.0f;
        s1 = vent_jet_end_size_us * s * 210000.0f;
        e = particle_spawn_spinning_sprite(&p, &q, vent_jet_particle_life_us, r, col, D_L10_001DD7A4, 0, s0, s1,
                              rand_range_us(D_L10_001DD7BC * 0.3f, D_L10_001DD7BC));
        if (e != 0) {
            e->texture = *particle_texture_lists_zeldrin_us.unk_10;
            e->blend = rand_below_us(2) ? 0x48 : 0x44;
        }
    }
    if (rand_below_us(6) == 0) {
        particle_spawn_glare_us(&p, &q, rand_int_us(vent_jet_streak_life_us - 5, vent_jet_streak_life_us), rand_range_us(40.0f, 80.0f) * 0.00027777778f);
    }
}
/* localdecomp:end func_L10_00358BC0 */
