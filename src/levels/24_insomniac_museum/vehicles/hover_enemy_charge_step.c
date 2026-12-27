#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L24_0035A580 */
#include "vu0.h"


extern void hover_enemy_shift_height(void *, f32);
extern s32 mover_step(void *, void *, void *, f32);
extern void mover_stop_and_fall(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 ball_damage_pushed(void *, void *, s32, s32, f32, f32, f32, s32, s32);
extern s32 moby_damageable(void *);
extern f32 hover_enemy_charge_forward_speed, hover_enemy_charge_rise_speed, hover_enemy_height_offset, hover_enemy_charge_hit_radius, hover_enemy_charge_spin_per_unit;
__asm__(".extern D_L24_001DD5C0, 4");
__asm__(".extern D_L24_001DD5C4, 4");
__asm__(".extern D_L24_001DD5C8, 4");
__asm__(".extern D_L24_001DD5CC, 4");
__asm__(".extern D_L24_001DD5D0, 4");
extern s32 hover_enemy_charge_time;
__asm__(".extern D_L24_001DD64C, 4");
extern u8 *charge_flame_texture_museum[];
extern void *damage_hit_mobys_museum[];

/* Moves the hovering enemy for one frame of its charge: turns its orientation, flies it forward,
   leaves exhaust flames and damages what it touches. Returns 0 when it has run into something
   and the charge should end. */
s32 hover_enemy_charge_step(struct Moby *moby) {
    HoverEnemyChargePvars *pvars;
    vu0_v4 q;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    s32 keep_flying;
    f32 turn_angle;
    f32 size;
    s32 hit_count;
    s32 i;
    struct Particle *flame;

    pvars = moby->pvar;
    keep_flying = 1;
    hover_enemy_shift_height(moby, -pvars->unk_170.z);
    vec_sub_ab(&moby->position, &moby->position, &pvars->unk_170);
    if ((u32)(moby->state - 9) < 2) {
        q = moby->position;
        if (mover_step(pvars->mover, moby, &pvars->target, -1e13f) & 0xA) {
            keep_flying = 0;
        }
        turn_angle = vec_distance_xy(&q, &moby->position) * hover_enemy_charge_spin_per_unit;
        if (pvars->unk_196 >= 9) {
            v = moby->position;
            vec_jitter(&v, 0.2f);
            *(vu0_q *)&t = 0;
            t.z = rand_range(0.25f, 1.0f) * 0.020000001f;
            w = t;
            size = rand_range(0.3f, 1.0f) * 210000.0f;
            flame = particle_spawn_flame(&v, &w, (rand_int(0x23, 0x3C) * 5 + 2) / 6, 0x128090A0, rand_below(2) == 0 ? -1 : 1, 8, 0, size, size, 0, 0.0f);
            if (flame != 0) {
                flame->texture = charge_flame_texture_museum[0][0];
                flame->blend = 0x44;
            }
        }
    } else {
        mover_stop_and_fall(pvars->mover, moby);
        turn_angle = pvars->turn_angle;
    }
    moby->mode_flags |= 0x100;
    quaternion_from_axis_angle(&q, &moby->matrix[1], turn_angle);
    quat_rotate_vec(&moby->matrix[0], &moby->matrix[0], &q);
    quat_rotate_vec(&moby->matrix[2], &moby->matrix[2], &q);
    *(vu0_q *)&w = 0;
    w.x = hover_enemy_charge_forward_speed;
    w.z = hover_enemy_charge_rise_speed;
    w.w = 1.0f;
    v = w;
    vec_rotate_by_matrix(&pvars->unk_170, &v, &moby->matrix[0]);
    pvars->unk_170.z += hover_enemy_height_offset;
    hover_enemy_shift_height(moby, pvars->unk_170.z);
    w = moby->position;
    vec_add_ab(&moby->position, &moby->position, &pvars->unk_170);
    if (moby->state != 9) {
        return keep_flying;
    }
    w.z += hover_enemy_height_offset;
    hit_count = ball_damage_pushed(moby, &w, 0x8010001, 0, hover_enemy_charge_hit_radius, (f32)pvars->push_strength, 1.0f, 1, 0);
    if (pvars->unk_196 < (hover_enemy_charge_time * 5 + 2) / 6 - ((hover_enemy_charge_time >> 2) * 5 + 2) / 6) {
        for (i = 0; i < hit_count; i++) {
            if (moby_damageable(damage_hit_mobys_museum[i]) == 0) {
                keep_flying = 0;
                break;
            }
        }
    }
    return keep_flying;
}
/* localdecomp:end func_L24_0035A580 */
