#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001e2180.h"
#include "pvars/insomniac_museum.h"
#include "structs/hero.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"
#include "structs/enemy.h"
#include "structs/particle.h"

/* localdecomp:start func_L24_0034F040 */
#include "vu0.h"
typedef struct {
    u8 unk_00[0x80];
    vu0_q position;
    vu0_q rotation;
    u8 unk_A0[0x30];
    vu0_q unk_D0;
    u8 unk_E0[0x108 - 0xE0];
    f32 unk_108;
    u8 unk_10C[0x19E0 - 0x10C];
    s32 unk_19E0;
    s16 unk_19E4;
    u8 unk_19E6[0x25C0 - 0x19E6];
    u8 *moby;
    u8 unk_25C4[0x25E5 - 0x25C4];
    u8 unk_25E5;
} VehicleRiderHero;
extern struct Hero hero;

/* Carries the hero on the vehicle: copies its position and rotation to the hero moby and the
   hero's own copies. */
void vehicle_seat_hero(struct Moby *moby) {
    VehicleRiderHero *ratchet = &hero;
    ((struct Moby *)ratchet->moby)->position = moby->position;
    ratchet->position = *(vu0_q *)&((struct Moby *)ratchet->moby)->position;
    ((struct Moby *)ratchet->moby)->rotation = moby->rotation;
    ratchet->rotation = *(vu0_q *)&((struct Moby *)ratchet->moby)->rotation;
    ratchet->unk_D0 = *(vu0_q *)&moby->position;
}
/* localdecomp:end func_L24_0034F040 */

/* localdecomp:start func_L24_0034F080 */
#include "vu0.h"
extern struct HeroPosition hero_position;
extern vu0_q D_L24_001E21A0;
extern vu0_q collision_hit_point;
extern s32 hud_draw_callback_set(s32, s32, s32);
extern s32 hero_change_state(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Puts the hero off the vehicle: returns it to normal control and places it 2.5 units to one
   side, pulled back if a wall is in the way. */
void vehicle_unseat_hero(struct Moby *moby) {
    VehicleRiderHero *ratchet;
    f32 exit_position[4];
    vu0_q a, c, r;

    hud_draw_callback_set(0, 0, 1);
    ratchet = &hero;
    ratchet->unk_25E5 = 0;
    hero_change_state(0, 1);
    *(vu0_q *)exit_position = D_L24_001E21A0;
    ratchet->unk_19E4 = -1;
    ratchet->unk_108 = 0.20000002f;
    ratchet->unk_19E0 = 0;
    exit_position[2] = 0.0f;
    vec_set_length(exit_position, exit_position, 2.5f);
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(moby->position));
    moby->collision = 0;
    exit_position[2] = 0.7f;
    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_v4 *)exit_position));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(c));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)exit_position) : "j"(r));
    if (coll_line(&ratchet->position, exit_position, 2, ratchet->moby, 0) != 0) {
        *(vu0_q *)exit_position = collision_hit_point;
        if (coll_sphere_push(exit_position, 2, ratchet->moby, 0.4f) != 0) {
            *(vu0_q *)exit_position = collision_hit_point;
        }
    }
    hero_position.pos = *(vu0_q *)exit_position;
    moby->collision = moby->pclass->collision;
    hero_position.moby->ray_coll = 0;
}
/* localdecomp:end func_L24_0034F080 */

/* localdecomp:start func_L24_0034F1B8 */
#include "vu0.h"
extern void vec_scale(f32 *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void moby_yaw_turn_towards(void *, void *, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void func_L01_0040E728(void *, void *, f32);
extern s32 vehicle_hover_physics(struct Moby *);
extern void vehicle_camera_update(void *, s32);
extern struct Pad *hero_pad;
__asm__(".extern D_L24_001DD3F0, 4");
__asm__(".extern D_L24_001DD3F4, 4");
__asm__(".extern D_L24_001DD3F8, 4");
__asm__(".extern D_L24_001DD3FC, 4");
__asm__(".extern D_L24_001DD400, 4");
__asm__(".extern D_L24_001DD404, 4");
__asm__(".extern D_L24_001DD408, 4");
__asm__(".extern D_L24_001DD40C, 4");
__asm__(".extern D_L24_001DD410, 4");
__asm__(".extern D_L24_001DD414, 4");
__asm__(".extern D_L24_001DD418, 4");
__asm__(".extern D_L24_001DD41C, 4");
__asm__(".extern D_L24_001DD4BC, 4");
__asm__(".extern D_L24_001DD4C0, 4");
extern f32 museum_hover_max_speed;
extern f32 museum_hover_side_accel;
extern f32 museum_hover_forward_accel;
extern f32 museum_hover_angle_accel;
extern f32 museum_hover_lean_damping;
extern f32 museum_hover_angle_max_speed;
extern f32 museum_hover_turn_accel;
extern f32 museum_hover_turn_max_speed;
extern f32 museum_hover_lean_keep;
extern f32 museum_hover_turn_keep;
extern f32 museum_hover_velocity_keep;
extern f32 museum_hover_vertical_keep;
extern f32 museum_hover_pitch_up_angle;
extern f32 museum_hover_pitch_down_angle;


/* Stores a + b (x, y, z) in both d1 and d2. */
static __inline__ void vadd2_34F1B8(void *dest, void *copy, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(qr));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)copy) : "j"(qr));
}

/* Drives the vehicle from the pad: the sticks give thrust, turn rate and camera pitch (ignored
   while the camera watches another moby), then it moves with friction and hover physics and
   updates the camera. Returns whether it is grounded. */
s32 vehicle_drive(struct Moby *moby_arg) {
    struct Moby *moby = moby_arg;
    struct Vehicle3Vars *pvars = moby->pvar;
    f32 thrust[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 z_velocity;
    f32 velocity_yaw;
    f32 turn_input;
    f32 pitch_input;
    f32 side_input;
    f32 forward_input;
    f32 target_pitch;
    u8 *watched;
    struct Pad *pad;
    s32 grounded;

    pvars->rate = pvars->rate * museum_hover_lean_keep;
    pvars->yaw_speed = pvars->yaw_speed * museum_hover_turn_keep;
    z_velocity = pvars->dest.z * museum_hover_vertical_keep;
    side_input = 0.0f;
    vec_scale(&pvars->dest.x, &pvars->dest.x, museum_hover_velocity_keep);
    pvars->dest.z = z_velocity;
    turn_input = 0.0f;
    pitch_input = 0.0f;
    forward_input = 0.0f;
    watched = pvars->watched;
    if (watched == 0 || watched[0x20] == 0xFE || watched[0x20] == 0xFD) {
        pvars->watched = 0;
        pad = (struct Pad *)hero_pad;
        forward_input = -pad->analog[3];
        side_input = -pad->analog[2];
        pitch_input = -(pad->analog[1] - 0.25f);
        turn_input = pad->analog[0];
        side_input *= museum_hover_side_accel * 0.00040000002f;
        forward_input *= museum_hover_forward_accel * 0.00040000002f;
        turn_input *= museum_hover_turn_accel * 0.017453292f * 0.00040000002f;
    }
    velocity_yaw = fast_atan2(pvars->dest.x, pvars->dest.y);
    pvars->yaw_speed = angle_add(pvars->yaw_speed, turn_input);
    target_pitch = 0.0f;
    if (pitch_input < 0.0f) {
        target_pitch = museum_hover_pitch_up_angle * 0.017453292f * pitch_input;
    } else if (0.0f < pitch_input) {
        target_pitch = museum_hover_pitch_down_angle * 0.017453292f * pitch_input;
    }
    angle_approach(&pvars->angle_x, pvars->rate2, 0, target_pitch, museum_hover_angle_accel * 0.017453292f * 0.00040000002f, museum_hover_angle_accel * 0.017453292f * 0.00040000002f, museum_hover_angle_max_speed * 0.017453292f * 0.020000001f);
    {
        f32 lim = museum_hover_turn_max_speed * 0.017453292f * 0.020000001f;
        if (lim < pvars->yaw_speed) {
            pvars->yaw_speed = lim;
        } else if (pvars->yaw_speed < -lim) {
            pvars->yaw_speed = -lim;
        }
    }
    moby_yaw_turn_towards(moby, &pvars->rate, velocity_yaw, museum_hover_angle_accel * 0.017453292f * 0.00040000002f, museum_hover_lean_damping * 1.44f, museum_hover_angle_max_speed * 0.017453292f * 0.020000001f);
    pvars->yaw = angle_add(pvars->yaw, pvars->yaw_speed);
    pvars->yaw = angle_sub(pvars->yaw, pvars->rate);
    thrust[0] = forward_input;
    thrust[1] = side_input;
    thrust[2] = 0.0f;
    vec_rotate_by_matrix(thrust, thrust, &D_L24_001E21A0);
    thrust[2] = 0.0f;
    vadd2_34F1B8(&pvars->dest.x, t, &pvars->dest.x, thrust);
    func_L01_0040E728(&pvars->dest.x, &pvars->dest.x, museum_hover_max_speed * 0.020000001f);
    vadd2_34F1B8(&moby->position, t, &moby->position, &pvars->dest.x);
    grounded = vehicle_hover_physics(moby);
    vehicle_camera_update(moby, 0);
    return grounded;
}
/* localdecomp:end func_L24_0034F1B8 */

LINKER_REMNANT("asm/levels", func_L24_0034F4D8);

/* localdecomp:start func_L24_0034F4E0 */
#include "vu0.h"
extern f32 fast_sin(f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
__asm__(".extern D_L24_001DD474, 4");
__asm__(".extern D_L24_001DD478, 4");
__asm__(".extern D_L24_001DD47C, 4");
__asm__(".extern D_L24_001DD480, 4");
__asm__(".extern D_L24_001DD484, 4");
extern f32 museum_hover_bob_height;
extern f32 museum_hover_bob_rate;
extern f32 museum_hover_wobble_angle;
extern f32 museum_hover_wobble_accel;
extern f32 museum_hover_wobble_max_speed;

/* Idle motion of the vehicle: bobs its height on a sine wave and wobbles and spins it, all
   scaled by the engine power at pvars+0x154. */
void vehicle_bob(struct Moby *moby) {
    struct VehicleL24Vars *pvars = moby->pvar;
    f32 phase;
    f32 z;
    f32 phase_step;
    f32 old_phase;
    f32 amplitude;
    f32 wobble_accel;
    f32 wobble_speed;

    phase_step = museum_hover_bob_rate * 0.017453292f * 0.020000001f;
    z = moby->position.z;
    phase_step = phase_step * pvars->unk_154;
    old_phase = pvars->old_phase;
    pvars->last_z = z;
    phase = angle_add(old_phase, phase_step);
    pvars->old_phase = phase;
    phase = fast_sin(phase);
    wobble_accel = museum_hover_wobble_accel * 0.017453292f * 0.020000001f;
    wobble_speed = museum_hover_wobble_max_speed * 0.017453292f * 0.020000001f;
    amplitude = museum_hover_wobble_angle * 0.017453292f;
    pvars->unk_134 = phase * museum_hover_bob_height * pvars->unk_154;
    moby->position.z = moby->position.z + pvars->unk_134 * pvars->unk_154;
    moby_wobble(moby, pvars->phase, pvars->turn, amplitude, wobble_accel * pvars->unk_154, wobble_speed * pvars->unk_154);
    vec_add_ab(&moby->rotation, &moby->rotation, &pvars->unk_120);
}
/* localdecomp:end func_L24_0034F4E0 */

/* localdecomp:start func_L24_0034F5D8 */
#include "vu0.h"
extern u8 *targetable_moby_list[];
extern struct DamageRecord *moby_damage_record(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);

/* Picks the lock-on target: among live targetable mobys within range and within the yaw and
   pitch limits of the aim angles, with a clear line of sight, returns the one with the best
   angle and distance score, or 0. */
u8 *lock_on_target_find(f32 *origin, f32 *aim, f32 yaw_max, f32 pitch_max, f32 range) {
    s32 i;
    struct Moby *moby;
    struct DamageRecord *record;
    u8 *best;
    f32 best_score;
    f32 distance;
    f32 angle;
    f32 score;
    f32 aim_point[4];

    best = 0;
    best_score = 1e9f;
    for (i = 0; (moby = targetable_moby_list[i]) != 0; i++) {
        if (moby->draw_dist == 0) continue;
        if (moby->in_view == 0) continue;
        record = moby_damage_record(moby);
        if (record == 0) continue;
        if (*(f32 *)record < 0.0f) continue;
        if (moby == 0) continue;
        if ((u8 *)moby->pclass == 0) continue;
        if (moby->pclass->kind != 5) continue;
        distance = vec_distance_xy(origin, &moby->position);
        if (distance < range) {
            *(vu0_q *)aim_point = *(vu0_q *)&moby->position;
            aim_point[2] = aim_point[2] + (record->aim_height + 0.1f);
            angle = angle_between(aim[2], fast_atan2(aim_point[0] - origin[0], aim_point[1] - origin[1]));
            score = angle * angle;
            if (score < yaw_max * yaw_max) {
                angle = angle_between(aim[1], fast_atan2(distance, aim_point[2] - origin[2]));
                angle = angle * angle;
                if (angle < pitch_max * pitch_max) {
                    if (5.0f < distance) {
                        score = score * angle * distance;
                        score = score + distance;
                    } else {
                        score = distance / 5.0f;
                    }
                    if (score < best_score && coll_line(origin, aim_point, 2, moby, 0) == 0) {
                        best_score = score;
                        best = moby;
                    }
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L24_0034F5D8 */

/* localdecomp:start func_L24_0034F828 */
#include "vu0.h"
extern void copy_matrix_rows3(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern s32 timer_tick_short(void *);
extern f32 vec_distance(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern u8 *lock_on_target_find(f32 *, f32 *, f32, f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern u8 D_L24_001E2040[];
extern f32 camera_position[];
extern vu0_q D_L24_001E2190;
__asm__(".extern D_L24_001DD49C, 4");
__asm__(".extern D_L24_001DD4A0, 4");
__asm__(".extern D_L24_001DD4A4, 4");
extern f32 museum_hover_lock_yaw_max;
extern f32 museum_hover_lock_pitch_max;
extern f32 museum_hover_lock_range;

/* Keeps the vehicle's lock-on: when no fire button is held it drops a dead or expired target,
   looks for a new one and marks it with a reticle. The moby's collision is off meanwhile so the
   sight line ignores itself. */
void vehicle_lock_on_update(struct Moby *moby) {
    struct Vehicle2Vars *pvars;
    struct Moby *target;
    u8 *found;
    struct DamageRecord *record;
    u8 view_matrix[0x30];
    u8 view_matrix_inverse[0x40];
    f32 point[4];
    f32 muzzle[4];
    f32 distance_factor;

    moby->collision = 0;
    pvars = moby->pvar;
    copy_matrix_rows3(view_matrix, D_L24_001E2040);
    matrix_transpose_rotation(view_matrix_inverse, view_matrix);
    if ((hero_pad->held & 0xC3) == 0) {
        if (timer_tick_short(&pvars->timer) != 0 || pvars->target == 0 || ((struct Moby *)pvars->target)->state == 0xFE
            || ((struct Moby *)pvars->target)->state == 0xFD || ((struct Moby *)pvars->target)->in_view == 0) {
            pvars->target = 0;
            pvars->target_height = 0.0f;
        }
        *(vu0_q *)point = D_L24_001E2190;
        point[1] = 0.0f;
        moby_point_position(moby, 2, muzzle);
        found = lock_on_target_find(muzzle, point, museum_hover_lock_yaw_max, museum_hover_lock_pitch_max, museum_hover_lock_range);
        if ((found != 0 && pvars->target == 0) || pvars->target == 0 || ((struct Moby *)pvars->target)->state == 0xFE
            || ((struct Moby *)pvars->target)->state == 0xFD || ((struct Moby *)pvars->target)->in_view == 0) {
            pvars->target_height = 0.0f;
            pvars->timer = 0x11;
            pvars->target = found;
            record = moby_damage_record(found);
            if (record != 0) {
                pvars->target_height = record->aim_height;
            }
        }
        if (pvars->target != 0 && timer_tick_short(&pvars->vehicle_shell_fire_delay) != 0) {
            target = pvars->target;
            if (target == 0 || target->state == 0xFE || target->state == 0xFD) {
                pvars->target = 0;
                pvars->target_height = 0.0f;
            } else {
                distance_factor = vec_distance(camera_position, &target->position) / 150.0f;
                *(vu0_q *)point = *(vu0_q *)&((struct Moby *)pvars->target)->position;
                point[2] = point[2] + pvars->target_height;
                *(vu0_q *)&pvars->out_direction = *(vu0_q *)point;
                reticle_marker_add(0, moby, 0xFF0FFF0F, point, 0x23, -1, 4, fabs_asm(0.9f - distance_factor * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
    }
    moby->collision = moby->pclass->collision;
}
/* localdecomp:end func_L24_0034F828 */

/* localdecomp:start func_L24_0034FA98 */
#include "vu0.h"
extern void dir_from_angles(void *, f32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 homing_l24_missile_spawn(u8 *, void *, s32, f32, f32, f32, f32, f32, f32, f32);
__asm__(".extern D_L24_001DD4B0, 4");
__asm__(".extern D_L24_001DD498, 2");
extern f32 museum_hover_missile_damage;
extern s16 museum_hover_missile_cooldown;

/* Fires a homing missile from the vehicle's muzzle at the locked target and starts the fire
   cooldown. */
void vehicle_fire_missile(struct Moby *moby) {
    struct Vehicle2Vars *pvars = moby->pvar;
    f32 muzzle[4];
    f32 aim[4];
    f32 boost[4];
    f32 angles[4];
    u8 m1[0x30];
    u8 m2[0x40];
    f32 local_velocity[4];

    *(vu0_q *)aim = 0;
    qzero(angles);
    angles[2] = angle_add(pvars->angle, moby->rotation.z);
    angles[1] = pvars->unk_148;
    dir_from_angles(aim, 1.0f, angle_add(pvars->angle, moby->rotation.z), -pvars->unk_148);
    vec_scale(boost, &pvars->unk_100, 3.0f);
    vec_add_ab(aim, aim, boost);
    moby_point_position(moby, 2, muzzle);
    mat3_from_euler_vu0(m1, angles);
    matrix_transpose_rotation(m2, m1);
    vec4_transform(local_velocity, &pvars->unk_100, m2);
    if (homing_l24_missile_spawn(moby, muzzle, (s32)(void *)pvars->target, angles[2], angles[1], pvars->target_height, angles[2], angles[1], local_velocity[0], museum_hover_missile_damage) != 0) {
        pvars->vehicle_shell_fire_delay = (museum_hover_missile_cooldown * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L24_0034FA98 */

/* localdecomp:start func_L24_0034FBE8 */
#include "vu0.h"
extern s32 lobbed_shell_spawn(void *, void *, void *, f32, f32, f32, s32, s32, f32);
__asm__(".extern D_L24_001DD4D8, 4");
__asm__(".extern D_L24_001DD4DC, 4");
__asm__(".extern D_L24_001DD4E0, 4");
__asm__(".extern D_L24_001DD4E4, 2");
extern f32 museum_hover_shell_speed;
extern f32 museum_hover_shell_gravity;
extern f32 museum_hover_shell_damage;
extern s16 museum_hover_shell_cooldown;

/* Fires a lobbed shell from the vehicle's muzzle along its aim and starts the fire cooldown. */
void vehicle_fire_shell(struct Moby *moby) {
    struct Vehicle2Vars *pvars = moby->pvar;
    f32 muzzle[4];
    f32 velocity[4];
    f32 angles[4];
    f32 speed;

    *(vu0_q *)velocity = 0;
    qzero(angles);
    angles[2] = angle_add(pvars->angle, moby->rotation.z);
    angles[1] = pvars->unk_148;
    speed = museum_hover_shell_speed * 0.020000001f;
    dir_from_angles(velocity, speed, angle_add(pvars->angle, moby->rotation.z), -pvars->unk_148);
    vec_add_ab(velocity, velocity, &pvars->unk_100);
    moby_point_position(moby, 2, muzzle);
    if (lobbed_shell_spawn(muzzle, moby, velocity, museum_hover_shell_gravity, museum_hover_shell_damage, 2.0f, 2, 3, 2.0f) != 0) {
        pvars->vehicle_shell_fire_delay = (museum_hover_shell_cooldown * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L24_0034FBE8 */

/* localdecomp:start func_L24_0034FCF8 */
extern f32 fast_cos(f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);

/* Line collision test from a1 to a2 that carries damage: fills a damage record with a push along
   the moby's facing (or its velocity) and returns the result of coll_line. */
s32 damage_line_test(struct Moby *moby, void *from, void *to, void *damage_type, s32 b0, s32 b1, s32 coll_flags, f32 damage, f32 push_scale) {
    f32 push[4];
    u8 record[0x30];

    if (moby->mode_flags & 0x100) {
        *(vu0_q *)push = *(vu0_q *)&moby->matrix[0];
    } else {
        push[0] = fast_cos(moby->rotation.z);
        push[1] = fast_sin(moby->rotation.z);
        push[2] = 0.0f;
    }
    vec_scale(push, push, push_scale);
    push[2] = 1.0f;
    push[3] = 5627.925f;
    damage_info_fill(record, moby, (s32)damage_type, damage, push);
    record[0x18] = b0;
    record[0x19] = b1;
    ((struct FireballDamage *)record)->oclass = (u16)moby->oclass;
    return coll_line(from, to, coll_flags, moby, record);
}
/* localdecomp:end func_L24_0034FCF8 */

/* localdecomp:start func_L24_0034FE28 */
#include "vu0.h"
extern void moby_joint_matrix(void *, s32, void *);
extern s32 ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 damage_line_test(struct Moby *, void *, void *, void *, s32, s32, s32, f32, f32);
extern struct Particle *particle_spawn_tuned_puff(void *, void *, f32, u8);
extern void vec_jitter(f32 *, f32);
extern f32 rand_range(f32, f32);
extern u8 zero_vector_phoenix_attack;
__asm__(".extern D_001D66B0, 16");
__asm__(".extern D_L24_001DD4B4, 4");
__asm__(".extern D_L24_001DD4C4, 4");
__asm__(".extern D_L24_001DD4C8, 4");
__asm__(".extern D_L24_001DD4CC, 4");
extern f32 museum_hover_flame_damage;
extern f32 museum_hover_flame_speed;
extern s32 museum_hover_flame_particle_count;
extern f32 museum_hover_flame_reach;



/* Fires the vehicle's short-range stream, probably a flamethrower: damages along the nozzle
   direction, adds an impact effect where the line hits, and emits particles with extra damage
   balls along the way. */
void vehicle_flamethrower_fire(struct Moby *moby_arg) {
    struct Moby *moby = moby_arg;
    struct VehicleFlamethrowerFireVars *pvars = moby->pvar;
    f32 joint_matrix[16];
    f32 direction[4];
    f32 nozzle[4];
    f32 reach[4];
    f32 particle_velocity[4];
    f32 point[4];
    f32 step[4];
    f32 t[4];
    f32 length;
    f32 k;
    struct Particle *particle;
    struct Particle *impact;
    s32 i;
    vu0_q acc;

    moby_joint_matrix(moby, 2, joint_matrix);
    *(vu0_q *)direction = *(vu0_q *)joint_matrix;
    moby_point_position(moby, 2, nozzle);
    vec_set_length(reach, direction, museum_hover_flame_reach);
    length = museum_hover_flame_reach;
    vec_set_length(particle_velocity, direction, museum_hover_flame_speed * 0.020000001f);
    vec_add_ba(particle_velocity, particle_velocity, &pvars->unk_100);
    ball_damage_pushed(moby, nozzle, 0.3f, 0x8110000, museum_hover_flame_damage, 1.0f, 9, 1, 0);
    vec_add_ab(point, reach, nozzle);
    ball_damage_pushed(moby, point, 0.6f, 0x8110000, museum_hover_flame_damage, 1.0f, 9, 1, 0);
    if (((s32 (*)(u8 *, void *, void *, s32, s32, s32, s32, f32, f32))damage_line_test)(moby, nozzle, point, 0x8110000, 9, 1, 0, museum_hover_flame_damage, 1.0f) != 0) {
        *(vu0_q *)reach = collision_hit_point;
        length = vec_distance_xy(nozzle, reach);
        impact = particle_spawn_tuned_puff(reach, &zero_vector_phoenix_attack, 0.2f, 0);
        if (impact != 0) {
            impact->size *= 4.0f;
        }
    }
    vec_scale(step, particle_velocity, 1.0f / (f32)museum_hover_flame_particle_count);
    for (i = 0; i < museum_hover_flame_particle_count; i++) {
        vec_jitter(nozzle, (f32)i * 0.02f);
        particle = particle_spawn_tuned_puff(nozzle, particle_velocity, length, i);
        if (particle != 0) {
            particle->timer = (s32)(length / (museum_hover_flame_speed * 0.020000001f)) + 6;
            particle->data.tuned_puff.total_life = (u8)particle->timer;
        }
        {
            vu0_q tmp;
            __asm__("lqc2 %0, %1" : "=j"(tmp) : "m"(*(vu0_v4 *)step));
            __asm__("lqc2 %0, %1" : "=j"(acc) : "m"(*(vu0_v4 *)nozzle));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(acc) : "j"(acc), "j"(tmp));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)nozzle) : "j"(acc));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)t) : "j"(acc));
        }
        k = rand_range(0.1f, 0.9f);
        vec_scale(point, reach, k);
        {
            vu0_q tmp;
            __asm__("lqc2 %0, %1" : "=j"(acc) : "m"(*(vu0_v4 *)point));
            __asm__("lqc2 %0, %1" : "=j"(tmp) : "m"(*(vu0_v4 *)nozzle));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(acc) : "j"(acc), "j"(tmp));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)point) : "j"(acc));
        }
        {
            f32 size = 0.3f;
            size *= k + 1.0f;
            ball_damage_pushed(moby, point, size, 0x8110000, museum_hover_flame_damage, 1.0f, 9, 1, 0);
        }
    }
}
/* localdecomp:end func_L24_0034FE28 */

/* localdecomp:start func_L24_00350190 */
#include "vu0.h"
extern s32 throw_landing_find(f32, void *, void *, void *, void *, void *, s32, s32);
__asm__(".extern D_L24_001DD4D8, 4");
__asm__(".extern D_L24_001DD4DC, 4");

/* Predicts where a lobbed shell fired now would land, storing the point in the pvars for the
   marker and camera; pvars+0x1A4 says whether one was found. */
void vehicle_aim_shell(struct Moby *moby) {
    struct Vehicle2Vars *pvars = moby->pvar;
    f32 muzzle[4];
    f32 velocity[4];
    f32 angles[4];
    f32 speed;

    *(vu0_q *)velocity = 0;
    qzero(angles);
    angles[2] = angle_add(pvars->angle, moby->rotation.z);
    angles[1] = pvars->unk_148;
    speed = museum_hover_shell_speed * 0.020000001f;
    dir_from_angles(velocity, speed, angle_add(pvars->angle, moby->rotation.z), -pvars->unk_148);
    vec_add_ba(velocity, velocity, &pvars->unk_100);
    moby_point_position(moby, 2, muzzle);
    pvars->unk_1A4 = throw_landing_find(museum_hover_shell_gravity * 0.00040000002f, muzzle, velocity, &pvars->out_direction, pvars->unk_180, moby, 0, 0);
}
/* localdecomp:end func_L24_00350190 */

/* localdecomp:start func_L24_00350288 */
extern void vehicle_lock_on_update(struct Moby *);
extern void vehicle_fire_missile(struct Moby *);
extern void vehicle_flamethrower_fire(struct Moby *);
extern void vehicle_fire_shell(struct Moby *);
extern void vehicle_aim_shell(struct Moby *);
extern void vehicle_aim_marker_draw(void *);
extern void draw_callback_add(void *, void *);

/* Weapon controls of the vehicle while it is ridden: circle or R1 fires a missile, cross or R2
   the flame stream, holding square or L2 aims a lobbed shell and releasing fires it. */
void vehicle_weapons_update(struct Moby *moby) {
    struct Vehicle2Vars *pvars;

    moby->collision = 0;
    pvars = moby->pvar;
    vehicle_lock_on_update(moby);
    if ((hero_pad->held & 0x28) != 0 && pvars->vehicle_shell_fire_delay == 0) {
        vehicle_fire_missile(moby);
    } else if ((hero_pad->held & 0x42) != 0 && pvars->vehicle_shell_fire_delay == 0) {
        vehicle_flamethrower_fire(moby);
    } else if ((hero_pad->released & 0x81) != 0 && pvars->vehicle_shell_fire_delay == 0) {
        vehicle_fire_shell(moby);
    } else if ((hero_pad->held & 0x81) != 0 && pvars->vehicle_shell_fire_delay == 0) {
        vehicle_aim_shell(moby);
        draw_callback_add(vehicle_aim_marker_draw, moby);
    } else if ((hero_pad->pressed & 4) != 0 && pvars->vehicle_shell_fire_delay == 0 && pvars->unk_148 < -DEG_TO_RAD(40.0f)) {
        if ((u8 *)&pvars->unk_1A0->bsphere != 0 && pvars->unk_1A0->state != 0xFE && pvars->unk_1A0->state != 0xFD) {
        pvars->unk_1A4 = 0;
    }
    } else {
        pvars->unk_1A4 = 0;
    }
    moby->collision = moby->pclass->collision;
}
/* localdecomp:end func_L24_00350288 */

/* localdecomp:start func_L24_003503F0 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern u8 camera_transform_museum[];
extern f32 vehicle_health_shown[];

/* Damage handling of the vehicle: flashes and subtracts health for each new hit, and sets mode 6
   (destroyed) when health runs out. */
void vehicle_l24_damage_update(struct Moby *moby) {
    struct VehicleL24Vars *pvars = moby->pvar;
    struct MobyHit *hit;
    struct Moby *attacker;
    s32 attacker_class;

    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_museum, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    if (moby->behavior != 0) {
        moby->position.z = pvars->last_z;
        hit = damage_queue_get(moby, 1, 0);
        if (hit != 0 && hit->attacker != 0) {
            attacker = hit->attacker;
            attacker_class = attacker->oclass;
            if (attacker_class != 0x15D4 && attacker_class != 0) {
                if ((u8 *)attacker != pvars->damage.attacker || pvars->damage.hit_delay == 0) {
                    pvars->pulse.to[0] = 0xD2;
                    pvars->pulse.to[1] = 0xD2;
                    pvars->pulse.to[2] = 0xD2;
                    moby_hit_flash_start_front(moby, &pvars->pulse);
                    pvars->damage.health = pvars->damage.health - hit->damage;
                    vehicle_health_shown[0] = pvars->damage.health;
                    if (pvars->damage.health <= 0.0f) {
                        moby->behavior = 6;
                    }
                    pvars->damage.attacker = hit->attacker;
                    pvars->damage.hit_delay = 8;
                }
            }
        }
        moby->hit = 0xFF;
    } else {
        pvars->last_z = moby->position.z;
    }
    moby_colour_pulse_update(moby, &pvars->pulse);
}
/* localdecomp:end func_L24_003503F0 */

/* localdecomp:start func_L24_00350560 */
__asm__(".extern D_L24_001DD3D0, 4");
__asm__(".extern D_L24_001DD488, 4");
__asm__(".extern D_L24_001DD3E8, 4");
__asm__(".extern D_L24_001DD3EC, 4");
extern f32 museum_hover_scale;
extern f32 museum_hover_engine_power_step;
extern f32 museum_hover_board_distance;
extern s32 D_L24_001DD3EC;
extern void vehicle_l24_damage_update(struct Moby *);
extern void vehicle_init(void *);
extern s32 annihilator_v5_update(void *);
extern f32 jet_distance(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void vehicle_seat_hero(struct Moby *);
extern s32 vehicle_health_bar_draw(void);
extern void moby_set_state(void *, s32, s32);
extern s32 vehicle_drive(struct Moby *);
extern void vehicle_weapons_update(struct Moby *);
extern void vehicle_camera_end(void *);
extern void vehicle_unseat_hero(struct Moby *);
extern void vehicle_bob(struct Moby *);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

/* Main update of the rideable hover vehicle. The mode in moby+0x95 goes through: initialize,
   grow to full size, wait for the hero to board with triangle, start the camera, drive and shoot
   until triangle, dismount, and blow up. */
void hover_l24_vehicle_update(struct Moby *moby) {
    struct VehicleL24Vars *pvars;
    struct Hero *ratchet;
    struct Moby *other;
    s32 ready;
    s32 prompt_shown;
    f32 scale;

    pvars = moby->pvar;
    vehicle_l24_damage_update(moby);
    switch (moby->behavior) {
    case 0:
        vehicle_init(moby);
        break;
    case 1:
        ready = annihilator_v5_update(moby);
        scale = museum_hover_scale;
        moby->scale += (moby->pclass->scale * scale - moby->scale) * 0.060000002f;
        if (moby->pclass->scale * scale * 0.98f < moby->scale && ready != 0) {
            moby->scale = moby->pclass->scale * scale;
            moby_set_state(moby, 0, 2);
        }
        break;
    case 2:
        pvars->unk_154 -= museum_hover_engine_power_step * 1.2f;
        if (pvars->unk_154 < 0.0f) {
            pvars->unk_154 = 0.0f;
        }
        annihilator_v5_update(moby);
        ratchet = &hero;
        other = ratchet->ground_moby;
        if (other != 0 && other->oclass == 0xF51) {
            break;
        }
        if (jet_distance(moby, ratchet->body_moby) < museum_hover_board_distance && ratchet->state != 0x31) {
            prompt_shown = message_slot_show(0, 8, 0x855, 1, 0, 0, 0) != 0;
            if ((hero_pad->pressed & 0x10) && prompt_shown) {
                hero_change_state(0x31, 0);
                hero_anim_set(D_L24_001DD3EC, 0, 15.0f);
                vehicle_seat_hero(moby);
                ratchet->vehicle_moby = moby;
                ratchet->health2 = pvars->damage.health;
                ratchet->max_health = pvars->damage.max_health;
                hud_draw_callback_set(0, vehicle_health_bar_draw, 1);
                ratchet->body_moby->ray_coll = -1;
                moby_set_state(moby, 0, 3);
            }
        }
        break;
    case 3:
        pvars->unk_154 = museum_hover_engine_power_step * 1.2f;
        annihilator_v5_update(moby);
        vehicle_seat_hero(moby);
        vehicle_camera_update(moby, 1);
        moby_set_state(moby, 0, 4);
        break;
    case 4:
        pvars->unk_154 += museum_hover_engine_power_step * 1.2f;
        if (1.0f < pvars->unk_154) {
            pvars->unk_154 = 1.0f;
        }
        vehicle_drive(moby);
        vehicle_seat_hero(moby);
        if (hero_pad->pressed & 0x10) {
            moby_set_state(moby, 0, 5);
        } else {
            vehicle_weapons_update(moby);
        }
        break;
    case 5:
        pvars->unk_154 -= museum_hover_engine_power_step * 1.2f;
        if (pvars->unk_154 < 0.0f) {
            pvars->unk_154 = 0.0f;
        }
        vehicle_camera_end(moby);
        vehicle_unseat_hero(moby);
        annihilator_v5_update(moby);
        moby_set_state(moby, 0, 2);
        break;
    case 6:
        vehicle_camera_end(moby);
        blast_pieces_spawn(moby, &pvars->direction, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, -1, 1, 1, -1, 0, 0x1010001);
        vehicle_unseat_hero(moby);
        annihilator_v5_update(moby);
        moby_remove(moby);
        return;
    }
    timer_tick_short(&pvars->timer_166);
    timer_tick_short(&pvars->timer_168);
    timer_tick_short(&pvars->timer_16A);
    vehicle_bob(moby);
}
/* localdecomp:end func_L24_00350560 */

/* localdecomp:start func_L24_00350980 */
#include "vu0.h"
extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern void moby_play_sound(s32, s32, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);



/* Spawns a homing missile for the owner at the given position, aimed at the target with the
   given angles, speed and damage. If the line from the hero to the launch point is blocked it
   explodes at once and 0 is returned, else the moby. */
s32 homing_l24_missile_spawn(u8 *owner, void *position, s32 target, f32 start_yaw, f32 start_pitch, f32 target_height, f32 yaw, f32 pitch, f32 speed, f32 damage) {
    struct Moby *missile;
    struct HomingMissileVars *pvars;
    struct DamageRecord *record;
    f32 direction[4];
    f32 from[4];
    f32 velocity[4];

    missile = moby_spawn(0x15DB, 0x80);
    if (missile != 0) {
        pvars = missile->pvar;
        missile->update_dist = 0xFF;
        missile->draw_dist = 0xFF;
        missile->in_view = 1;
        missile->rotation.z = yaw;
        missile->rotation.y = pitch;
        missile->state = 0;
        pvars->owner = owner;
        *(vu0_q *)&missile->position = *(vu0_q *)position;
        pvars->length = speed;
        pvars->damage = damage;
        pvars->target_24 = 0;
        pvars->target_28 = 0;
        *(s32 *)&pvars->target_18 = target;
        missile->scale = missile->pclass->scale * 0.25f;
        if (target != 0) {
            pvars->oclass = ((struct Moby *)target)->oclass;
            record = moby_damage_record((void *)target);
            if (record != 0) {
                record->target_flags |= 0x80;
            }
            pvars->position = ((struct Moby *)target)->position;
            pvars->target_height = target_height;
            pvars->position.z = pvars->position.z + target_height;
        }
        pvars->start_yaw = start_yaw;
        pvars->start_pitch = start_pitch;
        pvars->timer = 0xD0;
        moby_update_bounds(missile);
        moby_play_sound(1, 0, missile);
        *(vu0_q *)velocity = 0;
        velocity[2] = 0.16000001f;
        *(vu0_q *)from = *(vu0_q *)&hero.body_moby->position;
        from[2] = ((vu0_v4 *) position)->z;
        if (coll_line(from, position, 0, pvars->owner, 0) != 0) {
            missile->class_byte = 2;
            *(vu0_q *)&missile->position = collision_hit_point;
            dir_from_angles(direction, pvars->length, missile->rotation.z, -missile->rotation.y);
            vec_reflect(velocity, direction, (f32 *)((u8 *)&collision_hit_point + 0x20));
            vec_set_length(velocity, velocity, 0.040000003f);
            blast_pieces_spawn(missile, velocity, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);

            moby_remove(missile);
            return 0;
        }
    }
    return (s32)missile;
}
/* localdecomp:end func_L24_00350980 */

/* localdecomp:start func_L24_00350C30 */
#include "vu0.h"
extern f32 angle_spring_step(f32, f32, f32 *, f32, f32, f32);
extern f32 lensq_cc2e8(void *);
extern f32 vec_length_xy(void *);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 timer_tick(void *);
extern u8 collision_result[];

typedef struct {
    f32 push[4];
    void *attacker;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 damage;
    s32 unk_20;
    u8 unk_24[0x30 - 0x24];
} HomingMissileDamageRecord;

/* Update of the homing missile: speeds up, steers toward where the target will be, leaves a
   smoke trail, and explodes when its path hits something or its lifetime ends. */
void homing_l24_missile_update(struct Moby *moby) {
    struct HomingMissileVars *pvars;
    struct Moby *target;
    struct DamageRecord *record;
    struct HomingMissileHit *hit;
    struct Moby *hit_moby;
    f32 *previous;
    f32 a_coef;
    f32 b_coef;
    f32 length_sq;
    f32 root;
    f32 r1;
    f32 r2;
    f32 time;
    s32 life;
    f32 v20[4];
    f32 rebound[4];
    f32 v40[4];
    f32 velocity[4];

    if (moby == 0) return;
    pvars = moby->pvar;
    if (pvars == 0) return;
    *(vu0_q *)rebound = 0;
    rebound[2] = 0.16000001f;
    moby->scale += (moby->pclass->scale - moby->scale) * 0.060000002f;
    pvars->length += (1.2f - pvars->length) * 0.120000005f * 1.44f;
    if (&pvars->target_18->bsphere != 0) {
        record = moby_damage_record(&pvars->target_18->bsphere);
        if (record != 0) {
            if (*(f32 *)record <= 0.0f) {
                pvars->target_18 = 0;
            }
        } else if (4.0f < vec_distance_xy(&pvars->target_18->position, pvars)) {
            pvars->target_18 = 0;
        }
    }
    if (pvars->timer < 0xCC) {
        target = &pvars->target_18->bsphere;
        if (target == 0 || target->oclass != pvars->oclass || target->state == 0xFE || target->state == 0xFD) {
            pvars->target_18 = 0;
            moby->rotation.z = angle_spring_step(moby->rotation.z, pvars->start_yaw, (f32 *)&pvars->target_24, 0.037699115f, 0.0f, 0.0f);
            moby->rotation.y = angle_spring_step(moby->rotation.y, pvars->start_pitch, (f32 *)&pvars->target_28, 0.037699115f, 0.0f, 0.0f);
        } else {
            f32 v60[4];
            f32 v70[4];
            f32 v80[4];
            f32 v90[4];
            vu0_q p;
            vu0_q a2;

            __asm__("lqc2 %0, %1" : "=j"(p) : "m"(moby->position));
            *(vu0_q *)v80 = *(vu0_q *)&target->position;
            v80[2] += pvars->target_height;
            vec_sub_ab(v70, v80, pvars);
            __asm__("lqc2 %0, %1" : "=j"(a2) : "m"(*(vu0_v4 *)v80));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(a2) : "j"(a2), "j"(p));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)v60) : "j"(a2));
            *(vu0_q *)&pvars->position = *(vu0_q *)v80;
            length_sq = lensq_cc2e8(v70);
            b_coef = (v70[0] * v60[0] + v70[1] * v60[1] + v70[2] * v60[2]) * -2.0f;
            a_coef = pvars->length * pvars->length - length_sq;
            length_sq = lensq_cc2e8(v60);
            root = sqrt_asm(b_coef * b_coef - a_coef * 4.0f * -length_sq);
            r1 = (-b_coef + root) / (a_coef + a_coef);
            r2 = (-b_coef - root) / (a_coef + a_coef);
            if (0.0f < r1 && 0.0f < r2) {
                time = (r2 < r1) ? r1 : r2;
            } else if (0.0f < r1) {
                time = r1;
            } else if (0.0f < r2) {
                time = r2;
            } else {
                time = -1.0f;
            }
            if (0.0f < time) {
                vec_scale(v90, v70, time);
                vec_add_ab(v90, v90, v60);
                moby->rotation.z = angle_spring_step(moby->rotation.z, fast_atan2(v90[0], v90[1]), (f32 *)&pvars->target_24, 0.037699115f, 0.0f, 0.0f);
                moby->rotation.y = angle_spring_step(moby->rotation.y, -fast_atan2(vec_length_xy(v90), v90[2]), &pvars->target_28, 0.037699115f, 0.0f, 0.0f);
            }
        }
    } else {
        if (&pvars->target_18->bsphere != 0) {
            pvars->position = pvars->target_18->position;
        }
    }
    dir_from_angles(velocity, pvars->length, moby->rotation.z, -moby->rotation.y);
    {
    {
        f32 v60[4];
        f32 v70[4];

        *(vu0_q *)v70 = 0;
        v70[0] = rand_range(-1.0f, 1.0f);
        v70[1] = rand_range(-1.0f, 1.0f);
        v70[2] = rand_range(-1.0f, 1.0f);
        *(vu0_q *)v60 = *(vu0_q *)v70;
        vec_set_length(v60, v60, rand_range(0.1f, 0.2f) * 0.020000001f);
        vec_set_length(v40, velocity, -rand_range(0.002f, 0.020000001f));
        vec_add_ba(v60, v60, v40);
        vec_set_length(v40, velocity, rand_range(0.0f, 1.0f) * pvars->length);
        vec_add_ba(v40, v40, &moby->position);
        life = (rand_int(0x1C, 0x28) * 5 + 2) / 6;
        particle_spawn_smoke_puff(v40, v60, 0x6F00AFFF, 0x100000FF, life, 0x28, rand_int(0x28, 0x46), 1);
    }
    }
    previous = v20;
    *(vu0_q *)previous = *(vu0_q *)&moby->position;
    vec_add_ab(&moby->position, &moby->position, velocity);
    if (moby->position.x < 0.0f || moby->position.y < 0.0f || moby->position.z < 0.0f) {
        moby_remove(moby);
        return;
    }
    {
        HomingMissileDamageRecord q;

        q.attacker = moby;
        q.flags = 0x01030000;
        q.damage = pvars->damage;
        q.unk_20 = 1;
        *(vu0_q *)q.push = *(vu0_q *)velocity;
        set_vector_length_xy(q.push, q.push, 1.0f);
        q.push[2] = 1.0f;
        q.push[3] = 5627.925f;
        q.unk_18 = 3;
        q.unk_19 = 3;
        q.oclass = moby->oclass;
        if (coll_line(previous, &moby->position, 0, pvars->owner, &q) != 0) {
            hit = collision_result;
            hit_moby = hit->touched;
            if (hit_moby != 0) {
                if (hit_moby == hero.body_moby) return;
                if (hit_moby == pvars->owner) return;
                if (hit_moby->oclass == 0x15DB) return;
                if (hit_moby->oclass == 0) return;
                moby->class_byte = 2;
                moby->position = hit->position;
                vec_reflect(rebound, velocity, &hit->unk_40.x);
                vec_set_length(rebound, rebound, 0.040000003f);
                blast_pieces_spawn(moby, rebound, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                moby_remove(moby);
            } else {
                if (hit->unk_1C <= 0) return;
                moby->class_byte = 1;
                moby->position = hit->position;
                vec_reflect(rebound, velocity, &hit->unk_40.x);
                vec_set_length(rebound, rebound, 0.040000003f);
                blast_pieces_spawn(moby, rebound, 0, 0.0f, pvars->damage, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                moby_remove(moby);
            }
        } else if (timer_tick(&pvars->timer) != 0 || 300.0f < vec_distance_xy(&moby->position, &hero.body_moby->position)) {
            moby_remove(moby);
        }
    }
}
/* localdecomp:end func_L24_00350C30 */

/* localdecomp:start func_L24_00351448 */

/* Spawns a lobbed shell with the given position, owner, velocity, gravity, damage, push, two
   damage record bytes and scale. Returns the moby, or 0. */
s32 lobbed_shell_spawn(void *position, void *owner, void *velocity, f32 gravity, f32 damage, f32 push, s32 damage_b18, s32 damage_b19, f32 scale) {
    struct Moby *shell = moby_spawn(0x15E2, 0x80);
    struct LobbedShellL24Vars *pvars;
    f32 *v = velocity;

    if (shell != 0) {
        shell->update_dist = 0xFF;
        shell->draw_dist = 0xFF;
        shell->in_view = 1;
        shell->state = 0;
        pvars = shell->pvar;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        *(vu0_q *)&shell->position = *(vu0_q *)position;
        shell->rotation.z = fast_atan2(v[0], v[1]);
        shell->rotation.y = -fast_atan2(vec_length_xy(v), v[2]);
        *(s32 *)&shell->rotation.x = 0;
        pvars->owner = owner;
        pvars->damage = damage;
        pvars->damage_b18 = damage_b18;
        pvars->damage_b19 = damage_b19;
        pvars->push = push;
        pvars->unk_18 = gravity * 0.00040000002f;
        shell->scale = shell->pclass->scale * scale;
        pvars->scale = scale;
        shell->state = 0;
        moby_play_sound(0, 0, shell);
        moby_update_bounds(shell);
    }
    return (s32)shell;
}
/* localdecomp:end func_L24_00351448 */

/* localdecomp:start func_L24_003515A8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 direction;
    /* 0x10 */ void *obj;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} LobbedShellDamageRecord;
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern void ball_damage(void *, s32, void *, void *, f32);

/* Update of the lobbed shell: flies under gravity with a smoke trail and explodes with area
   damage when it hits something; it is removed if it leaves the level bounds. */
void lobbed_shell_update(struct Moby *moby) {
    vu0_v4 p20;
    vu0_v4 previous;
    u8 *position = &moby->position;
    struct LobbedShellVars *pvars;
    f32 size;
    vu0_v4 work;
    vu0_v4 smoke_velocity;
    vu0_v4 r60;

    previous = p20 = moby->position;
    pvars = moby->pvar;
    if (moby->state == 0) {
        {
            s32 n;

            *(vu0_q *)&r60 = 0;
            r60.x = rand_range(-1.0f, 1.0f);
            r60.y = rand_range(-1.0f, 1.0f);
            r60.z = rand_range(-1.0f, 1.0f);
            smoke_velocity = r60;
            vec_set_length(&smoke_velocity, &smoke_velocity, rand_range(0.1f, 0.2f) * 0.020000001f);
            vec_set_length(&work, pvars, -rand_range(0.002f, 0.020000001f));
            vec_add_ba(&smoke_velocity, &smoke_velocity, &work);
            vec_scale((f32 *)&work, pvars, rand_range(0.0f, 1.0f));
            vec_add_ab(&work, &work, position);
            n = (rand_int(0x1C, 0x28) * 5 + 2) / 6;
            particle_spawn_smoke_puff(&work, &smoke_velocity, 0x6F00AFFF, 0x100000FF, n, 0x28, rand_int(0x28, 0x46), 1);
        }
        vec_add_ba(position, position, pvars);
        moby->rotation.z = fast_atan2(pvars->direction.x, pvars->direction.y);
        moby->rotation.y = -fast_atan2(vec_length_xy(pvars), pvars->direction.z);
        moby_offset_along_gravity(moby, pvars, pvars, pvars->unk_18);
        {
            ((LobbedShellDamageRecord *)&work)->obj = moby;
            ((LobbedShellDamageRecord *)&work)->unk_14 = 0x10001;
            ((LobbedShellDamageRecord *)&work)->unk_1C = pvars->unk_20;
            ((LobbedShellDamageRecord *)&work)->unk_20 = 1;
            ((LobbedShellDamageRecord *)&work)->direction = pvars->direction;
            vec_set_length(&((LobbedShellDamageRecord *)&work)->direction, &((LobbedShellDamageRecord *)&work)->direction, pvars->unk_24);
            ((LobbedShellDamageRecord *)&work)->direction.w = 5627.925f;
            ((LobbedShellDamageRecord *)&work)->unk_18 = pvars->unk_28;
            ((LobbedShellDamageRecord *)&work)->unk_19 = pvars->unk_2C;
            ((LobbedShellDamageRecord *)&work)->oclass = moby->oclass;
            if (coll_line(&previous, position, 0, pvars->unk_10, &work) != 0
                || coll_sphere_push(position, 0, pvars->unk_10, 0.2f) != 0) {
                moby_play_sound(0, 0, moby);
                size = pvars->scale;
                blast_pieces_spawn(moby, pvars, 0, 0.0f, 0.0f, (s32)(size * 5.0f), (s32)(size * 4.0f), (s32)(size * 10.0f),
                                  size * 4.0f, size + size, 9.0f, pvars->scale, size * 15.0f, -1, 1, 1, -1, 0, 0x1010001);
                ball_damage(position, 0x10, pvars->unk_10, &work, pvars->scale * 4.0f);
                moby_remove(moby);
                return;
            }
        }
    }
    if (moby->position.x < 2.0f || 1021.0f < moby->position.x
        || moby->position.y < 2.0f || 1021.0f < moby->position.y
        || moby->position.z < 2.0f || 1021.0f < moby->position.z) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L24_003515A8 */
