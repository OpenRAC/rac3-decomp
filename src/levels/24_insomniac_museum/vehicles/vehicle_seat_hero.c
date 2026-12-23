#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001e2180.h"

/* localdecomp:start func_L24_0034F040 */
#include "vu0.h"
typedef struct {
    u8 p0[0x80];
    vu0_q position;
    vu0_q rotation;
    u8 pA0[0x30];
    vu0_q xD0;
    u8 pE0[0x108 - 0xE0];
    f32 x108;
    u8 p10C[0x19E0 - 0x10C];
    s32 x19E0;
    s16 x19E4;
    u8 p19E6[0x25C0 - 0x19E6];
    u8 *moby;
    u8 p25C4[0x25E5 - 0x25C4];
    u8 x25E5;
} VehicleRiderHero;
extern VehicleRiderHero hero;

/* Carries the hero on the vehicle: copies its position and rotation to the hero moby and the
   hero's own copies. */
void vehicle_seat_hero(u8 *moby) {
    VehicleRiderHero *ratchet = &hero;
    *(vu0_q *)(ratchet->moby + 0x10) = *(vu0_q *)(moby + 0x10);
    ratchet->position = *(vu0_q *)(ratchet->moby + 0x10);
    *(vu0_q *)(ratchet->moby + 0xF0) = *(vu0_q *)(moby + 0xF0);
    ratchet->rotation = *(vu0_q *)(ratchet->moby + 0xF0);
    ratchet->xD0 = *(vu0_q *)(moby + 0x10);
}
/* localdecomp:end func_L24_0034F040 */

/* localdecomp:start func_L24_0034F080 */
#include "vu0.h"
typedef struct {
    vu0_q x0;
    u8 p10[0x2540 - 0x10];
    u8 *moby;
} VehicleDismountHero;
extern VehicleDismountHero hero_position;
extern vu0_q D_L24_001E21A0;
extern vu0_q collision_hit_point;
extern s32 hud_draw_callback_set(s32, s32, s32);
extern s32 hero_change_state(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Puts the hero off the vehicle: returns it to normal control and places it 2.5 units to one
   side, pulled back if a wall is in the way. */
void vehicle_unseat_hero(u8 *moby) {
    VehicleRiderHero *ratchet;
    f32 exit_position[4];
    vu0_q a, c, r;

    hud_draw_callback_set(0, 0, 1);
    ratchet = &hero;
    ratchet->x25E5 = 0;
    hero_change_state(0, 1);
    *(vu0_q *)exit_position = D_L24_001E21A0;
    ratchet->x19E4 = -1;
    ratchet->x108 = 0.20000002f;
    ratchet->x19E0 = 0;
    exit_position[2] = 0.0f;
    vec_set_length(exit_position, exit_position, 2.5f);
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(moby + 0x10)));
    *(s32 *)(moby + 0x98) = 0;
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
    hero_position.x0 = *(vu0_q *)exit_position;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    *(s32 *)(hero_position.moby + 0x9C) = 0;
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
extern s32 vehicle_hover_physics(u8 *);
extern void vehicle_camera_update(void *, s32);
extern u8 *hero_pad;
extern vu0_q D_L24_001E21A0;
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

typedef struct {
    u8 p0[0x100];
    f32 x100;
    f32 x104;
    f32 x108;
    f32 x10C;
    u8 p110[0x118 - 0x110];
    f32 x118;
    u8 p11C[0x140 - 0x11C];
    f32 yaw;
    f32 yaw_speed;
    f32 pitch;
    f32 pitch_speed;
    u8 p150[0x1A0 - 0x150];
    u8 *watched;
} HoverVehicleDriveVars;

typedef struct {
    u8 p0[0x100];
    f32 x100;
    f32 x104;
    f32 x108;
    f32 x10C;
} VehiclePadSticks;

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
s32 vehicle_drive(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    HoverVehicleDriveVars *pvars = *(HoverVehicleDriveVars **)(moby + 0x68);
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
    VehiclePadSticks *pad;
    s32 grounded;

    pvars->x118 = pvars->x118 * museum_hover_lean_keep;
    pvars->yaw_speed = pvars->yaw_speed * museum_hover_turn_keep;
    z_velocity = pvars->x108 * museum_hover_vertical_keep;
    side_input = 0.0f;
    vec_scale(&pvars->x100, &pvars->x100, museum_hover_velocity_keep);
    pvars->x108 = z_velocity;
    turn_input = 0.0f;
    pitch_input = 0.0f;
    forward_input = 0.0f;
    watched = pvars->watched;
    if (watched == 0 || watched[0x20] == 0xFE || watched[0x20] == 0xFD) {
        pvars->watched = 0;
        pad = (VehiclePadSticks *)hero_pad;
        forward_input = -pad->x10C;
        side_input = -pad->x108;
        pitch_input = -(pad->x104 - 0.25f);
        turn_input = pad->x100;
        side_input *= museum_hover_side_accel * 0.00040000002f;
        forward_input *= museum_hover_forward_accel * 0.00040000002f;
        turn_input *= museum_hover_turn_accel * 0.017453292f * 0.00040000002f;
    }
    velocity_yaw = fast_atan2(pvars->x100, pvars->x104);
    pvars->yaw_speed = angle_add(pvars->yaw_speed, turn_input);
    target_pitch = 0.0f;
    if (pitch_input < 0.0f) {
        target_pitch = museum_hover_pitch_up_angle * 0.017453292f * pitch_input;
    } else if (0.0f < pitch_input) {
        target_pitch = museum_hover_pitch_down_angle * 0.017453292f * pitch_input;
    }
    angle_approach(&pvars->pitch, &pvars->pitch_speed, 0, target_pitch, museum_hover_angle_accel * 0.017453292f * 0.00040000002f, museum_hover_angle_accel * 0.017453292f * 0.00040000002f, museum_hover_angle_max_speed * 0.017453292f * 0.020000001f);
    {
        f32 lim = museum_hover_turn_max_speed * 0.017453292f * 0.020000001f;
        if (lim < pvars->yaw_speed) {
            pvars->yaw_speed = lim;
        } else if (pvars->yaw_speed < -lim) {
            pvars->yaw_speed = -lim;
        }
    }
    moby_yaw_turn_towards(moby, &pvars->x118, velocity_yaw, museum_hover_angle_accel * 0.017453292f * 0.00040000002f, museum_hover_lean_damping * 1.44f, museum_hover_angle_max_speed * 0.017453292f * 0.020000001f);
    pvars->yaw = angle_add(pvars->yaw, pvars->yaw_speed);
    pvars->yaw = angle_sub(pvars->yaw, pvars->x118);
    thrust[0] = forward_input;
    thrust[1] = side_input;
    thrust[2] = 0.0f;
    vec_rotate_by_matrix(thrust, thrust, &D_L24_001E21A0);
    thrust[2] = 0.0f;
    vadd2_34F1B8(&pvars->x100, t, &pvars->x100, thrust);
    func_L01_0040E728(&pvars->x100, &pvars->x100, museum_hover_max_speed * 0.020000001f);
    vadd2_34F1B8(moby + 0x10, t, moby + 0x10, &pvars->x100);
    grounded = vehicle_hover_physics(moby);
    vehicle_camera_update(moby, 0);
    return grounded;
}
/* localdecomp:end func_L24_0034F1B8 */

LINKER_REMNANT("asm/levels", func_L24_0034F4D8);

/* localdecomp:start func_L24_0034F4E0 */
#include "vu0.h"
extern f32 angle_add(f32, f32);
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
void vehicle_bob(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase;
    f32 z;
    f32 phase_step;
    f32 old_phase;
    f32 amplitude;
    f32 wobble_accel;
    f32 wobble_speed;

    phase_step = museum_hover_bob_rate * 0.017453292f * 0.020000001f;
    z = *(f32 *)(moby + 0x18);
    phase_step = phase_step * *(f32 *)(pvars + 0x154);
    old_phase = *(f32 *)(pvars + 0x130);
    *(f32 *)(pvars + 0x150) = z;
    phase = angle_add(old_phase, phase_step);
    *(f32 *)(pvars + 0x130) = phase;
    phase = fast_sin(phase);
    wobble_accel = museum_hover_wobble_accel * 0.017453292f * 0.020000001f;
    wobble_speed = museum_hover_wobble_max_speed * 0.017453292f * 0.020000001f;
    amplitude = museum_hover_wobble_angle * 0.017453292f;
    *(f32 *)(pvars + 0x134) = phase * museum_hover_bob_height * *(f32 *)(pvars + 0x154);
    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x134) * *(f32 *)(pvars + 0x154);
    moby_wobble(moby, pvars + 0x138, pvars + 0x13C, amplitude, wobble_accel * *(f32 *)(pvars + 0x154), wobble_speed * *(f32 *)(pvars + 0x154));
    vec_add_ab(moby + 0xF0, moby + 0xF0, pvars + 0x120);
}
/* localdecomp:end func_L24_0034F4E0 */

/* localdecomp:start func_L24_0034F5D8 */
#include "vu0.h"
extern u8 *targetable_moby_list[];
extern u8 *moby_damage_record(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);

/* Picks the lock-on target: among live targetable mobys within range and within the yaw and
   pitch limits of the aim angles, with a clear line of sight, returns the one with the best
   angle and distance score, or 0. */
u8 *lock_on_target_find(f32 *origin, f32 *aim, f32 yaw_max, f32 pitch_max, f32 range) {
    s32 i;
    u8 *moby;
    u8 *record;
    u8 *best;
    f32 best_score;
    f32 distance;
    f32 angle;
    f32 score;
    f32 aim_point[4];

    best = 0;
    best_score = 1e9f;
    for (i = 0; (moby = targetable_moby_list[i]) != 0; i++) {
        if (*(s16 *)(moby + 0x32) == 0) continue;
        if (*(u8 *)(moby + 0x31) == 0) continue;
        record = moby_damage_record(moby);
        if (record == 0) continue;
        if (*(f32 *)record < 0.0f) continue;
        if (moby == 0) continue;
        if (*(u8 **)(moby + 0x24) == 0) continue;
        if (*(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 5) continue;
        distance = vec_distance_xy(origin, moby + 0x10);
        if (!(distance < range)) continue;
        *(vu0_q *)aim_point = *(vu0_q *)(moby + 0x10);
        aim_point[2] = aim_point[2] + (*(f32 *)(record + 0x10) + 0.1f);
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
extern u8 *moby_damage_record(void *);
extern u8 *lock_on_target_find(f32 *, f32 *, f32, f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *hero_pad;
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
void vehicle_lock_on_update(u8 *moby) {
    u8 *pvars;
    u8 *target;
    u8 *found;
    u8 *record;
    u8 view_matrix[0x30];
    u8 view_matrix_inverse[0x40];
    f32 point[4];
    f32 muzzle[4];
    f32 distance_factor;

    *(s32 *)(moby + 0x98) = 0;
    pvars = *(u8 **)(moby + 0x68);
    copy_matrix_rows3(view_matrix, D_L24_001E2040);
    matrix_transpose_rotation(view_matrix_inverse, view_matrix);
    if ((*(s32 *)(hero_pad + 0x1A0) & 0xC3) == 0) {
        if (timer_tick_short(pvars + 0x164) != 0 || *(u8 **)(pvars + 0x15C) == 0 || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFE
            || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFD || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x31) == 0) {
            *(u8 **)(pvars + 0x15C) = 0;
            *(f32 *)(pvars + 0x160) = 0.0f;
        }
        *(vu0_q *)point = D_L24_001E2190;
        point[1] = 0.0f;
        moby_point_position(moby, 2, muzzle);
        found = lock_on_target_find(muzzle, point, museum_hover_lock_yaw_max, museum_hover_lock_pitch_max, museum_hover_lock_range);
        if ((found != 0 && *(u8 **)(pvars + 0x15C) == 0) || *(u8 **)(pvars + 0x15C) == 0 || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFE
            || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFD || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x31) == 0) {
            *(f32 *)(pvars + 0x160) = 0.0f;
            *(s16 *)(pvars + 0x164) = 0x11;
            *(u8 **)(pvars + 0x15C) = found;
            record = moby_damage_record(found);
            if (record != 0) {
                *(f32 *)(pvars + 0x160) = *(f32 *)(record + 0x10);
            }
        }
        if (*(u8 **)(pvars + 0x15C) != 0 && timer_tick_short(pvars + 0x168) != 0) {
            target = *(u8 **)(pvars + 0x15C);
            if (target == 0 || *(u8 *)(target + 0x20) == 0xFE || *(u8 *)(target + 0x20) == 0xFD) {
                *(u8 **)(pvars + 0x15C) = 0;
                *(f32 *)(pvars + 0x160) = 0.0f;
            } else {
                distance_factor = vec_distance(camera_position, target + 0x10) / 150.0f;
                *(vu0_q *)point = *(vu0_q *)(*(u8 **)(pvars + 0x15C) + 0x10);
                point[2] = point[2] + *(f32 *)(pvars + 0x160);
                *(vu0_q *)(pvars + 0x170) = *(vu0_q *)point;
                reticle_marker_add(0, moby, 0xFF0FFF0F, point, 0x23, -1, 4, fabs_asm(0.9f - distance_factor * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
}
/* localdecomp:end func_L24_0034F828 */

/* localdecomp:start func_L24_0034FA98 */
#include "vu0.h"
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 homing_l24_missile_spawn(u8 *, void *, s32, f32, f32, f32, f32, f32, f32, f32);
__asm__(".extern D_L24_001DD4B0, 4");
__asm__(".extern D_L24_001DD498, 2");
extern f32 museum_hover_missile_damage;
extern s16 museum_hover_missile_cooldown;

/* Fires a homing missile from the vehicle's muzzle at the locked target and starts the fire
   cooldown. */
void vehicle_fire_missile(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle[4];
    f32 aim[4];
    f32 boost[4];
    f32 angles[4];
    u8 m1[0x30];
    u8 m2[0x40];
    f32 local_velocity[4];

    *(vu0_q *)aim = 0;
    qzero(angles);
    angles[2] = angle_add(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8));
    angles[1] = *(f32 *)(pvars + 0x148);
    dir_from_angles(aim, 1.0f, angle_add(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8)), -*(f32 *)(pvars + 0x148));
    vec_scale(boost, pvars + 0x100, 3.0f);
    vec_add_ab(aim, aim, boost);
    moby_point_position(moby, 2, muzzle);
    mat3_from_euler_vu0(m1, angles);
    matrix_transpose_rotation(m2, m1);
    vec4_transform(local_velocity, pvars + 0x100, m2);
    if (homing_l24_missile_spawn(moby, muzzle, *(s32 *)(pvars + 0x15C), angles[2], angles[1], *(f32 *)(pvars + 0x160), angles[2], angles[1], local_velocity[0], museum_hover_missile_damage) != 0) {
        *(s16 *)(pvars + 0x168) = (museum_hover_missile_cooldown * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L24_0034FA98 */

/* localdecomp:start func_L24_0034FBE8 */
#include "vu0.h"
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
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
void vehicle_fire_shell(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle[4];
    f32 velocity[4];
    f32 angles[4];
    f32 speed;

    *(vu0_q *)velocity = 0;
    qzero(angles);
    angles[2] = angle_add(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8));
    angles[1] = *(f32 *)(pvars + 0x148);
    speed = museum_hover_shell_speed * 0.020000001f;
    dir_from_angles(velocity, speed, angle_add(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8)), -*(f32 *)(pvars + 0x148));
    vec_add_ab(velocity, velocity, pvars + 0x100);
    moby_point_position(moby, 2, muzzle);
    if (lobbed_shell_spawn(muzzle, moby, velocity, museum_hover_shell_gravity, museum_hover_shell_damage, 2.0f, 2, 3, 2.0f) != 0) {
        *(s16 *)(pvars + 0x168) = (museum_hover_shell_cooldown * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L24_0034FBE8 */

/* localdecomp:start func_L24_0034FCF8 */
typedef int u128_t __attribute__((mode(TI)));
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(f32 *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);

/* Line collision test from a1 to a2 that carries damage: fills a damage record with a push along
   the moby's facing (or its velocity) and returns the result of coll_line. */
s32 damage_line_test(u8 *moby, void *from, void *to, void *damage_type, s32 b0, s32 b1, s32 coll_flags, f32 damage, f32 push_scale) {
    f32 push[4];
    u8 record[0x30];

    if (*(u16 *)(moby + 0x34) & 0x100) {
        *(u128_t *)push = *(u128_t *)(moby + 0xC0);
    } else {
        push[0] = fast_cos(*(f32 *)(moby + 0xF8));
        push[1] = fast_sin(*(f32 *)(moby + 0xF8));
        push[2] = 0.0f;
    }
    vec_scale(push, push, push_scale);
    push[2] = 1.0f;
    push[3] = 5627.925f;
    damage_info_fill(record, moby, (s32)damage_type, damage, push);
    record[0x18] = b0;
    record[0x19] = b1;
    *(u16 *)(record + 0x1A) = *(u16 *)(moby + 0xAA);
    return coll_line(from, to, coll_flags, moby, record);
}
/* localdecomp:end func_L24_0034FCF8 */

/* localdecomp:start func_L24_0034FE28 */
#include "vu0.h"
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 damage_line_test(u8 *, void *, void *, void *, s32, s32, s32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern u8 *particle_spawn_tuned_puff(void *, void *, f32, u8);
extern void vec_scale(f32 *, void *, f32);
extern void vec_jitter(f32 *, f32);
extern f32 rand_range(f32, f32);
extern vu0_q collision_hit_point;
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
void vehicle_flamethrower_fire(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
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
    u8 *particle;
    u8 *impact;
    s32 i;
    vu0_q acc;

    moby_joint_matrix(moby, 2, joint_matrix);
    *(vu0_q *)direction = *(vu0_q *)joint_matrix;
    moby_point_position(moby, 2, nozzle);
    vec_set_length(reach, direction, museum_hover_flame_reach);
    length = museum_hover_flame_reach;
    vec_set_length(particle_velocity, direction, museum_hover_flame_speed * 0.020000001f);
    vec_add_ba(particle_velocity, particle_velocity, pvars + 0x100);
    ball_damage_pushed(moby, nozzle, 0.3f, 0x8110000, museum_hover_flame_damage, 1.0f, 9, 1, 0);
    vec_add_ab(point, reach, nozzle);
    ball_damage_pushed(moby, point, 0.6f, 0x8110000, museum_hover_flame_damage, 1.0f, 9, 1, 0);
    if (((s32 (*)(u8 *, void *, void *, s32, s32, s32, s32, f32, f32))damage_line_test)(moby, nozzle, point, 0x8110000, 9, 1, 0, museum_hover_flame_damage, 1.0f) != 0) {
        *(vu0_q *)reach = collision_hit_point;
        length = vec_distance_xy(nozzle, reach);
        impact = particle_spawn_tuned_puff(reach, &zero_vector_phoenix_attack, 0.2f, 0);
        if (impact != 0) {
            *(f32 *)(impact + 0xC) *= 4.0f;
        }
    }
    vec_scale(step, particle_velocity, 1.0f / (f32)museum_hover_flame_particle_count);
    for (i = 0; i < museum_hover_flame_particle_count; i++) {
        vec_jitter(nozzle, (f32)i * 0.02f);
        particle = particle_spawn_tuned_puff(nozzle, particle_velocity, length, i);
        if (particle != 0) {
            *(s16 *)(particle + 0xA) = (s32)(length / (museum_hover_flame_speed * 0.020000001f)) + 6;
            particle[0x3D] = particle[0xA];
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
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 throw_landing_find(f32, void *, void *, void *, void *, void *, s32, s32);
__asm__(".extern D_L24_001DD4D8, 4");
__asm__(".extern D_L24_001DD4DC, 4");
extern f32 museum_hover_shell_speed;
extern f32 museum_hover_shell_gravity;

/* Predicts where a lobbed shell fired now would land, storing the point in the pvars for the
   marker and camera; pvars+0x1A4 says whether one was found. */
void vehicle_aim_shell(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle[4];
    f32 velocity[4];
    f32 angles[4];
    f32 speed;

    *(u128_t *)velocity = 0;
    qzero(angles);
    angles[2] = angle_add(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8));
    angles[1] = *(f32 *)(pvars + 0x148);
    speed = museum_hover_shell_speed * 0.020000001f;
    dir_from_angles(velocity, speed, angle_add(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8)), -*(f32 *)(pvars + 0x148));
    vec_add_ba(velocity, velocity, pvars + 0x100);
    moby_point_position(moby, 2, muzzle);
    pvars[0x1A4] = throw_landing_find(museum_hover_shell_gravity * 0.00040000002f, muzzle, velocity, pvars + 0x170, pvars + 0x180, moby, 0, 0);
}
/* localdecomp:end func_L24_00350190 */

/* localdecomp:start func_L24_00350288 */
extern void vehicle_lock_on_update(u8 *);
extern void vehicle_fire_missile(u8 *);
extern void vehicle_flamethrower_fire(void *);
extern void vehicle_fire_shell(u8 *);
extern void vehicle_aim_shell(u8 *);
extern void vehicle_aim_marker_draw(void *);
extern void draw_callback_add(void *, void *);
extern u8 *hero_pad;

/* Weapon controls of the vehicle while it is ridden: circle or R1 fires a missile, cross or R2
   the flame stream, holding square or L2 aims a lobbed shell and releasing fires it. */
void vehicle_weapons_update(u8 *moby) {
    u8 *pvars;

    *(s32 *)(moby + 0x98) = 0;
    pvars = *(u8 **)(moby + 0x68);
    vehicle_lock_on_update(moby);
    if ((*(s32 *)(hero_pad + 0x1A0) & 0x28) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        vehicle_fire_missile(moby);
    } else if ((*(s32 *)(hero_pad + 0x1A0) & 0x42) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        vehicle_flamethrower_fire(moby);
    } else if ((*(s32 *)(hero_pad + 0x1A8) & 0x81) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        vehicle_fire_shell(moby);
    } else if ((*(s32 *)(hero_pad + 0x1A0) & 0x81) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        vehicle_aim_shell(moby);
        draw_callback_add(vehicle_aim_marker_draw, moby);
    } else if ((*(s32 *)(hero_pad + 0x1A4) & 4) == 0 || *(s16 *)(pvars + 0x168) != 0 || !(*(f32 *)(pvars + 0x148) < -0.6981317f)) {
        pvars[0x1A4] = 0;
    } else if (*(u8 **)(pvars + 0x1A0) != 0 && (*(u8 **)(pvars + 0x1A0))[0x20] != 0xFE && (*(u8 **)(pvars + 0x1A0))[0x20] != 0xFD) {
        pvars[0x1A4] = 0;
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
}
/* localdecomp:end func_L24_00350288 */

/* localdecomp:start func_L24_003503F0 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern u8 camera_transform_museum[];
extern f32 vehicle_health_shown[];

/* Damage handling of the vehicle: flashes and subtracts health for each new hit, and sets mode 6
   (destroyed) when health runs out. */
void vehicle_l24_damage_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;
    s32 attacker_class;

    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_museum, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (moby[0x95] != 0) {
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x150);
        hit = (u8 *)damage_queue_get(moby, 1, 0);
        if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
            attacker = *(u8 **)(hit + 0x20);
            attacker_class = *(s16 *)(attacker + 0xAA);
            if (attacker_class != 0x15D4 && attacker_class != 0) {
                if (attacker != *(u8 **)(pvars + 0x48) || *(s16 *)(pvars + 0x36) == 0) {
                    pvars[0x77] = 0xD2;
                    pvars[0x78] = 0xD2;
                    pvars[0x79] = 0xD2;
                    moby_hit_flash_start_front(moby, pvars + 0x70);
                    *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - *(f32 *)(hit + 0x2C);
                    vehicle_health_shown[0] = *(f32 *)(pvars + 0x30);
                    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                        moby[0x95] = 6;
                    }
                    *(u8 **)(pvars + 0x48) = *(u8 **)(hit + 0x20);
                    *(s16 *)(pvars + 0x36) = 8;
                }
            }
        }
        moby[0xA8] = 0xFF;
    } else {
        *(f32 *)(pvars + 0x150) = *(f32 *)(moby + 0x18);
    }
    moby_colour_pulse_update(moby, pvars + 0x70);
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
extern void vehicle_l24_damage_update(u8 *);
extern void vehicle_init(void *);
extern s32 annihilator_v5_update(void *);
extern f32 jet_distance(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void vehicle_seat_hero(u8 *);
extern s32 vehicle_health_bar_draw(void);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_camera_update(void *, s32);
extern s32 vehicle_drive(void *);
extern void vehicle_weapons_update(u8 *);
extern void vehicle_camera_end(void *);
extern void vehicle_unseat_hero(u8 *);
extern void vehicle_bob(u8 *);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

/* Main update of the rideable hover vehicle. The mode in moby+0x95 goes through: initialize,
   grow to full size, wait for the hero to board with triangle, start the camera, drive and shoot
   until triangle, dismount, and blow up. */
void hover_l24_vehicle_update(u8 *moby) {
    u8 *pvars;
    u8 *ratchet;
    u8 *other;
    s32 ready;
    s32 prompt_shown;
    f32 scale;

    pvars = *(u8 **)(moby + 0x68);
    vehicle_l24_damage_update(moby);
    switch (moby[0x95]) {
    case 0:
        vehicle_init(moby);
        break;
    case 1:
        ready = annihilator_v5_update(moby);
        scale = museum_hover_scale;
        *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale - *(f32 *)(moby + 0x2C)) * 0.060000002f;
        if (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale * 0.98f < *(f32 *)(moby + 0x2C) && ready != 0) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale;
            moby_set_state(moby, 0, 2);
        }
        break;
    case 2:
        *(f32 *)(pvars + 0x154) -= museum_hover_engine_power_step * 1.2f;
        if (*(f32 *)(pvars + 0x154) < 0.0f) {
            *(f32 *)(pvars + 0x154) = 0.0f;
        }
        annihilator_v5_update(moby);
        ratchet = (u8 *)&hero;
        other = *(u8 **)(ratchet + 0x35C);
        if (other != 0 && *(s16 *)(other + 0xAA) == 0xF51) {
            break;
        }
        if (jet_distance(moby, *(u8 **)(ratchet + 0x25C0)) < museum_hover_board_distance && *(s32 *)(ratchet + 0x25C4) != 0x31) {
            prompt_shown = message_slot_show(0, 8, 0x855, 1, 0, 0, 0) != 0;
            if ((*(s32 *)(hero_pad + 0x1A4) & 0x10) && prompt_shown) {
                hero_change_state(0x31, 0);
                hero_anim_set(D_L24_001DD3EC, 0, 15.0f);
                vehicle_seat_hero(moby);
                *(u8 **)(ratchet + 0x19E0) = moby;
                *(f32 *)(ratchet + 0x19EC) = *(f32 *)(pvars + 0x30);
                *(f32 *)(ratchet + 0x19F0) = *(s16 *)(pvars + 0x34);
                hud_draw_callback_set(0, (s32)vehicle_health_bar_draw, 1);
                *(s32 *)(*(u8 **)(ratchet + 0x25C0) + 0x9C) = -1;
                moby_set_state(moby, 0, 3);
            }
        }
        break;
    case 3:
        *(f32 *)(pvars + 0x154) = museum_hover_engine_power_step * 1.2f;
        annihilator_v5_update(moby);
        vehicle_seat_hero(moby);
        vehicle_camera_update(moby, 1);
        moby_set_state(moby, 0, 4);
        break;
    case 4:
        *(f32 *)(pvars + 0x154) += museum_hover_engine_power_step * 1.2f;
        if (1.0f < *(f32 *)(pvars + 0x154)) {
            *(f32 *)(pvars + 0x154) = 1.0f;
        }
        vehicle_drive(moby);
        vehicle_seat_hero(moby);
        if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
            moby_set_state(moby, 0, 5);
        } else {
            vehicle_weapons_update(moby);
        }
        break;
    case 5:
        *(f32 *)(pvars + 0x154) -= museum_hover_engine_power_step * 1.2f;
        if (*(f32 *)(pvars + 0x154) < 0.0f) {
            *(f32 *)(pvars + 0x154) = 0.0f;
        }
        vehicle_camera_end(moby);
        vehicle_unseat_hero(moby);
        annihilator_v5_update(moby);
        moby_set_state(moby, 0, 2);
        break;
    case 6:
        vehicle_camera_end(moby);
        blast_pieces_spawn(moby, pvars + 0x100, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, -1, 1, 1, -1, 0, 0x1010001);
        vehicle_unseat_hero(moby);
        annihilator_v5_update(moby);
        moby_remove(moby);
        return;
    }
    timer_tick_short(pvars + 0x166);
    timer_tick_short(pvars + 0x168);
    timer_tick_short(pvars + 0x16A);
    vehicle_bob(moby);
}
/* localdecomp:end func_L24_00350560 */

/* localdecomp:start func_L24_00350980 */
#include "vu0.h"
extern u8 *moby_spawn(s32, s32);
extern u8 *moby_damage_record(void *);
extern void moby_update_bounds(void *);
extern void moby_play_sound(s32, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_set_length(void *, void *, f32);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern vu0_q collision_hit_point;

/* Spawns a homing missile for the owner at the given position, aimed at the target with the
   given angles, speed and damage. If the line from the hero to the launch point is blocked it
   explodes at once and 0 is returned, else the moby. */
s32 homing_l24_missile_spawn(u8 *owner, void *position, s32 target, f32 start_yaw, f32 start_pitch, f32 target_height, f32 yaw, f32 pitch, f32 speed, f32 damage) {
    u8 *missile;
    u8 *pvars;
    u8 *record;
    f32 direction[4];
    f32 from[4];
    f32 velocity[4];

    missile = moby_spawn(0x15DB, 0x80);
    if (missile != 0) {
        pvars = *(u8 **)(missile + 0x68);
        *(u8 *)(missile + 0x30) = 0xFF;
        *(s16 *)(missile + 0x32) = 0xFF;
        *(u8 *)(missile + 0x31) = 1;
        *(f32 *)(missile + 0xF8) = yaw;
        *(f32 *)(missile + 0xF4) = pitch;
        *(u8 *)(missile + 0x20) = 0;
        *(u8 **)(pvars + 0x10) = owner;
        *(vu0_q *)(missile + 0x10) = *(vu0_q *)position;
        *(f32 *)(pvars + 0x20) = speed;
        *(f32 *)(pvars + 0x38) = damage;
        *(s32 *)(pvars + 0x24) = 0;
        *(s32 *)(pvars + 0x28) = 0;
        *(s32 *)(pvars + 0x18) = target;
        *(f32 *)(missile + 0x2C) = *(f32 *)(*(u8 **)(missile + 0x24) + 0x24) * 0.25f;
        if (target != 0) {
            *(s32 *)(pvars + 0x34) = *(s16 *)((u8 *)target + 0xAA);
            record = moby_damage_record((void *)target);
            if (record != 0) {
                *(u16 *)(record + 0x1E) |= 0x80;
            }
            *(vu0_q *)pvars = *(vu0_q *)((u8 *)target + 0x10);
            *(f32 *)(pvars + 0x1C) = target_height;
            *(f32 *)(pvars + 8) = *(f32 *)(pvars + 8) + target_height;
        }
        *(f32 *)(pvars + 0x2C) = start_yaw;
        *(f32 *)(pvars + 0x30) = start_pitch;
        *(s32 *)(pvars + 0x14) = 0xD0;
        moby_update_bounds(missile);
        moby_play_sound(1, 0, missile);
        *(vu0_q *)velocity = 0;
        velocity[2] = 0.16000001f;
        *(vu0_q *)from = *(vu0_q *)(hero.moby + 0x10);
        from[2] = ((f32 *)position)[2];
        if (coll_line(from, position, 0, *(void **)(pvars + 0x10), 0) != 0) {
            *(u8 *)(missile + 0xBC) = 2;
            *(vu0_q *)(missile + 0x10) = collision_hit_point;
            dir_from_angles(direction, *(f32 *)(pvars + 0x20), *(f32 *)(missile + 0xF8), -*(f32 *)(missile + 0xF4));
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
extern u8 *moby_damage_record(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_spring_step(f32, f32, f32 *, f32, f32, f32);
extern f32 lensq_cc2e8(void *);
extern void vec_scale(f32 *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern s32 timer_tick(void *);
extern u8 collision_result[];

typedef struct {
    f32 push[4];
    void *attacker;
    s32 flags;
    u8 x18;
    u8 x19;
    u16 x1A;
    f32 damage;
    s32 x20;
    u8 p24[0x30 - 0x24];
} HomingMissileDamageRecord;

/* Update of the homing missile: speeds up, steers toward where the target will be, leaves a
   smoke trail, and explodes when its path hits something or its lifetime ends. */
void homing_l24_missile_update(u8 *moby) {
    u8 *pvars;
    u8 *target;
    u8 *record;
    u8 *hit;
    u8 *hit_moby;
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
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0) return;
    *(vu0_q *)rebound = 0;
    rebound[2] = 0.16000001f;
    *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) - *(f32 *)(moby + 0x2C)) * 0.060000002f;
    *(f32 *)(pvars + 0x20) += (1.2f - *(f32 *)(pvars + 0x20)) * 0.120000005f * 1.44f;
    if (*(u8 **)(pvars + 0x18) != 0) {
        record = moby_damage_record(*(u8 **)(pvars + 0x18));
        if (record != 0) {
            if (*(f32 *)record <= 0.0f) {
                *(u8 **)(pvars + 0x18) = 0;
            }
        } else if (4.0f < vec_distance_xy(*(u8 **)(pvars + 0x18) + 0x10, pvars)) {
            *(u8 **)(pvars + 0x18) = 0;
        }
    }
    if (*(s32 *)(pvars + 0x14) < 0xCC) {
        target = *(u8 **)(pvars + 0x18);
        if (target == 0 || *(s16 *)(target + 0xAA) != *(s32 *)(pvars + 0x34) || target[0x20] == 0xFE || target[0x20] == 0xFD) {
            *(u8 **)(pvars + 0x18) = 0;
            *(f32 *)(moby + 0xF8) = angle_spring_step(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x2C), (f32 *)(pvars + 0x24), 0.037699115f, 0.0f, 0.0f);
            *(f32 *)(moby + 0xF4) = angle_spring_step(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x30), (f32 *)(pvars + 0x28), 0.037699115f, 0.0f, 0.0f);
        } else {
            f32 v60[4];
            f32 v70[4];
            f32 v80[4];
            f32 v90[4];
            vu0_q p;
            vu0_q a2;

            __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(vu0_v4 *)(moby + 0x10)));
            *(vu0_q *)v80 = *(vu0_q *)(target + 0x10);
            v80[2] += *(f32 *)(pvars + 0x1C);
            vec_sub_ab(v70, v80, pvars);
            __asm__("lqc2 %0, %1" : "=j"(a2) : "m"(*(vu0_v4 *)v80));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(a2) : "j"(a2), "j"(p));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)v60) : "j"(a2));
            *(vu0_q *)pvars = *(vu0_q *)v80;
            length_sq = lensq_cc2e8(v70);
            b_coef = (v70[0] * v60[0] + v70[1] * v60[1] + v70[2] * v60[2]) * -2.0f;
            a_coef = *(f32 *)(pvars + 0x20) * *(f32 *)(pvars + 0x20) - length_sq;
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
                *(f32 *)(moby + 0xF8) = angle_spring_step(*(f32 *)(moby + 0xF8), fast_atan2(v90[0], v90[1]), (f32 *)(pvars + 0x24), 0.037699115f, 0.0f, 0.0f);
                *(f32 *)(moby + 0xF4) = angle_spring_step(*(f32 *)(moby + 0xF4), -fast_atan2(vec_length_xy(v90), v90[2]), (f32 *)(pvars + 0x28), 0.037699115f, 0.0f, 0.0f);
            }
        }
    } else {
        if (*(u8 **)(pvars + 0x18) != 0) {
            *(vu0_q *)pvars = *(vu0_q *)(*(u8 **)(pvars + 0x18) + 0x10);
        }
    }
    dir_from_angles(velocity, *(f32 *)(pvars + 0x20), *(f32 *)(moby + 0xF8), -*(f32 *)(moby + 0xF4));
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
        vec_set_length(v40, velocity, rand_range(0.0f, 1.0f) * *(f32 *)(pvars + 0x20));
        vec_add_ba(v40, v40, moby + 0x10);
        life = (rand_int(0x1C, 0x28) * 5 + 2) / 6;
        particle_spawn_smoke_puff(v40, v60, 0x6F00AFFF, 0x100000FF, life, 0x28, rand_int(0x28, 0x46), 1);
    }
    }
    previous = v20;
    *(vu0_q *)previous = *(vu0_q *)(moby + 0x10);
    vec_add_ab(moby + 0x10, moby + 0x10, velocity);
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        moby_remove(moby);
        return;
    }
    {
        HomingMissileDamageRecord q;

        q.attacker = moby;
        q.flags = 0x01030000;
        q.damage = *(f32 *)(pvars + 0x38);
        q.x20 = 1;
        *(vu0_q *)q.push = *(vu0_q *)velocity;
        set_vector_length_xy(q.push, q.push, 1.0f);
        q.push[2] = 1.0f;
        q.push[3] = 5627.925f;
        q.x18 = 3;
        q.x19 = 3;
        q.x1A = *(u16 *)(moby + 0xAA);
        if (coll_line(previous, moby + 0x10, 0, *(void **)(pvars + 0x10), &q) != 0) {
            hit = collision_result;
            hit_moby = *(u8 **)(hit + 0x18);
            if (hit_moby != 0) {
                if (hit_moby == hero.moby) return;
                if (hit_moby == *(u8 **)(pvars + 0x10)) return;
                if (*(s16 *)(hit_moby + 0xAA) == 0x15DB) return;
                if (*(s16 *)(hit_moby + 0xAA) == 0) return;
                moby[0xBC] = 2;
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)(hit + 0x20);
                vec_reflect(rebound, velocity, (f32 *)(hit + 0x40));
                vec_set_length(rebound, rebound, 0.040000003f);
                blast_pieces_spawn(moby, rebound, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                moby_remove(moby);
            } else {
                if (*(s32 *)(hit + 0x1C) <= 0) return;
                moby[0xBC] = 1;
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)(hit + 0x20);
                vec_reflect(rebound, velocity, (f32 *)(hit + 0x40));
                vec_set_length(rebound, rebound, 0.040000003f);
                blast_pieces_spawn(moby, rebound, 0, 0.0f, *(f32 *)(pvars + 0x38), 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                moby_remove(moby);
            }
        } else if (timer_tick(pvars + 0x14) != 0 || 300.0f < vec_distance_xy(moby + 0x10, hero.moby + 0x10)) {
            moby_remove(moby);
        }
    }
}
/* localdecomp:end func_L24_00350C30 */

/* localdecomp:start func_L24_00351448 */
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_play_sound(s32, s32, void *);

/* Spawns a lobbed shell with the given position, owner, velocity, gravity, damage, push, two
   damage record bytes and scale. Returns the moby, or 0. */
s32 lobbed_shell_spawn(void *position, void *owner, void *velocity, f32 gravity, f32 damage, f32 push, s32 damage_b18, s32 damage_b19, f32 scale) {
    u8 *shell = moby_spawn(0x15E2, 0x80);
    u8 *pvars;
    f32 *v = (f32 *)velocity;

    if (shell != 0) {
        shell[0x30] = 0xFF;
        *(s16 *)(shell + 0x32) = 0xFF;
        shell[0x31] = 1;
        shell[0x20] = 0;
        pvars = *(u8 **)(shell + 0x68);
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(u128_t *)(shell + 0x10) = *(u128_t *)position;
        *(f32 *)(shell + 0xF8) = fast_atan2(v[0], v[1]);
        *(f32 *)(shell + 0xF4) = -fast_atan2(vec_length_xy(v), v[2]);
        *(s32 *)(shell + 0xF0) = 0;
        *(void **)(pvars + 0x10) = owner;
        *(f32 *)(pvars + 0x20) = damage;
        *(s32 *)(pvars + 0x28) = damage_b18;
        *(s32 *)(pvars + 0x2C) = damage_b19;
        *(f32 *)(pvars + 0x24) = push;
        *(f32 *)(pvars + 0x18) = gravity * 0.00040000002f;
        *(f32 *)(shell + 0x2C) = *(f32 *)(*(u8 **)(shell + 0x24) + 0x24) * scale;
        *(f32 *)(pvars + 0x14) = scale;
        shell[0x20] = 0;
        moby_play_sound(0, 0, shell);
        moby_update_bounds(shell);
    }
    return (s32)shell;
}
/* localdecomp:end func_L24_00351448 */

/* localdecomp:start func_L24_003515A8 */
#include "vu0.h"
typedef struct { vu0_v4 v; void *obj; s32 f14; u8 b18; u8 b19; u16 id; f32 f1C; s32 f20; } LobbedShellDamageRecord;
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(f32 *, void *, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void moby_play_sound(s32, s32, void *);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void moby_remove(void *);

/* Update of the lobbed shell: flies under gravity with a smoke trail and explodes with area
   damage when it hits something; it is removed if it leaves the level bounds. */
void lobbed_shell_update(u8 *moby) {
    vu0_v4 p20;
    vu0_v4 previous;
    u8 *position = moby + 0x10;
    u8 *pvars;
    f32 size;
    vu0_v4 work;
    vu0_v4 smoke_velocity;
    vu0_v4 r60;

    previous = p20 = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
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
        *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(pvars + 0), *(f32 *)(pvars + 4));
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(pvars), *(f32 *)(pvars + 8));
        moby_offset_along_gravity(moby, pvars, pvars, *(f32 *)(pvars + 0x18));
        {
            ((LobbedShellDamageRecord *)&work)->obj = moby;
            ((LobbedShellDamageRecord *)&work)->f14 = 0x10001;
            ((LobbedShellDamageRecord *)&work)->f1C = *(f32 *)(pvars + 0x20);
            ((LobbedShellDamageRecord *)&work)->f20 = 1;
            ((LobbedShellDamageRecord *)&work)->v = *(vu0_v4 *)pvars;
            vec_set_length(&((LobbedShellDamageRecord *)&work)->v, &((LobbedShellDamageRecord *)&work)->v, *(f32 *)(pvars + 0x24));
            ((LobbedShellDamageRecord *)&work)->v.w = 5627.925f;
            ((LobbedShellDamageRecord *)&work)->b18 = pvars[0x28];
            ((LobbedShellDamageRecord *)&work)->b19 = pvars[0x2C];
            ((LobbedShellDamageRecord *)&work)->id = *(u16 *)(moby + 0xAA);
            if (coll_line(&previous, position, 0, *(void **)(pvars + 0x10), (LobbedShellDamageRecord *)&work) != 0
                || coll_sphere_push(position, 0, *(u8 **)(pvars + 0x10), 0.2f) != 0) {
                moby_play_sound(0, 0, moby);
                size = *(f32 *)(pvars + 0x14);
                blast_pieces_spawn(moby, pvars, 0, 0.0f, 0.0f, (s32)(size * 5.0f), (s32)(size * 4.0f), (s32)(size * 10.0f),
                                  size * 4.0f, size + size, 9.0f, *(f32 *)(pvars + 0x14), size * 15.0f, -1, 1, 1, -1, 0, 0x1010001);
                ball_damage(position, 0x10, *(void **)(pvars + 0x10), (LobbedShellDamageRecord *)&work, *(f32 *)(pvars + 0x14) * 4.0f);
                moby_remove(moby);
                return;
            }
        }
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10)
        || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14)
        || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L24_003515A8 */
