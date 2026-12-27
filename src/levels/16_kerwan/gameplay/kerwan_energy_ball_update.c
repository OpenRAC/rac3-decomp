#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/kerwan_records.h"


/* declared by functions of L16_003E6C48.c, which this file was cut from */
extern void kerwan_energy_ball_arcs_update(struct Moby *, void *, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L16_003E6D40 */
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern s32 moby_state_entered(void *);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern u8 *moby_moving_collision(u8 *);
extern f32 vec_distance_xy(void *, void *);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void agent_end(struct Moby *);
extern void moby_remove(void *);
extern void draw_callback2_add(void *, void *);
extern void kerwan_energy_ball_draw(void *);

extern u8 *hero_moby[];
extern u8 hero_position[];
extern u8 *coll_hit_moby __attribute__((section(".data")));
extern u8 *sphere_hit_mobys_kerwan[];
extern s32 frame_counter;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 energy_ball_shockwave_damage_flags;
__asm__(".extern D_L16_001DF4DC, 4");
extern f32 energy_ball_shockwave_width;
__asm__(".extern D_L16_001DF4E0, 4");
extern f32 energy_ball_floor_height_offset;
__asm__(".extern D_L16_001DF4E4, 4");
extern f32 energy_ball_shockwave_radius_scale;
__asm__(".extern D_L16_001DF4E8, 4");
extern f32 energy_ball_shockwave_grow_step;
__asm__(".extern D_L16_001DF4EC, 4");
extern s32 energy_ball_trail_count;
__asm__(".extern D_L16_001DF5E0, 4");
extern f32 energy_ball_trail_spread_scale;
__asm__(".extern D_L16_001DF5E4, 4");
extern f32 energy_ball_trail_particle_size;
__asm__(".extern D_L16_001DF5E8, 4");
extern s32 D_L16_001DF5EC;
__asm__(".extern D_L16_001DF5EC, 4");
extern s32 energy_ball_trail_colour;
__asm__(".extern D_L16_001DF5F0, 4");

typedef struct {
    f32 unk_00;
    s32 unk_04;
    s32 shrink_start_frame;
    u8 padC[4];
    u8 *boss_moby;
    f32 damage;
    f32 radius;
    s32 unk_1C;
    vu0_q velocity;
    vu0_q unk_30;
} KerwanEnergyBallVars;

/* A random offset from the ball's center: random yaw and pitch, with a length up to a fraction
   of its size. */
static __inline__ void dir_003E6D40(vu0_v4 *out, KerwanEnergyBallVars *pvars) {
    f32 yaw = rand_angle();
    f32 pitch = rand_angle();
    dir_from_angles(out, rand_range(0.0f, pvars->radius * pvars->unk_00 * energy_ball_trail_spread_scale), yaw, pitch);
}

/* Update of the boss's energy ball: held (state 0), flying until it strikes something or reaches
   the floor height (state 1, with trailing particles and a shrinking size), then an expanding
   shockwave that damages the hero once and fades out (state 2). */
void kerwan_energy_ball_update(struct Moby *ball) {
    struct KerwanEnergyBallVars *pvars;
    u8 *ball_pos;
    struct KerwanEnergyBallRatchet *ratchet;
    vu0_v4 old_pos;
    vu0_v4 pos;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 *pp;
    f32 r1;
    f32 r2;
    f32 floor_z;
    f32 dist;
    f32 max_radius;
    s32 i;
    s32 hit_count;
    s32 j;
    f32 fade;

    ball_pos = &ball->position;
    old_pos = ball->position;
    pvars = ball->pvar;
    switch (ball->state) {
    case 0:
        vec_add_ba(&ball->position, &ball->position, &pvars->unk_20);
        break;
    case 1:
        vec_add_ab(&ball->position, &ball->position, &pvars->unk_20);
        if (coll_sphere_push(ball_pos, 0, ball, pvars->size) != 0 && coll_hit_moby == hero_moby[0]) {
            ball->position.z = ((struct Moby *)pvars->boss_moby)->position.z + 1.618f + energy_ball_floor_height_offset;
            moby_set_state(ball, 2, -1);
        }
        floor_z = ((struct Moby *)pvars->boss_moby)->position.z + 1.618f + energy_ball_floor_height_offset;
        if (ball->position.z <= floor_z) {
            ball->position.z = floor_z;
            moby_set_state(ball, 2, -1);
        }
        for (i = 0; i < energy_ball_trail_count; i++) {
            dir_003E6D40(&pos, pvars);
            vec_add_ba(&pos, &ball->position, &pos);
            pp = &pos;
            qzero(&a);
            a.w = energy_ball_trail_particle_size;
            vec_add_ab(&a, &a, &pvars->delta);
            qzero(&b);
            vec_add_ab(&b, &b, &pvars->delta);
            particle_spawn_three_phase(pp, &a, &b, energy_ball_trail_colour, energy_ball_trail_colour, 1, 0x19,
                              (rand_int(10, 20) * 5 + 2) / 6, D_L16_001DF5EC);
        }
        if (frame_counter >= pvars->shrink_start_frame) {
            approach_float((f32 *)pvars, 0.0f, 0.0099667767f);
        }
        if (pvars->size2 <= 0.0f) {
            moby_remove(ball);
            return;
        }
        break;
    case 2:
        if (moby_state_entered(ball) != 0) {
            qzero(&pvars->unk_20);
            pvars->size2 = pvars->size;
            ball->position.z = ((struct Moby *)pvars->boss_moby)->position.z + 1.618f + energy_ball_floor_height_offset;
            ball->opacity = 0x80;
            class_sound_play(0xB, 0, ball, 0x1A0A);
            kerwan_energy_ball_arcs_update(ball, &pvars->delta, 1);
        }
        max_radius = pvars->size2 * energy_ball_shockwave_radius_scale;
        approach_float(&pvars->size, max_radius, energy_ball_shockwave_grow_step);
        if (pvars->boss_moby != 0) {
            pvars->delta = ((struct Moby *)moby_moving_collision(pvars->boss_moby))->position;
        }
        vec_add_ab(&ball->position, &ball->position, &pvars->delta);
        if (0.0f < pvars->damage) {
            dist = vec_distance_xy(ball_pos, hero_position);
            if (dist < pvars->size && pvars->size - energy_ball_shockwave_width < dist) {
                ratchet = hero_position - 0x80;
                if (ratchet->unk_88 < ball->position.z) {
                    qzero(&pos);
                    qzero(&a);
                    damage_queue_add(ratchet->unk_25C0, pvars->owner, energy_ball_shockwave_damage_flags, &pos, &a, pvars->damage);
                    pvars->damage = 0.0f;
                }
            }
        }
        hit_count = ball_damage(&ball->position, 1, hero_moby[0], 0, pvars->size + 1.5f);
        for (j = 0; j < hit_count; j++) {
            struct Moby *e = sphere_hit_mobys_kerwan[j];
            if (e != 0 && e->oclass == 0x1ADA) {
                agent_end(e);
            }
        }
        if (max_radius * 0.9f < pvars->size) {
            fade = (max_radius - pvars->size) / (max_radius * 0.1f);
            if (1.0f < fade) {
                fade = 1.0f;
            } else if (fade < 0.0f) {
                fade = 0.0f;
            }
            ball->opacity = fade * 128.0f;
        }
        if (ball->opacity == 0) {
            moby_remove(ball);
            return;
        }
        break;
    }
    vec_sub_ba(&pos, &ball->position, &old_pos);
    kerwan_energy_ball_arcs_update(ball, &pos, 0);
    draw_callback2_add(kerwan_energy_ball_draw, ball);
}
/* localdecomp:end func_L16_003E6D40 */
