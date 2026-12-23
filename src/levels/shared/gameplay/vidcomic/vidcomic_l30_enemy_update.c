#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_l30_enemy_update.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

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
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Q_3A1AF8;
typedef struct {
    Q_3A1AF8 x0;
    u8 p10[0x20 - 0x10]; Q_3A1AF8 x20; Q_3A1AF8 centre;
    u8 p40[0x54 - 0x40]; s32 x54;
    u8 p58[0x6C - 0x58]; f32 radius;
} VidcomicEnemyUpdateVars;
typedef struct {
    u8 p0[0x10]; Q_3A1AF8 x10; u8 x20; u8 p21[0x60 - 0x21]; u8 x60;
    u8 p61[0xAA - 0x61]; s16 xAA;
    u8 pAC[0xF4 - 0xAC]; f32 xF4;
} VidcomicEnemyUpdateMoby;

/* Update of a vid-comic enemy (classes 0x1946 and 0x1C1A): places the moby one radius from its
   collision center along its tilt, runs the handler for its state, then handles hits and the
   hero. State 0x42 is death, with the explosion or debris for its class. */
void vidcomic_l30_enemy_update(VidcomicEnemyUpdateMoby *moby) {
    VidcomicEnemyUpdateVars *pvars = *(VidcomicEnemyUpdateVars **)((u8 *)moby + 0x68);
    Q_3A1AF8 offset;
    Q_3A1AF8 drag;

    offset.x = fast_cos(angle_add(-moby->xF4, -1.5707964f)) * pvars->radius;
    offset.z = fast_sin(angle_add(-moby->xF4, -1.5707964f)) * pvars->radius;
    offset.y = 0.0f;
    vec_add_ba(&moby->x10, &offset, &pvars->centre);
    switch (moby->x20) {
    case 1:
        vidcomic_enemy_roll_update_003A1AF8(moby);
        break;
    case 0x42:
        if (moby_state_entered(moby) != 0) {
            if (pvars->x54 & 1) {
                vidcomic_counted_enemy_count--;
            }
            moby_play_sound(1, 0, moby);
            moby_play_sound(3, 0, moby);
        }
        if (moby != 0) {
            if (moby->xAA == 0x1946) {
                vidcomic_enemy_explode_effects(moby);
            }
            if (moby->xAA == 0x1C1A) {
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
        if (moby->x60 & 2) {
            vidcomic_enemy_set_state(moby, 1);
        }
        break;
    case 6:
        vidcomic_enemy_knocked_update(moby);
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            vec_set_length(&drag, &pvars->x20, -vidcomic_enemy_fall_gravity);
            vec_add_ab(&pvars->x0, &pvars->x0, &drag);
        }
        if (moby->x60 & 2) {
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
    Vec4 velocity;
    Vec4 target;
    Vec4 x20;
    Vec4 centre;
    f32 x40;
    f32 x44;
    u8 pad48[0x4C - 0x48];
    s32 x4C;
    s32 x50;
    u8 pad54[0x5C - 0x54];
    f32 x5C;
    u8 pad60[0x64 - 0x60];
    s32 x64;
    u8 pad68[0x6C - 0x68];
    f32 radius;
    u8 pad70[0x74 - 0x70];
    f32 x74;
    u8 pad78[0x80 - 0x78];
    f32 path_x[32];
    f32 path_z[32];
} VidcomicEnemyCrawlVars;
typedef struct {
    u8 pad[0x48];
    f32 x48;
    u8 pad4C[0x68 - 0x4C];
    VidcomicEnemyCrawlVars *x68;
    u8 pad6C[0xF4 - 0x6C];
    f32 xF4;
    f32 xF8;
} VidcomicEnemyCrawlMoby;
extern u8 hero[];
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
extern Vec4 sphere_move_side_contact __attribute__((section(".sdata")));
extern Vec4 crawler_coll_hit_point_003A1D08;
extern s32 moby_state_entered_003A1D08(void *);
extern void vidcomic_path_nearest_point_003A1D08(void *, s32 *, f32 *, s32, s32);
extern void vec_split_along_003A1D08(void *, void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 sphere_move_collide_003A1D08(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern s32 coll_sphere_push_003A1D08(void *, s32, u8 *, f32);
extern void vidcomic_enemy_set_state_003A1D08(void *, s32);
extern s32 timer_tick(void *);
extern f32 vec_angle_xz_003A1D08(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_approach_003A1D08(void *, f32, void *, f32, f32, f32, s32);
extern void vec3_cross(void *, void *, void *);
/* State 1 of the vid-comic enemy: every few frames picks the path point ahead of it as the
   target, accelerates across its surface normal towards it, moves as a colliding sphere, bounces
   off walls and tilts to follow its motion. */
void vidcomic_enemy_roll_update(VidcomicEnemyCrawlMoby *moby) {
    VidcomicEnemyCrawlVars *pvars = moby->x68;
    s32 entered = 0;
    s32 point_index;
    f32 point_distance = 9999.0f;
    s32 target_point;
    s32 ahead;
    s32 collided;
    f32 f;
    Vec4 to_target;
    Vec4 along;
    Vec4 across;
    Vec4 step;
    Vec4 push;
    Vec4 gravity;
    Vec4 cross;

    if (moby_state_entered_003A1D08(moby)) {
        qzero(pvars);
        entered = 1;
        pvars->x50 = pvars->x64;
    }
    /* Spread the path search over frames: each moby takes its turn by address. */
    if ((frame_counter_003A1D08 & vidcomic_enemy_path_search_mask_003A1D08) == (((s32)moby >> 8) & vidcomic_enemy_path_search_mask_003A1D08) || entered) {
        vidcomic_path_nearest_point_003A1D08(moby, &point_index, &point_distance, 1, 1);
        if (point_index != -1 && pvars->x4C <= point_index) {
            pvars->x4C = point_index;
        }
        ahead = pvars->x4C + vidcomic_enemy_path_lookahead_003A1D08;
        target_point = 31;
        if (ahead <= 31) {
            target_point = ahead;
        }
        pvars->target.f[0] = pvars->path_x[target_point];
        pvars->target.f[1] = *(f32 *)(hero + 0x84);
        pvars->target.f[2] = pvars->path_z[target_point];
    }
    vec_sub_ab(&to_target, &pvars->target, &pvars->centre);
    vec_split_along_003A1D08(&to_target, &pvars->x20, &along, &across);
    vec_set_length(&step, &across, pvars->x5C);
    vec_add_ab(&pvars->velocity, &pvars->velocity, &step);
    vec_set_length(&gravity, &pvars->x20, D_L30_001DE8F0_003A1D08);
    collided = sphere_move_collide_003A1D08(moby, &pvars->centre, pvars, &gravity, pvars->radius, 0.0f, 0.0f, pvars->x74, D_L30_001DE930_003A1D08, 0.0f, 1, 1, 1, 0);
    if (sphere_move_side_hit != 0) {
        vec_sub_ba(&pvars->x20, &sphere_move_side_contact, &pvars->centre);
        vec_set_length(&push, &pvars->x20, -pvars->radius);
        vec_add_ab(&pvars->centre, &sphere_move_side_contact, &push);
        vec_set_length(&pvars->x20, &pvars->x20, 1.0f);
        qzero(pvars);
    } else if (collided == 0) {
        if (coll_sphere_push_003A1D08(&pvars->centre, 2, 0, pvars->radius + vec_length(pvars) + D_L30_001DE8BC_003A1D08)) {
            vec_sub_ba(&pvars->x20, &crawler_coll_hit_point_003A1D08, &pvars->centre);
            vec_set_length(&push, &pvars->x20, -pvars->radius);
            vec_add_ab(&pvars->centre, &crawler_coll_hit_point_003A1D08, &push);
            vec_set_length(&pvars->x20, &pvars->x20, 1.0f);
            vec_split_along_003A1D08(pvars, &pvars->x20, &along, &across);
            pvars->velocity.q = across.q;
        } else {
            vidcomic_enemy_set_state_003A1D08(moby, 2);
        }
    }
    moby->x48 = D_L30_001DE8B0_003A1D08 * vec_length(pvars) / D_L30_001DE988_003A1D08;
    if (timer_tick(&pvars->x50)) {
        vidcomic_enemy_set_state_003A1D08(moby, 7);
    }
    if (vec_length(&pvars->x20) > 0.0f) {
        f = vec_angle_xz_003A1D08(&pvars->x20);
        f = angle_add(f, 1.5707964f);
        angle_approach_003A1D08(&moby->xF4, f, &pvars->x40, vidcomic_enemy_tilt_accel_003A1D08, vidcomic_enemy_tilt_decel_003A1D08, vidcomic_enemy_tilt_max_speed_003A1D08, 0);
        vec3_cross(&cross, pvars, &pvars->x20);
        if (cross.f[1] < 0.0f) {
            f = vidcomic_enemy_yaw_facing_plus_x_003A1D08;
        } else {
            f = vidcomic_enemy_yaw_facing_minus_x_003A1D08;
        }
        angle_approach_003A1D08(&moby->xF8, f, &pvars->x44, vidcomic_enemy_tilt_accel_003A1D08, vidcomic_enemy_tilt_decel_003A1D08, vidcomic_enemy_tilt_max_speed_003A1D08, 0);
    }
}
/* localdecomp:end func_L30_003A1D08 */

/* localdecomp:start func_L30_003A20D0 */
#include "vu0.h"
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. first draft from retail: 108 diff (loop counter shared with the computed start)
 * 2. separate start, i = start in each loop: 12 diff (temps' registers)
 * 3. start = x4C; if (x180 > D) start++: MATCH
 */
typedef struct {
    u8 pad[0x20];
    Vec4 x20;
    Vec4 centre;
    u8 pad40[0x4C - 0x40];
    s32 point_index;
    u8 pad50[0x80 - 0x50];
    f32 path_x[32];
    f32 path_z[32];
    s32 same_point_frames;
} VidcomicEnemyPathVars;
typedef struct {
    u8 pad[0x68];
    VidcomicEnemyPathVars *x68;
} VidcomicEnemyPathMoby;
extern s32 vidcomic_enemy_path_stuck_ticks;
__asm__(".extern D_L30_001DE9F4, 4");
extern s32 vidcomic_enemy_path_lookahead;
__asm__(".extern D_L30_001DE8EC, 4");
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
/* Finds the point of the moby's 32-point path (x and z) nearest to it, searching all points or a
   window from the last one; with mode non-zero it only considers points ahead of its heading and
   compares the sideways distance. Writes the index (-1 if none) and distance, and counts how
   long the result has stayed the same. */
void vidcomic_path_nearest_point(void *moby, s32 *out_index, f32 *out_distance, s32 search_all, s32 mode) {
    VidcomicEnemyPathVars *pvars = ((VidcomicEnemyPathMoby *)moby)->x68;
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
            Vec4 to_point __attribute__((aligned(16)));
            Vec4 along;
            Vec4 across;
            qzero(&to_point);
            to_point.f[0] = pvars->path_x[i];
            to_point.f[2] = pvars->path_z[i];
            vec_sub_ab(&to_point, &to_point, &pvars->centre);
            vec_split_along(&to_point, &pvars->x20, &along, &across);
            if (vec3_dot(&pvars->x20, &along) < 0.0f) {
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
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. first draft from retail: 76 diff
 * 2. ternary inside the call's arguments (not if/else): 12 (clamp registers)
 * 3. clamp through a second variable, i = 31; if (j <= 31) i = j: 2
 * 4. v->x50 > v->x68 (load order): MATCH
 */
typedef struct {
    Vec4 velocity;
    Vec4 target;
    Vec4 x20;
    Vec4 centre;
    f32 x40;
    f32 x44;
    s32 x48;
    s32 point_index;
    s32 x50;
    u8 pad54[0x60 - 0x54];
    f32 acceleration;
    u8 pad64[0x68 - 0x64];
    s32 x68;
    f32 radius;
    u8 pad70[0x78 - 0x70];
    f32 x78;
    u8 pad7C[0x80 - 0x7C];
    f32 path_x[32];
    f32 path_z[32];
} VidcomicEnemyFlyVars;
typedef struct {
    u8 pad[0x48];
    f32 x48;
    u8 pad4C[0x68 - 0x4C];
    VidcomicEnemyFlyVars *x68;
    u8 pad6C[0xAA - 0x6C];
    s16 xAA;
    u8 padAC[0xF4 - 0xAC];
    f32 xF4;
    f32 xF8;
} VidcomicEnemyFlyMoby;
extern u8 hero[];
extern u8 vidcomic_enemy_glow_enabled;
__asm__(".extern D_L30_001DE910, 1");
extern s32 vidcomic_enemy_path_search_mask;
__asm__(".extern D_L30_001DE93C, 4");
extern s32 vidcomic_enemy_path_lookahead;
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
extern Vec4 crawler_coll_hit_point;
extern void vidcomic_enemy_glow_spawn(void *);
extern s32 moby_state_entered(void *);
extern void vidcomic_path_nearest_point(void *, s32 *, f32 *, s32, s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void vidcomic_enemy_set_state(void *, s32);
extern f32 vec_length(void *);
/* State 2 of the vid-comic enemy: flies towards a path point ahead with a speed that pulses over
   `vidcomic_enemy_fly_pulse_period` frames, and after a delay, if it touches the world, turns to state 3 heading
   for the contact point. */
void vidcomic_enemy_fly_update(VidcomicEnemyFlyMoby *moby) {
    VidcomicEnemyFlyVars *pvars = moby->x68;
    s32 entered = 0;
    s32 point_index;
    f32 point_distance;
    s32 target_point;
    s32 frame;
    s32 ahead;
    f32 pulse;
    Vec4 to_target __attribute__((aligned(16)));

    if (vidcomic_enemy_glow_enabled) {
        vidcomic_enemy_glow_spawn(moby);
    }
    if (moby_state_entered(moby)) {
        qzero(&pvars->x20);
        pvars->x50 = 0;
        entered = 1;
        pvars->x20.f[2] = -1.0f;
        pvars->x44 = 0;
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
        pvars->target.f[1] = *(f32 *)(hero + 0x84);
        pvars->target.f[2] = pvars->path_z[target_point];
    }
    frame = pvars->x50 + 1;
    pvars->x50 = frame;
    pulse = angle_wrap_front((f32)(frame % vidcomic_enemy_fly_pulse_period) / (f32)vidcomic_enemy_fly_pulse_period * 3.1415927f);
    vec_sub_ba(&to_target, &pvars->target, &pvars->centre);
    pulse = fast_sin(pulse);
    vec_set_length(&to_target, &to_target, pvars->acceleration * (vidcomic_enemy_fly_pulse_amount * pulse + 1.0f));
    vec_add_ba(&pvars->velocity, &pvars->velocity, &to_target);
    sphere_move_collide(moby, &pvars->centre, pvars, zero_vector, pvars->radius, 0.0f, pvars->x78, pvars->x78, D_L30_001DE930, 0.0f, 1, 0, 0, 1);
    angle_approach(&moby->xF4, 0.0f, &pvars->x40, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
    angle_approach(&moby->xF8, pvars->velocity.f[0] > 0.0f ? vidcomic_enemy_yaw_facing_plus_x : vidcomic_enemy_yaw_facing_minus_x, &pvars->x44, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
    if (moby->xAA != 0x1C1A && pvars->x50 > pvars->x68
        && (frame_counter & vidcomic_enemy_path_search_mask) == (((s32)moby >> 8) & vidcomic_enemy_path_search_mask)
        && coll_sphere_push(&pvars->centre, 2, 0, vidcomic_enemy_fly_attach_radius)) {
        pvars->target.q = crawler_coll_hit_point.q;
        vec_sub_ab(&pvars->x20, &pvars->target, &pvars->centre);
        vec_set_length(&pvars->x20, &pvars->x20, 1.0f);
        vidcomic_enemy_set_state(moby, 3);
        return;
    }
    moby->x48 = vidcomic_enemy_fly_anim_rate * vec_length(pvars) / vidcomic_enemy_fly_anim_ref_speed;
}
/* localdecomp:end func_L30_003A22F0 */

/* localdecomp:start func_L30_003A2608 */
#include "vu0.h"
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. j-form by hand: 119 diff (vf roles, $gp globals via lui)
 * 2. ps2as + .extern hints, .sdata on the vector global: 94 diff
 * 3. vu0.h helpers (vec_sub_ba/vec_add_ab/vec_sub_ab): 40 diff (s0 = &v->x30 CSE'd)
 * 4. if/else for the select, scalar u8 flag: 16; .sdata on `zero_vector`: 10
 * 5. `sphere_move_collide` floats-before-ints prototype: 3 (flag in v0, retail v1)
 * 6. `sphere_move_collide` returns s32 (retail: lw $v0, 0xBC($sp) at its exit): MATCH
 */
typedef struct {
    Vec4 velocity;
    Vec4 target;
    Vec4 x20;
    Vec4 centre;
    f32 x40;
    f32 x44;
    u8 pad48[0x60 - 0x48];
    f32 acceleration;
    u8 pad64[0x6C - 0x64];
    f32 radius;
    u8 pad70[0x78 - 0x70];
    f32 x78;
} VidcomicEnemyDiveVars;
typedef struct {
    u8 pad[0x48];
    f32 x48;
    u8 pad4C[0x68 - 0x4C];
    VidcomicEnemyDiveVars *x68;
    u8 pad6C[0xF4 - 0x6C];
    f32 xF4;
    f32 xF8;
} VidcomicEnemyDiveMoby;
extern u8 vidcomic_enemy_glow_enabled;
__asm__(".extern D_L30_001DE910, 1");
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
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 sphere_move_surround_hit;
extern Vec4 sphere_move_surround_contact __attribute__((section(".sdata")));
extern void vidcomic_enemy_glow_spawn(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern f32 vec_angle_xz(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vidcomic_enemy_set_state(void *, s32);
/* State 3 of the vid-comic enemy: accelerates to its target point, and on hitting the world
   snaps to the surface and switches to state 5. Tilts to follow its motion. */
void vidcomic_enemy_charge_update(VidcomicEnemyDiveMoby *moby) {
    VidcomicEnemyDiveVars *pvars = moby->x68;
    Vec4 to_target;
    Vec4 push;
    Vec4 to_target_new;

    if (vidcomic_enemy_glow_enabled) {
        vidcomic_enemy_glow_spawn(moby);
    }
    vec_sub_ba(&to_target, &pvars->target, &pvars->centre);
    vec_set_length(&to_target, &to_target, pvars->acceleration);
    vec_add_ab(&pvars->velocity, &pvars->velocity, &to_target);
    sphere_move_collide(moby, &pvars->centre, pvars, zero_vector, pvars->radius, 0.0f, pvars->x78, pvars->x78, D_L30_001DE930, 0.0f, 1, 0, 0, 1);
    if (sphere_move_surround_hit != 0) {
        vec_sub_ba(&pvars->x20, &sphere_move_surround_contact, &pvars->centre);
        vec_set_length(&push, &pvars->x20, -pvars->radius);
        vec_add_ab(&pvars->centre, &sphere_move_surround_contact, &push);
        vec_set_length(&pvars->x20, &pvars->x20, 1.0f);
        vidcomic_enemy_set_state(moby, 5);
    }
    if (vec_length(pvars) > 0.0f) {
        f32 angle = vec_angle_xz(&pvars->x20);
        angle = angle_add(angle, 1.5707964f);
        angle_approach(&moby->xF4, angle, &pvars->x40, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
        vec_sub_ab(&to_target_new, &pvars->target, &pvars->centre);
        vec3_cross(&push, pvars, &to_target_new);
        if (push.f[1] < 0.0f) {
            angle = vidcomic_enemy_yaw_facing_plus_x;
        } else {
            angle = vidcomic_enemy_yaw_facing_minus_x;
        }
        angle_approach(&moby->xF8, angle, &pvars->x44,
                          vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed, 0);
    }
    moby->x48 = vidcomic_enemy_fly_anim_rate * vec_length(pvars) / vidcomic_enemy_fly_anim_ref_speed;
}
/* localdecomp:end func_L30_003A2608 */

/* localdecomp:start func_L30_003A2808 */
#include "vu0.h"
/* log (needs --flags=-mvu0-use-vf0-vf2 --as ps2as):
 * 1. first draft (hero as `hero` + off, goto to the shared 2AF8 call): 182 diff
 * 2. hero pointer local for the whole function: 90 (anchor kept in one saved reg)
 * 3. tails duplicated per branch instead of the goto (cross-jumped back): branch shape right
 * 4. hero pointer per block: 8; `moby_play_sound` as s32 (v0 busy): 4 (vf1/vf2 swapped)
 * 5. one h assigned per block, block-local pointer in the last block: MATCH
 */
typedef struct VidcomicEnemyHitMoby {
    u8 pad[0x10];
    Vec4 x10;
    u8 x20;
    u8 pad21[0x68 - 0x21];
    struct VidcomicEnemyHitVars *x68;
    u8 pad6C[0xA8 - 0x6C];
    u8 xA8;
    u8 padA9;
    s16 xAA;
} VidcomicEnemyHitMoby;
typedef struct VidcomicEnemyHitVars {
    Vec4 velocity;
    u8 pad10[0x30 - 0x10];
    Vec4 centre;
    u8 pad40[0x54 - 0x40];
    s32 flags;
    s32 x58;
    u8 pad5C[0x7C - 0x5C];
    s32 fuse_timer;
    u8 pad80[0xFC - 0x80];
    f32 xFC;
    u8 pad100[0x17C - 0x100];
    f32 x17C;
} VidcomicEnemyHitVars;
typedef struct {
    u8 pad[0x10];
    Vec4 x10;
    VidcomicEnemyHitMoby *x20;
    u8 pad24[0x2C - 0x24];
    f32 x2C;
} VidcomicEnemyHitRecord;
extern u8 hero[];
extern s32 frame_counter;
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
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vidcomic_enemy_set_state(void *, s32);
extern void vidcomic_enemy_chain_blast(void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick(void *);
extern f32 vec_distance(void *, void *);
/* Runs after the enemy's state handler. A queued hit knocks it flying (state 6) or kills it
   (state 0x42) and sets off nearby explosives; it also keeps the moby in the hero's depth plane,
   damages the hero on contact, counts down the chain-blast fuse and kills it when it falls low
   enough. */
void vidcomic_enemy_post_update(VidcomicEnemyHitMoby *moby) {
    VidcomicEnemyHitVars *pvars = moby->x68;
    u8 *hero_data;
    VidcomicEnemyHitRecord *hit;
    VidcomicEnemyHitMoby *attacker;
    s16 attacker_class;
    Vec4 to_hero __attribute__((aligned(16)));
    f32 floor_point[3];
    Vec4 push __attribute__((aligned(16)));

    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->xA8 = 0xFF;
        if (moby->x20 != 4) {
            if (moby->xAA != 0x1C1A || pvars->fuse_timer + vidcomic_enemy_1c1a_hit_delay < frame_counter) {
                if (hit->x2C > 0.0f) {
                    attacker = hit->x20;
                    if (attacker != 0) {
                        attacker_class = attacker->xAA;
                        if (attacker_class != 0x1946 && attacker_class != 0x1C1A) {
                            hero_data = hero;
                            if (attacker_class == (*(VidcomicEnemyHitMoby **)(hero_data + 0x25C0))->xAA) {
                                push.q = hit->x10.q;
                                vec_set_length(&push, &push, 1.0f);
                                vec_set_length(pvars, hero_data + 0x110, vidcomic_enemy_knock_hero_speed_scale);
                                vec_add_ba(&pvars->velocity, &pvars->velocity, &push);
                                vec_set_length(pvars, pvars, rand_range(vidcomic_enemy_knock_speed_min, vidcomic_enemy_knock_speed_max));
                                vidcomic_enemy_set_state(moby, 6);
                            } else if (attacker_class == 0x1678) {
                                vec_sub_ba(&pvars->velocity, &pvars->centre, &attacker->x10);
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
    if (moby->x20 == 6) {
        vidcomic_enemy_chain_blast(moby);
    }
    hero_data = hero;
    moby->x10.f[1] = *(f32 *)(hero_data + 0x84);
    if ((frame_counter & vidcomic_enemy_contact_frame_mask) == (((s32)moby >> 8) & vidcomic_enemy_contact_frame_mask)) {
        if (moby->x20 != 4) {
            vec_sub_ba(&to_hero, hero_data + 0x80, &moby->x10);
            vec_set_length(&to_hero, &to_hero, 1.0f);
            vidcomic_ball_damage(moby, &to_hero, 1, -1, 0, 0, vidcomic_enemy_contact_damage, vidcomic_enemy_contact_radius);
            if (vidcomic_coll_hit_moby[0] != 0 && vidcomic_coll_hit_moby[0] == *(s32 *)(hero_data + 0x25C0) && pvars->x58 == 0) {
                moby_play_sound(0, 0, moby);
                pvars->x58 = vidcomic_enemy_contact_cooldown_ticks;
            }
        }
    }
    if ((pvars->flags & 4) && timer_tick(&pvars->fuse_timer)) {
        vidcomic_enemy_chain_blast(moby);
        vidcomic_enemy_set_state(moby, 0x42);
    }
    if (moby->x20 != 4) {
        u8 *hero_data2 = hero;
        floor_point[0] = pvars->xFC;
        floor_point[1] = *(f32 *)(hero_data2 + 0x84);
        floor_point[2] = pvars->x17C;
        if (vec_distance(&pvars->centre, floor_point) <= vidcomic_enemy_path_end_radius && moby->x20 != 0x42) {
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

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    void *vars;
} VidcomicBlastSourceMoby;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    VidcomicBlastTargetVars *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 xAA;
} VidcomicBlastTargetMoby;

__asm__(".extern D_L30_001DE8F8, 4");
__asm__(".extern D_L30_001DE8E8, 4");
__asm__(".extern D_L30_001DE9FC, 4");
extern f32 vidcomic_explosive_chain_radius;
extern s32 vidcomic_explosive_fuse_ticks;
extern f32 vidcomic_explosive_blast_push;
extern VidcomicBlastTargetMoby *coll_hit_mobys_vidcomic[];
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);

/* Sets off every unfused explosive moby (class 0x1946) within `vidcomic_explosive_chain_radius` of this one: flags
   it, gives it a fuse that is longer the farther it is, and pushes it away. */
void vidcomic_enemy_chain_blast(void *moby_ptr)
{
    VidcomicBlastSourceMoby *moby = moby_ptr;
    void *pvars = moby->vars;
    s32 count;
    s32 i;
    VidcomicBlastTargetMoby *other;
    VidcomicBlastTargetVars *other_pvars;
    Vec4 away;

    count = ball_damage(&moby->pos, 1, moby, 0, vidcomic_explosive_chain_radius);
    for (i = 0; i < count; i++) {
        other = coll_hit_mobys_vidcomic[i];
        if (other == 0 || other->xAA != 0x1946) {
            continue;
        }
        other_pvars = other->vars;
        if (other_pvars == 0 || (other_pvars->flags & 4)) {
            continue;
        }
        other_pvars->flags |= 4;
        other_pvars->fuse_timer = (s32)((f32)vidcomic_explosive_fuse_ticks * 0.5f
                       * (vec_distance(&moby->pos, &other->pos) / vidcomic_explosive_chain_radius + 1.0f));
        vec_sub_ba(&away, &other->pos, &moby->pos);
        vec_scale(&away, &away, vec_length(pvars) * vidcomic_explosive_blast_push);
        vec_add_ab(&other_pvars->vel, &other_pvars->vel, &away);
    }
}
/* localdecomp:end func_L30_003A2AF8 */
