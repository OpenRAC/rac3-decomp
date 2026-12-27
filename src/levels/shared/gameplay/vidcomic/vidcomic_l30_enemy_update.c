#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_l30_enemy_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L30_003A1AF8 */
#include "vu0.h"
__asm__(".extern D_L30_001DE8FC, 4");
extern s32 vidcomic_counted_enemy_count;
__asm__(".extern D_L30_001DE994, 4");
extern f32 vidcomic_enemy_fall_gravity;
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern s32 moby_state_entered(void *);
extern void vidcomic_enemy_roll_update_003A1AF8(void *);
extern void vidcomic_enemy_explode_effects(void *);
extern void vidcomic_enemy_debris_spawn(void *);
extern void vidcomic_enemy_fly_update_003A1AF8(void *);
extern void vidcomic_enemy_charge_update_003A1AF8(void *);
extern void vidcomic_enemy_wait_update(void *);
extern void vidcomic_enemy_set_state(void *, s32);
extern void vidcomic_enemy_knocked_update(void *);
extern void vidcomic_enemy_post_update_003A1AF8(void *);
typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x20 - 0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 centre;
    /* 0x40 */ u8 unk_40[0x54 - 0x40];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[0x6C - 0x58];
    /* 0x6C */ f32 radius;
} VidcomicEnemyUpdateVars;

/* Update of a vid-comic enemy (classes 0x1946 and 0x1C1A): places the moby one radius from its
   collision center along its tilt, runs the handler for its state, then handles hits and the
   hero. State 0x42 is death, with the explosion or debris for its class. */
void vidcomic_l30_enemy_update(struct Moby *moby) {
    VidcomicEnemyUpdateVars *pvars = moby->pvar;
    vu0_v4 offset;
    vu0_v4 drag;

    offset.x = fast_cos(angle_add(-moby->rotation.y, -1.5707964f)) * pvars->radius;
    offset.z = fast_sin(angle_add(-moby->rotation.y, -1.5707964f)) * pvars->radius;
    offset.y = 0.0f;
    vec_add_ba(&moby->position, &offset, &pvars->centre);
    switch (moby->state) {
    case 1:
        vidcomic_enemy_roll_update_003A1AF8(moby);
        break;
    case 0x42:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_54 & 1) {
                vidcomic_counted_enemy_count--;
            }
            moby_play_sound(1, 0, moby);
            moby_play_sound(3, 0, moby);
        }
        if (moby != 0) {
            if (moby->oclass == 0x1946) {
                vidcomic_enemy_explode_effects(moby);
            }
            if (moby->oclass == 0x1C1A) {
                vidcomic_enemy_debris_spawn(moby);
            }
        }
        moby_remove(moby);
        return;
    case 2:
        vidcomic_enemy_fly_update_003A1AF8(moby);
        break;
    case 3:
        vidcomic_enemy_charge_update_003A1AF8(moby);
        break;
    case 0:
    case 4:
        vidcomic_enemy_wait_update(moby);
        break;
    case 5:
        if (moby->anim_flags & 2) {
            vidcomic_enemy_set_state(moby, 1);
        }
        break;
    case 6:
        vidcomic_enemy_knocked_update(moby);
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            vec_set_length(&drag, &pvars->unk_20, -vidcomic_enemy_fall_gravity);
            vec_add_ab(&pvars->unk_00, &pvars->unk_00, &drag);
        }
        if (moby->anim_flags & 2) {
            vidcomic_enemy_set_state(moby, 2);
        }
        break;
    }
    vidcomic_enemy_post_update_003A1AF8(moby);
}
/* localdecomp:end func_L30_003A1AF8 */

/* localdecomp:start func_L30_003A1D08 */
#include "vu0.h"
typedef struct {
    GatlingVec4 velocity;
    GatlingVec4 target;
    GatlingVec4 unk_20;
    GatlingVec4 centre;
    f32 angle_x;
    f32 angle2_x;
    u8 pad48[0x4C - 0x48];
    s32 point_index;
    s32 unk_50;
    u8 pad54[0x5C - 0x54];
    f32 unk_5C;
    u8 pad60[0x64 - 0x60];
    s32 unk_64;
    u8 pad68[0x6C - 0x68];
    f32 radius;
    u8 pad70[0x74 - 0x70];
    f32 unk_74;
    u8 pad78[0x80 - 0x78];
    f32 path_x[32];
    f32 path_z[32];
} VidcomicEnemyCrawlVars;
extern struct Hero hero;
extern s32 frame_counter_003A1D08;
extern s32 vidcomic_enemy_path_search_mask_003A1D08;
__asm__(".extern D_L30_001DE93C_003A1D08, 4");
extern s32 vidcomic_enemy_path_lookahead_003A1D08;
__asm__(".extern D_L30_001DE8EC_003A1D08, 4");
extern f32 D_L30_001DE8F0_003A1D08;
__asm__(".extern D_L30_001DE8F0_003A1D08, 4");
extern f32 D_L30_001DE930_003A1D08;
__asm__(".extern D_L30_001DE930_003A1D08, 4");
extern f32 D_L30_001DE8BC_003A1D08;
__asm__(".extern D_L30_001DE8BC_003A1D08, 4");
extern f32 D_L30_001DE8B0_003A1D08;
__asm__(".extern D_L30_001DE8B0_003A1D08, 4");
extern f32 D_L30_001DE988_003A1D08;
__asm__(".extern D_L30_001DE988_003A1D08, 4");
extern f32 vidcomic_enemy_tilt_accel_003A1D08;
__asm__(".extern D_L30_001DE958_003A1D08, 4");
extern f32 vidcomic_enemy_tilt_decel_003A1D08;
__asm__(".extern D_L30_001DE95C_003A1D08, 4");
extern f32 vidcomic_enemy_tilt_max_speed_003A1D08;
__asm__(".extern D_L30_001DE964_003A1D08, 4");
extern f32 vidcomic_enemy_yaw_facing_plus_x_003A1D08;
__asm__(".extern D_L30_001DE8A8_003A1D08, 4");
extern f32 vidcomic_enemy_yaw_facing_minus_x_003A1D08;
__asm__(".extern D_L30_001DE8A4_003A1D08, 4");
extern u8 sphere_move_side_hit;
extern GatlingVec4 sphere_move_side_contact __attribute__((section(".sdata")));
extern GatlingVec4 crawler_coll_hit_point_003A1D08;
extern s32 moby_state_entered_003A1D08(void *);
extern void vidcomic_path_nearest_point_003A1D08(void *, s32 *, f32 *, s32, s32);
extern void vec_split_along_003A1D08(void *, void *, void *, void *);
extern s32 sphere_move_collide_003A1D08(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern s32 coll_sphere_push_003A1D08(void *, s32, u8 *, f32);
extern void vidcomic_enemy_set_state_003A1D08(void *, s32);
extern s32 timer_tick(void *);
extern f32 vec_angle_xz_003A1D08(void *);
extern f32 angle_approach_003A1D08(void *, f32, void *, f32, f32, f32, s32);
extern void vec3_cross(void *, void *, void *);
/* State 1 of the vid-comic enemy: every few frames picks the path point ahead of it as the
   target, accelerates across its surface normal towards it, moves as a colliding sphere, bounces
   off walls and tilts to follow its motion. */
void vidcomic_enemy_roll_update(struct Moby *moby) {
    VidcomicEnemyCrawlVars *pvars = moby->pvar;
    s32 entered = 0;
    s32 point_index;
    f32 point_distance = 9999.0f;
    s32 target_point;
    s32 ahead;
    s32 collided;
    f32 f;
    GatlingVec4 to_target;
    GatlingVec4 along;
    GatlingVec4 across;
    GatlingVec4 step;
    GatlingVec4 push;
    GatlingVec4 gravity;
    GatlingVec4 cross;

    if (moby_state_entered_003A1D08(moby)) {
        qzero(pvars);
        entered = 1;
        pvars->unk_50 = pvars->unk_64;
    }
    /* Spread the path search over frames: each moby takes its turn by address. */
    if ((frame_counter_003A1D08 & vidcomic_enemy_path_search_mask_003A1D08) == (((s32)moby >> 8) & vidcomic_enemy_path_search_mask_003A1D08) || entered) {
        vidcomic_path_nearest_point_003A1D08(moby, &point_index, &point_distance, 1, 1);
        if (point_index != -1 && pvars->point_index <= point_index) {
            pvars->point_index = point_index;
        }
        ahead = pvars->point_index + vidcomic_enemy_path_lookahead_003A1D08;
        target_point = 31;
        if (ahead <= 31) {
            target_point = ahead;
        }
        pvars->target.f[0] = pvars->path_x[target_point];
        pvars->target.f[1] = hero.pos.y;
        pvars->target.f[2] = pvars->path_z[target_point];
    }
    vec_sub_ab(&to_target, &pvars->target, &pvars->centre);
    vec_split_along_003A1D08(&to_target, &pvars->unk_20, &along, &across);
    vec_set_length(&step, &across, pvars->unk_5C);
    vec_add_ab(&pvars->velocity, &pvars->velocity, &step);
    vec_set_length(&gravity, &pvars->unk_20, D_L30_001DE8F0_003A1D08);
    collided = sphere_move_collide_003A1D08(moby, &pvars->centre, pvars, &gravity, pvars->radius, 0.0f, 0.0f, pvars->unk_74, D_L30_001DE930_003A1D08, 0.0f, 1, 1, 1, 0);
    if (sphere_move_side_hit != 0) {
        vec_sub_ba(&pvars->unk_20, &sphere_move_side_contact, &pvars->centre);
        vec_set_length(&push, &pvars->unk_20, -pvars->radius);
        vec_add_ab(&pvars->centre, &sphere_move_side_contact, &push);
        vec_set_length(&pvars->unk_20, &pvars->unk_20, 1.0f);
        qzero(pvars);
    } else if (collided == 0) {
        if (coll_sphere_push_003A1D08(&pvars->centre, 2, 0, pvars->radius + vec_length(pvars) + D_L30_001DE8BC_003A1D08)) {
            vec_sub_ba(&pvars->unk_20, &crawler_coll_hit_point_003A1D08, &pvars->centre);
            vec_set_length(&push, &pvars->unk_20, -pvars->radius);
            vec_add_ab(&pvars->centre, &crawler_coll_hit_point_003A1D08, &push);
            vec_set_length(&pvars->unk_20, &pvars->unk_20, 1.0f);
            vec_split_along_003A1D08(pvars, &pvars->unk_20, &along, &across);
            pvars->velocity.q = across.q;
        } else {
            vidcomic_enemy_set_state_003A1D08(moby, 2);
        }
    }
    moby->anim_speed = D_L30_001DE8B0_003A1D08 * vec_length(pvars) / D_L30_001DE988_003A1D08;
    if (timer_tick(&pvars->unk_50)) {
        vidcomic_enemy_set_state_003A1D08(moby, 7);
    }
    if (vec_length(&pvars->unk_20) > 0.0f) {
        f = vec_angle_xz_003A1D08(&pvars->unk_20);
        f = angle_add(f, 1.5707964f);
        angle_approach_003A1D08(&moby->rotation.y, f, &pvars->angle_x, vidcomic_enemy_tilt_accel_003A1D08, vidcomic_enemy_tilt_decel_003A1D08, vidcomic_enemy_tilt_max_speed_003A1D08, 0);
        vec3_cross(&cross, pvars, &pvars->unk_20);
        if (cross.f[1] < 0.0f) {
            f = vidcomic_enemy_yaw_facing_plus_x_003A1D08;
        } else {
            f = vidcomic_enemy_yaw_facing_minus_x_003A1D08;
        }
        angle_approach_003A1D08(&moby->rotation.z, f, &pvars->angle2_x, vidcomic_enemy_tilt_accel_003A1D08, vidcomic_enemy_tilt_decel_003A1D08, vidcomic_enemy_tilt_max_speed_003A1D08, 0);
    }
}
/* localdecomp:end func_L30_003A1D08 */

/* localdecomp:start func_L30_003A20D0 */
#include "vu0.h"
typedef struct {
    u8 pad[0x20];
    GatlingVec4 axis;
    GatlingVec4 centre;
    u8 pad40[0x4C - 0x40];
    s32 point_index;
    u8 pad50[0x80 - 0x50];
    f32 path_x[32];
    f32 path_z[32];
    s32 same_point_frames;
} VidcomicEnemyPathVars;
extern s32 vidcomic_enemy_path_stuck_ticks;
__asm__(".extern D_L30_001DE9F4, 4");
extern s32 vidcomic_enemy_path_lookahead;
__asm__(".extern D_L30_001DE8EC, 4");
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec3_dot(void *, void *);
/* Finds the point of the moby's 32-point path (x and z) nearest to it, searching all points or a
   window from the last one; with mode non-zero it only considers points ahead of its heading and
   compares the sideways distance. Writes the index (-1 if none) and distance, and counts how
   long the result has stayed the same. */
void vidcomic_path_nearest_point(struct Moby *moby, s32 *out_index, f32 *out_distance, s32 search_all, s32 mode) {
    VidcomicEnemyPathVars *pvars = moby->pvar;
    s32 i;
    s32 start;
    s32 end;

    *out_index = -1;
    *out_distance = 9999.0f;
    if (search_all) {
        start = 0;
        end = 32;
    } else {
        start = pvars->point_index;
        if (pvars->same_point_frames > vidcomic_enemy_path_stuck_ticks) {
            start++;
        }
        end = start + vidcomic_enemy_path_lookahead;
        if (start >= 32) {
            start = 31;
        }
        if (end >= 32) {
            end = 31;
        }
    }
    if (mode == 0) {
        for (i = start; i <= end; i++) {
            f32 dx = pvars->centre.f[0] - pvars->path_x[i];
            f32 dz = pvars->centre.f[2] - pvars->path_z[i];
            f32 d = dx * dx + dz * dz;
            if (d < *out_distance) {
                *out_index = i;
                *out_distance = d;
            }
        }
    } else {
        for (i = start; i <= end; i++) {
            GatlingVec4 to_point __attribute__((aligned(16)));
            GatlingVec4 along;
            GatlingVec4 across;
            qzero(&to_point);
            to_point.f[0] = pvars->path_x[i];
            to_point.f[2] = pvars->path_z[i];
            vec_sub_ab(&to_point, &to_point, &pvars->centre);
            vec_split_along(&to_point, &pvars->axis, &along, &across);
            if (vec3_dot(&pvars->axis, &along) < 0.0f) {
                if (vec_length(&across) < *out_distance) {
                    *out_distance = vec_length(&across);
                    *out_index = i;
                }
            }
        }
    }
    if (pvars->point_index == *out_index) {
        pvars->same_point_frames++;
    } else {
        pvars->same_point_frames = 0;
    }
}
/* localdecomp:end func_L30_003A20D0 */

/* localdecomp:start func_L30_003A22F0 */
#include "vu0.h"
typedef struct {
    GatlingVec4 velocity;
    GatlingVec4 target;
    GatlingVec4 unk_20;
    GatlingVec4 centre;
    f32 goal_x;
    f32 goal2_x;
    s32 unk_48;
    s32 point_index;
    s32 frame;
    u8 pad54[0x60 - 0x54];
    f32 acceleration;
    u8 pad64[0x68 - 0x64];
    s32 unk_68;
    f32 radius;
    u8 pad70[0x78 - 0x70];
    f32 unk_78;
    u8 pad7C[0x80 - 0x7C];
    f32 path_x[32];
    f32 path_z[32];
} VidcomicEnemyFlyVars;
extern u8 vidcomic_enemy_glow_enabled;
__asm__(".extern D_L30_001DE910, 1");
extern s32 vidcomic_enemy_path_search_mask;
__asm__(".extern D_L30_001DE93C, 4");
__asm__(".extern D_L30_001DE8EC, 4");
extern s32 vidcomic_enemy_fly_pulse_period;
__asm__(".extern D_L30_001DE998, 4");
extern f32 vidcomic_enemy_fly_pulse_amount;
__asm__(".extern D_L30_001DE99C, 4");
extern f32 vidcomic_enemy_fly_attach_radius;
__asm__(".extern D_L30_001DE904, 4");
extern f32 D_L30_001DE930;
__asm__(".extern D_L30_001DE930, 4");
extern f32 vidcomic_enemy_tilt_accel;
__asm__(".extern D_L30_001DE958, 4");
extern f32 vidcomic_enemy_tilt_decel;
__asm__(".extern D_L30_001DE95C, 4");
extern f32 vidcomic_enemy_tilt_max_speed;
__asm__(".extern D_L30_001DE964, 4");
extern f32 vidcomic_enemy_yaw_facing_minus_x;
__asm__(".extern D_L30_001DE8A4, 4");
extern f32 vidcomic_enemy_yaw_facing_plus_x;
__asm__(".extern D_L30_001DE8A8, 4");
extern f32 vidcomic_enemy_fly_anim_rate;
__asm__(".extern D_L30_001DE8D8, 4");
extern f32 vidcomic_enemy_fly_anim_ref_speed;
__asm__(".extern D_L30_001DE990, 4");
extern s32 frame_counter;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern GatlingVec4 crawler_coll_hit_point;
extern void vidcomic_enemy_glow_spawn(void *);
extern void vidcomic_path_nearest_point(struct Moby *, s32 *, f32 *, s32, s32);
extern f32 angle_wrap_front(f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
/* State 2 of the vid-comic enemy: flies towards a path point ahead with a speed that pulses over
   `vidcomic_enemy_fly_pulse_period` frames, and after a delay, if it touches the world, turns to state 3 heading
   for the contact point. */
void vidcomic_enemy_fly_update(struct Moby *moby) {
    VidcomicEnemyFlyVars *pvars = moby->pvar;
    s32 entered = 0;
    s32 point_index;
    f32 point_distance;
    s32 target_point;
    s32 frame;
    s32 ahead;
    f32 pulse;
    GatlingVec4 to_target __attribute__((aligned(16)));

    if (vidcomic_enemy_glow_enabled) {
        vidcomic_enemy_glow_spawn(moby);
    }
    if (moby_state_entered(moby)) {
        qzero(&pvars->unk_20);
        pvars->frame = 0;
        entered = 1;
        pvars->unk_20.f[2] = -1.0f;
        pvars->goal2_x = 0;
    }
    if ((frame_counter & vidcomic_enemy_path_search_mask) == (((s32)moby >> 8) & vidcomic_enemy_path_search_mask) || entered) {
        vidcomic_path_nearest_point(moby, &point_index, &point_distance, entered, 0);
        if (point_index != -1) {
            pvars->point_index = point_index;
        }
        ahead = pvars->point_index + vidcomic_enemy_path_lookahead;
        target_point = 31;
        if (ahead <= 31) {
            target_point = ahead;
        }
        pvars->target.f[0] = pvars->path_x[target_point];
        pvars->target.f[1] = hero.pos.y;
        pvars->target.f[2] = pvars->path_z[target_point];
    }
    frame = pvars->frame + 1;
    pvars->frame = frame;
    pulse = angle_wrap_front((f32)(frame % vidcomic_enemy_fly_pulse_period) / (f32)vidcomic_enemy_fly_pulse_period * 3.1415927f);
    vec_sub_ba(&to_target, &pvars->target, &pvars->centre);
    pulse = fast_sin(pulse);
    vec_set_length(&to_target, &to_target, pvars->acceleration * (vidcomic_enemy_fly_pulse_amount * pulse + 1.0f));
    vec_add_ba(&pvars->velocity, &pvars->velocity, &to_target);
    sphere_move_collide(moby, &pvars->centre, pvars, zero_vector, pvars->radius, 0.0f, pvars->unk_78, pvars->unk_78, D_L30_001DE930, 0.0f, 1, 0, 0, 1);
    angle_approach(&moby->rotation.y, 0.0f, &pvars->goal_x, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
    angle_approach(&moby->rotation.z, pvars->velocity.f[0] > 0.0f ? vidcomic_enemy_yaw_facing_plus_x : vidcomic_enemy_yaw_facing_minus_x, &pvars->goal2_x, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
    if (moby->oclass != 0x1C1A && pvars->frame > pvars->unk_68
        && (frame_counter & vidcomic_enemy_path_search_mask) == (((s32)moby >> 8) & vidcomic_enemy_path_search_mask)
        && coll_sphere_push(&pvars->centre, 2, 0, vidcomic_enemy_fly_attach_radius)) {
        pvars->target.q = crawler_coll_hit_point.q;
        vec_sub_ab(&pvars->unk_20, &pvars->target, &pvars->centre);
        vec_set_length(&pvars->unk_20, &pvars->unk_20, 1.0f);
        vidcomic_enemy_set_state(moby, 3);
        return;
    }
    moby->anim_speed = vidcomic_enemy_fly_anim_rate * vec_length(pvars) / vidcomic_enemy_fly_anim_ref_speed;
}
/* localdecomp:end func_L30_003A22F0 */

/* localdecomp:start func_L30_003A2608 */
#include "vu0.h"
typedef struct {
    GatlingVec4 velocity;
    GatlingVec4 target;
    GatlingVec4 unk_20;
    GatlingVec4 centre;
    f32 goal_x;
    f32 goal2_x;
    u8 pad48[0x60 - 0x48];
    f32 acceleration;
    u8 pad64[0x6C - 0x64];
    f32 radius;
    u8 pad70[0x78 - 0x70];
    f32 unk_78;
} VidcomicEnemyDiveVars;
__asm__(".extern D_L30_001DE910, 1");
__asm__(".extern D_L30_001DE930, 4");
__asm__(".extern D_L30_001DE958, 4");
__asm__(".extern D_L30_001DE95C, 4");
__asm__(".extern D_L30_001DE964, 4");
__asm__(".extern D_L30_001DE8A4, 4");
__asm__(".extern D_L30_001DE8A8, 4");
__asm__(".extern D_L30_001DE8D8, 4");
__asm__(".extern D_L30_001DE990, 4");
extern u8 sphere_move_surround_hit;
extern GatlingVec4 sphere_move_surround_contact __attribute__((section(".sdata")));
extern f32 vec_angle_xz(void *);
/* State 3 of the vid-comic enemy: accelerates to its target point, and on hitting the world
   snaps to the surface and switches to state 5. Tilts to follow its motion. */
void vidcomic_enemy_charge_update(struct Moby *moby) {
    VidcomicEnemyDiveVars *pvars = moby->pvar;
    GatlingVec4 to_target;
    GatlingVec4 push;
    GatlingVec4 to_target_new;

    if (vidcomic_enemy_glow_enabled) {
        vidcomic_enemy_glow_spawn(moby);
    }
    vec_sub_ba(&to_target, &pvars->target, &pvars->centre);
    vec_set_length(&to_target, &to_target, pvars->acceleration);
    vec_add_ab(&pvars->velocity, &pvars->velocity, &to_target);
    sphere_move_collide(moby, &pvars->centre, pvars, zero_vector, pvars->radius, 0.0f, pvars->unk_78, pvars->unk_78, D_L30_001DE930, 0.0f, 1, 0, 0, 1);
    if (sphere_move_surround_hit != 0) {
        vec_sub_ba(&pvars->unk_20, &sphere_move_surround_contact, &pvars->centre);
        vec_set_length(&push, &pvars->unk_20, -pvars->radius);
        vec_add_ab(&pvars->centre, &sphere_move_surround_contact, &push);
        vec_set_length(&pvars->unk_20, &pvars->unk_20, 1.0f);
        vidcomic_enemy_set_state(moby, 5);
    }
    if (vec_length(pvars) > 0.0f) {
        f32 angle = vec_angle_xz(&pvars->unk_20);
        angle = angle_add(angle, 1.5707964f);
        angle_approach(&moby->rotation.y, angle, &pvars->goal_x, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
        vec_sub_ab(&to_target_new, &pvars->target, &pvars->centre);
        vec3_cross(&push, pvars, &to_target_new);
        if (push.f[1] < 0.0f) {
            angle = vidcomic_enemy_yaw_facing_plus_x;
        } else {
            angle = vidcomic_enemy_yaw_facing_minus_x;
        }
        angle_approach(&moby->rotation.z, angle, &pvars->goal2_x,
                          vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
    }
    moby->anim_speed = vidcomic_enemy_fly_anim_rate * vec_length(pvars) / vidcomic_enemy_fly_anim_ref_speed;
}
/* localdecomp:end func_L30_003A2608 */

/* localdecomp:start func_L30_003A2808 */
#include "vu0.h"
typedef struct VidcomicEnemyHitVars {
    GatlingVec4 velocity;
    u8 pad10[0x30 - 0x10];
    GatlingVec4 centre;
    u8 pad40[0x54 - 0x40];
    s32 flags;
    s32 unk_58;
    u8 pad5C[0x7C - 0x5C];
    s32 fuse_timer;
    u8 pad80[0xFC - 0x80];
    f32 unk_FC;
    u8 pad100[0x17C - 0x100];
    f32 unk_17C;
} VidcomicEnemyHitVars;
typedef struct {
    u8 pad[0x10];
    GatlingVec4 unk_10;
    struct Moby *attacker;
    u8 pad24[0x2C - 0x24];
    f32 unk_2C;
} VidcomicEnemyHitRecord;
extern s32 vidcomic_coll_hit_moby[];
extern s32 vidcomic_enemy_1c1a_hit_delay;
__asm__(".extern D_L30_001DE954, 4");
extern f32 vidcomic_enemy_knock_hero_speed_scale;
__asm__(".extern D_L30_001DE9F8, 4");
extern f32 vidcomic_enemy_knock_speed_min;
__asm__(".extern D_L30_001DE980, 4");
extern f32 vidcomic_enemy_knock_speed_max;
__asm__(".extern D_L30_001DE97C, 4");
extern s32 vidcomic_enemy_contact_frame_mask;
__asm__(".extern D_L30_001DE8C0, 4");
extern f32 vidcomic_enemy_contact_damage;
__asm__(".extern D_L30_001DE8AC, 4");
extern f32 vidcomic_enemy_contact_radius;
__asm__(".extern D_L30_001DE92C, 4");
extern s32 vidcomic_enemy_contact_cooldown_ticks;
__asm__(".extern D_L30_001DE940, 4");
extern f32 vidcomic_enemy_path_end_radius;
__asm__(".extern D_L30_001DE8D4, 4");
extern VidcomicEnemyHitRecord *damage_queue_get(void *, u32, s32);
extern f32 rand_range(f32, f32);
extern void vidcomic_enemy_chain_blast(void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 vec_distance(void *, void *);
/* Runs after the enemy's state handler. A queued hit knocks it flying (state 6) or kills it
   (state 0x42) and sets off nearby explosives; it also keeps the moby in the hero's depth plane,
   damages the hero on contact, counts down the chain-blast fuse and kills it when it falls low
   enough. */
void vidcomic_enemy_post_update(struct Moby *moby) {
    VidcomicEnemyHitVars *pvars = moby->pvar;
    struct Hero *hero_data;
    VidcomicEnemyHitRecord *hit;
    struct Moby *attacker;
    s16 attacker_class;
    GatlingVec4 to_hero __attribute__((aligned(16)));
    f32 floor_point[3];
    GatlingVec4 push __attribute__((aligned(16)));

    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        if (moby->state != 4) {
            if (moby->oclass != 0x1C1A || pvars->fuse_timer + vidcomic_enemy_1c1a_hit_delay < frame_counter) {
                if (hit->unk_2C > 0.0f) {
                    attacker = hit->attacker;
                    if (attacker != 0) {
                        attacker_class = attacker->oclass;
                        if (attacker_class != 0x1946 && attacker_class != 0x1C1A) {
                            hero_data = &hero;
                            if (attacker_class == hero_data->body_moby->oclass) {
                                push.q = hit->unk_10.q;
                                vec_set_length(&push, &push, 1.0f);
                                vec_set_length(pvars, &hero_data->vel, vidcomic_enemy_knock_hero_speed_scale);
                                vec_add_ba(&pvars->velocity, &pvars->velocity, &push);
                                vec_set_length(pvars, pvars, rand_range(vidcomic_enemy_knock_speed_min, vidcomic_enemy_knock_speed_max));
                                vidcomic_enemy_set_state(moby, 6);
                            } else if (attacker_class == 0x1678) {
                                vec_sub_ba(&pvars->velocity, &pvars->centre, &attacker->position);
                                vec_set_length(pvars, pvars, rand_range(vidcomic_enemy_knock_speed_min, vidcomic_enemy_knock_speed_max));
                                vidcomic_enemy_set_state(moby, 6);
                            } else {
                                vidcomic_enemy_set_state(moby, 0x42);
                            }
                            vidcomic_enemy_chain_blast(moby);
                        }
                    }
                }
            }
        }
    }
    if (moby->state == 6) {
        vidcomic_enemy_chain_blast(moby);
    }
    hero_data = &hero;
    moby->position.y = hero_data->pos.y;
    if ((frame_counter & vidcomic_enemy_contact_frame_mask) == (((s32)moby >> 8) & vidcomic_enemy_contact_frame_mask)) {
        if (moby->state != 4) {
            vec_sub_ba(&to_hero, &hero_data->pos, &moby->position);
            vec_set_length(&to_hero, &to_hero, 1.0f);
            vidcomic_ball_damage(moby, &to_hero, 1, -1, 0, 0, vidcomic_enemy_contact_damage, vidcomic_enemy_contact_radius);
            if (vidcomic_coll_hit_moby[0] != 0 && vidcomic_coll_hit_moby[0] == (s32)hero_data->body_moby && pvars->unk_58 == 0) {
                moby_play_sound(0, 0, moby);
                pvars->unk_58 = vidcomic_enemy_contact_cooldown_ticks;
            }
        }
    }
    if ((pvars->flags & 4) && timer_tick(&pvars->fuse_timer)) {
        vidcomic_enemy_chain_blast(moby);
        vidcomic_enemy_set_state(moby, 0x42);
    }
    if (moby->state != 4) {
        struct Hero *hero_data2 = &hero;
        floor_point[0] = pvars->unk_FC;
        floor_point[1] = hero_data2->pos.y;
        floor_point[2] = pvars->unk_17C;
        if (vec_distance(&pvars->centre, floor_point) <= vidcomic_enemy_path_end_radius && moby->state != 0x42) {
            vidcomic_enemy_set_state(moby, 0x42);
        }
    }
}
/* localdecomp:end func_L30_003A2808 */

/* localdecomp:start func_L30_003A2AF8 */
#include "vu0.h"

typedef struct {
    vu0_v4 vel;
    u8 pad10[0x54 - 0x10];
    s32 flags;
    u8 pad58[0x7C - 0x58];
    s32 fuse_timer;
} VidcomicBlastTargetVars;


__asm__(".extern D_L30_001DE8F8, 4");
__asm__(".extern D_L30_001DE8E8, 4");
__asm__(".extern D_L30_001DE9FC, 4");
extern f32 vidcomic_explosive_chain_radius;
extern s32 vidcomic_explosive_fuse_ticks;
extern f32 vidcomic_explosive_blast_push;
extern struct Moby *coll_hit_mobys_vidcomic[];
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void vec_scale(void *, void *, f32);

/* Sets off every unfused explosive moby (class 0x1946) within `vidcomic_explosive_chain_radius` of this one: flags
   it, gives it a fuse that is longer the farther it is, and pushes it away. */
void vidcomic_enemy_chain_blast(void *moby_ptr)
{
    struct Moby *moby = moby_ptr;
    void *pvars = moby->pvar;
    s32 count;
    s32 i;
    struct Moby *other;
    VidcomicBlastTargetVars *other_pvars;
    GatlingVec4 away;

    count = ball_damage(&moby->position, 1, moby, 0, vidcomic_explosive_chain_radius);
    for (i = 0; i < count; i++) {
        other = coll_hit_mobys_vidcomic[i];
        if (other == 0 || other->oclass != 0x1946) {
            continue;
        }
        other_pvars = other->pvar;
        if (other_pvars == 0 || (other_pvars->flags & 4)) {
            continue;
        }
        other_pvars->flags |= 4;
        other_pvars->fuse_timer = (s32)((f32)vidcomic_explosive_fuse_ticks * 0.5f
                       * (vec_distance(&moby->position, &other->position) / vidcomic_explosive_chain_radius + 1.0f));
        vec_sub_ba(&away, &other->position, &moby->position);
        vec_scale(&away, &away, vec_length(pvars) * vidcomic_explosive_blast_push);
        vec_add_ab(&other_pvars->vel, &other_pvars->vel, &away);
    }
}
/* localdecomp:end func_L30_003A2AF8 */
