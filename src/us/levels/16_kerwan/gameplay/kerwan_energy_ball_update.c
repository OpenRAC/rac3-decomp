#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/kerwan_records.h"
extern void kerwan_energy_ball_arcs_update_us(struct Moby *, void *, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L16_003E4E20 */
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 moby_state_entered(void *);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern u8 *moby_moving_collision_us(u8 *);
extern f32 vec_distance_xy_us(void *, void *);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void agent_end(u8 *);
extern void moby_remove_us(void *);
extern void draw_callback2_add(void *, void *);
extern void kerwan_energy_ball_draw(void *);

extern u8 *hero_moby[];
extern u8 hero_position_us[];
extern u8 *D_L16_001E98D8_003E4E20 __attribute__((section(".data")));
extern u8 *D_L16_001ED940_003E4E20[];
extern s32 D_L16_001DFC40_003E4E20;
__asm__(".extern D_L16_001DFC40_003E4E20, 16");
extern s32 energy_ball_shockwave_damage_flags_us;
__asm__(".extern D_L16_001DF51C, 4");
extern f32 energy_ball_shockwave_width_us;
__asm__(".extern D_L16_001DF520, 4");
extern f32 energy_ball_floor_height_offset_us;
__asm__(".extern D_L16_001DF524, 4");
extern f32 energy_ball_shockwave_radius_scale_us;
__asm__(".extern D_L16_001DF528, 4");
extern f32 energy_ball_shockwave_grow_step_us;
__asm__(".extern D_L16_001DF52C, 4");
extern s32 D_L16_001DF620_003E4E20;
__asm__(".extern D_L16_001DF620_003E4E20, 4");
extern f32 D_L16_001DF624_003E4E20;
__asm__(".extern D_L16_001DF624_003E4E20, 4");
extern f32 D_L16_001DF628_003E4E20;
__asm__(".extern D_L16_001DF628_003E4E20, 4");
extern s32 D_L16_001DF62C_003E4E20;
__asm__(".extern D_L16_001DF62C_003E4E20, 4");
extern s32 D_L16_001DF630_003E4E20;
__asm__(".extern D_L16_001DF630_003E4E20, 4");

typedef struct {
    f32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 padC[4];
    u8 *unk_10;
    f32 unk_14;
    f32 radius;
    s32 unk_1C;
    vu0_q unk_20;
    vu0_q unk_30;
} KerwanEnergyBallVars;

/* a random offset vector: length random in [0, size), random yaw and pitch (`dir_from_angles_us`) */
static __inline__ void dir_003E6D40(vu0_v4 *p, KerwanEnergyBallVars *v) {
    f32 r1 = rand_angle_us();
    f32 r2 = rand_angle_us();
    dir_from_angles_us(p, rand_range_us(0.0f, v->radius * v->unk_00 * D_L16_001DF624_003E4E20), r1, r2);
}

/* Update of the boss's energy ball: held (state 0), flying until it strikes something or reaches
   the floor height (state 1, with trailing particles and a shrinking size), then an expanding
   shockwave that damages the hero once and fades out (state 2). */
void kerwan_energy_ball_update_us(struct Moby *m) {
    struct KerwanEnergyBallVars *v;
    u8 *p;
    struct KerwanEnergyBallRatchet *h;
    vu0_v4 old;
    vu0_v4 pos;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 *pp;
    f32 r1;
    f32 r2;
    f32 lim;
    f32 d;
    f32 t;
    s32 i;
    s32 n;
    s32 j;
    f32 f;

    p = &m->position;
    old = m->position;
    v = m->pvar;
    switch (m->state) {
    case 0:
        vec_add_ba(&m->position, &m->position, &v->unk_20);
        break;
    case 1:
        vec_add_ab(&m->position, &m->position, &v->unk_20);
        if (coll_sphere_push(p, 0, m, v->size) != 0 && D_L16_001E98D8_003E4E20 == hero_moby[0]) {
            m->position.z = ((struct Moby *)v->boss_moby)->position.z + 1.618f + energy_ball_floor_height_offset_us;
            moby_set_state(m, 2, -1);
        }
        lim = ((struct Moby *)v->boss_moby)->position.z + 1.618f + energy_ball_floor_height_offset_us;
        if (m->position.z <= lim) {
            m->position.z = lim;
            moby_set_state(m, 2, -1);
        }
        for (i = 0; i < D_L16_001DF620_003E4E20; i++) {
            dir_003E6D40(&pos, v);
            vec_add_ba(&pos, &m->position, &pos);
            pp = &pos;
            qzero(&a);
            a.w = D_L16_001DF628_003E4E20;
            vec_add_ab(&a, &a, &v->delta);
            qzero(&b);
            vec_add_ab(&b, &b, &v->delta);
            particle_spawn_three_phase_us(pp, &a, &b, D_L16_001DF630_003E4E20, D_L16_001DF630_003E4E20, 1, 0x1E,
                              rand_int_us(10, 20), D_L16_001DF62C_003E4E20);
        }
        if (D_L16_001DFC40_003E4E20 >= v->shrink_start_frame) {
            approach_float_us((f32 *)v, 0.0f, 0.008333334f);
        }
        if (v->size2 <= 0.0f) {
            moby_remove_us(m);
            return;
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            qzero(&v->unk_20);
            v->size2 = v->size;
            m->position.z = ((struct Moby *)v->boss_moby)->position.z + 1.618f + energy_ball_floor_height_offset_us;
            m->opacity = 0x80;
            class_sound_play(0xB, 0, m, 0x1A0A);
            kerwan_energy_ball_arcs_update_us(m, &v->delta, 1);
        }
        t = v->size2 * energy_ball_shockwave_radius_scale_us;
        approach_float_us(&v->size, t, energy_ball_shockwave_grow_step_us);
        if (v->boss_moby != 0) {
            v->delta = ((struct Moby *)moby_moving_collision_us(v->boss_moby))->position;
        }
        vec_add_ab(&m->position, &m->position, &v->delta);
        if (0.0f < v->damage) {
            d = vec_distance_xy_us(p, hero_position_us);
            if (d < v->size && v->size - energy_ball_shockwave_width_us < d) {
                h = hero_position_us - 0x80;
                if (h->unk_88 < m->position.z) {
                    qzero(&pos);
                    qzero(&a);
                    damage_queue_add(h->unk_25C0, v->owner, energy_ball_shockwave_damage_flags_us, &pos, &a, v->damage);
                    v->damage = 0.0f;
                }
            }
        }
        n = ball_damage_us(&m->position, 1, hero_moby[0], 0, v->size + 1.5f);
        for (j = 0; j < n; j++) {
            struct Moby *e = D_L16_001ED940_003E4E20[j];
            if (e != 0 && e->oclass == 0x1ADA) {
                agent_end(e);
            }
        }
        if (t * 0.9f < v->size) {
            f = (t - v->size) / (t * 0.1f);
            if (1.0f < f) {
                f = 1.0f;
            } else if (f < 0.0f) {
                f = 0.0f;
            }
            m->opacity = f * 128.0f;
        }
        if (m->opacity == 0) {
            moby_remove_us(m);
            return;
        }
        break;
    }
    vec_sub_ba(&pos, &m->position, &old);
    kerwan_energy_ball_arcs_update_us(m, &pos, 0);
    draw_callback2_add(kerwan_energy_ball_draw, m);
}
/* localdecomp:end func_L16_003E4E20 */
