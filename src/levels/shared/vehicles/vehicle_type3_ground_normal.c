#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/vehicles/vehicle_type3_ground_normal.h"

/* localdecomp:start func_L39_00532550 */
#include "vu0.h"

__asm__(".extern D_L39_0024AD10, 8");
extern u8 vehicle_type3_ground_corners[8];
extern f32 vehicle_type3_ground_ray_length;
__asm__(".extern D_L39_0024ACE0, 4");
extern vu0_q coll_hit_normal;
extern vu0_v4 world_up_mp __attribute__((section(".sdata")));

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);

/* Finds the ground's up direction under the vehicle: casts a ray down from each of four corners,
   sums the hit normals (world up for a miss) and stores the normalized result in pvars+0x100. */
void vehicle_type3_ground_normal(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x160);
    vu0_v4 corner;
    vu0_v4 corner_down;
    vu0_v4 normal_sum;
    vu0_q normal;
    u8 *offset = vehicle_type3_ground_corners;
    s32 i;

    qzero(&normal_sum);
    for (i = 3; i >= 0; i--, offset += 16) {
        vec_rotate_by_matrix(&corner, offset, *(u8 **)(vehicle + 0x2D0) + 0xC0);
        vec_add_ab(&corner, &corner, *(u8 **)(vehicle + 0x2D0) + 0x10);
        vec_scale(&corner_down, *(u8 **)(vehicle + 0x2D0) + 0xE0, -vehicle_type3_ground_ray_length);
        vec_add_ab(&corner_down, &corner_down, &corner);
        if (coll_line(&corner, &corner_down, 4, *(u8 **)(vehicle + 0x2D0), 0) != 0) {
            normal = coll_hit_normal;
            vec_set_length(&normal, &normal, 1.0f);
            vec_add_ab(&normal_sum, &normal_sum, &normal);
        } else {
            vec_add_ab(&normal_sum, &normal_sum, &world_up_mp);
        }
    }
    vec_set_length(pvars + 0x100, &normal_sum, 1.0f);
}
/* localdecomp:end func_L39_00532550 */

/* localdecomp:start func_L39_00532698 */
typedef struct {
    u8 pad0[0xAA];
    s16 hAA;
} VehicleSphereHitMoby;

typedef struct {
    u8 pad0[0x18];
    VehicleSphereHitMoby *f18;
    u8 pad1C[0x4];
    vu0_v4 f20;
    u8 pad30[0x10];
    vu0_v4 f40;
} VehicleSphereCollResult;

typedef struct {
    u8 pad0[0x300];
    u8 airborne;
    u8 pad301[7];
    f32 health;
} VehicleType3Record;

extern VehicleSphereCollResult coll_result;
extern s32 net_host_client_index[];

extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 collision_hit_material(void);
extern void vehicle_guber_event_new(void *, u32, s32, s32);

/* Moves the vehicle as a sphere: sweeps along the velocity, slides off what it hits (destroying
   the vehicle on surface types 3, 11 and 13), then probes down to snap to the ground and set the
   airborne flag. Always returns 0. */
s32 vehicle_type3_move_and_collide(u8 *moby, VehicleType3Record *vehicle, vu0_v4 *position, vu0_v4 *velocity, vu0_v4 *hit_point, s32 *hit_flag, f32 max_speed,
                      f32 height, f32 radius) {
    vu0_v4 start;
    vu0_v4 remaining;
    vu0_v4 dir;
    vu0_v4 center;
    vu0_v4 target;
    vu0_v4 deflect;
    vu0_v4 normal;
    f32 len;
    f32 t;
    f32 ground_radius;
    f32 into_surface;

    ground_radius = radius * 0.5f + 0.05f;
    center = *position;
    start = *position;
    *hit_flag = 0;
    center.z += height + radius;
    len = vec_length(velocity);
    if (len <= 0.0f) {
        dir = *(vu0_v4 *)(moby + 0xD0);
    } else {
        vec_scale(&dir, velocity, 1.0f / len);
    }
    vec_add_ab(&target, &center, velocity);
    t = coll_sphere_cast(&center, &target, radius, 4, moby);
    if (t < 1.0f) {
        s32 surface = collision_hit_material();
        if (coll_result.f18 == 0 || coll_result.f18->hAA != 0x10C4) {
            if (surface == 13 || surface == 3 || surface == 11) {
                if (vehicle->health > 0.0f) {
                    vehicle->health = 0.0f;
                    vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, net_host_client_index[0]);
                }
            }
        }
        if (t >= 0.0f) {
            vec_scale(&target, velocity, t);
            vec_add_ab(&center, &center, &target);
            vec_scale(&normal, &coll_result.f40, 0.01f);
            vec_add_ab(&center, &center, &normal);
        }
        *hit_point = *(vu0_v4 *)&coll_result.f20;
        if (coll_result.f40.z < 0.5f) {
            coll_result.f40.z = 0.0f;
            vec_set_length(&normal, &coll_result.f40, 1.0f);
        }
        into_surface = vec3_dot(velocity, &normal);
        vec_scale(&deflect, &normal, into_surface * -1.01f);
        vec_add_ab(velocity, velocity, &deflect);
        len = vec_length(velocity);
        if (max_speed < len) {
            vec_scale(velocity, velocity, max_speed / len);
        }
        vec_scale(&remaining, velocity, 1.0f - t);
        vec_add_ab(&target, &center, &remaining);
        t = coll_sphere_cast(&center, &target, radius, 4, moby);
        if (t < 1.0f) {
            if (t >= 0.0f) {
                vec_scale(&target, &remaining, t);
                vec_add_ba(&center, &center, &target);
                vec_scale(&normal, &coll_result.f40, 0.01f);
                vec_add_ab(&center, &center, &normal);
            }
        } else {
            center = target;
        }
    } else if (t >= 1.0f) {
        center = target;
    }
    target = center;
    *position = center;
    target.z -= height + ground_radius;
    t = coll_sphere_cast(&center, &target, ground_radius, 4, moby);
    if (t < 1.0f) {
        s32 surface = collision_hit_material();
        if (coll_result.f18 == 0 || coll_result.f18->hAA != 0x10C4) {
            if (surface == 13 || surface == 3 || surface == 11) {
                if (vehicle->health > 0.0f) {
                    vehicle->health = 0.0f;
                    vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, net_host_client_index[0]);
                }
            }
        }
        if (t >= 0.0f) {
            vec_sub_ba(&remaining, &target, &center);
            vec_scale(&target, &remaining, t);
            vec_add_ab(position, &center, &target);
        }
        vec_set_length(&normal, &coll_result.f40, 1.0f);
        if (normal.z > 0.5f) {
            vehicle->airborne = 0;
        } else {
            vehicle->airborne = 1;
        }
    } else {
        *position = target;
        vehicle->airborne = 1;
    }
    position->z = position->z + ground_radius - radius;
    return 0;
}
/* localdecomp:end func_L39_00532698 */

/* localdecomp:start func_L39_00532BE0 */
typedef int u128_00532BE0 __attribute__((mode(TI)));

__asm__(".extern D_L39_0024AC80, 4");
extern f32 vehicle_type3_top_speed;
__asm__(".extern D_L39_0024AC84, 4");
extern f32 vehicle_type3_reverse_speed;
__asm__(".extern D_L39_0024AC8C, 4");
extern f32 vehicle_type3_grip;
__asm__(".extern D_L39_0024ACA0, 4");
extern f32 vehicle_type3_turn_rate;
__asm__(".extern D_L39_0024ACA4, 4");
extern f32 vehicle_type3_throttle_accel_cap;
__asm__(".extern D_L39_0024ACA8, 4");
extern f32 vehicle_type3_throttle_gain;
__asm__(".extern D_L39_0024ACAC, 4");
extern f32 vehicle_type3_throttle_damping;
__asm__(".extern D_L39_0024ACB0, 4");
extern f32 vehicle_type3_coast_accel_cap;
__asm__(".extern D_L39_0024ACB4, 4");
extern f32 vehicle_type3_coast_gain;
__asm__(".extern D_L39_0024ACB8, 4");
extern f32 vehicle_type3_coast_damping;
__asm__(".extern D_L39_0024ACC8, 4");
extern f32 vehicle_type3_idle_accel_cap;
__asm__(".extern D_L39_0024ACCC, 4");
extern f32 vehicle_type3_idle_gain;
__asm__(".extern D_L39_0024ACD0, 4");
extern f32 vehicle_type3_idle_damping;
__asm__(".extern D_L39_0024ACD4, 4");
extern f32 vehicle_type3_gravity;
__asm__(".extern D_L39_0024ACD8, 4");
extern f32 vehicle_type3_collision_height;
__asm__(".extern D_L39_0024ACDC, 4");
extern f32 vehicle_type3_collision_radius;
__asm__(".extern D_L39_0024ACE4, 4");
extern f32 vehicle_type3_tilt_gain;
__asm__(".extern D_L39_0024ACE8, 4");
extern f32 vehicle_type3_tilt_damping;
__asm__(".extern D_L39_0024ACEC, 4");
extern f32 vehicle_type3_tilt_max_rate;

extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_atan2(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void vehicle_type3_ground_normal(u8 *);
extern s32 vehicle_type3_move_and_collide(u8 *, VehicleType3Record *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, f32, f32, f32);
extern void tilt_towards_direction_mp(void *, void *, void *, void *, f32, f32, f32);
extern void vehicle_check_fallen(void *, f32);

/* Drives a type 3 vehicle for one frame: springs the speed towards the throttle, turns by the
   driver's steering, applies gravity when airborne, aligns the body to the ground, moves and
   collides, and copies the result to the driver and network state. */
void vehicle_type3_drive(u8 *moby) {
    s32 reversing = 0;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x160);
    f32 old_speed = *(f32 *)(vehicle + 0x310);
    u8 *driver = *(u8 **)(vehicle + 0x2D8);
    vu0_v4 accel;
    struct {
        u128_00532BE0 a;
        u128_00532BE0 pos;
    } hit_info;
    s32 hit_flag;
    u8 *velocity;
    f32 throttle_speed;
    f32 speed;
    f32 heading;
    f32 turn_or_pitch;

    hit_flag = 0;
    if (old_speed < -0.0100000007f) {
        reversing = 1;
    }
    hit_info.pos = *(u128_00532BE0 *)(moby + 0x10);
    throttle_speed = vehicle_type3_top_speed;
    if (driver != 0) {
        f32 t = *(f32 *)(*(u8 **)(driver + 0x2534) + 0x10C);
        if (t < 0.0f) {
            throttle_speed *= -t;
        } else {
            throttle_speed = vehicle_type3_reverse_speed * -t;
        }
        if (throttle_speed != 0.0f) {
            game_spring((f32 *)(vehicle + 0x310), (f32 *)(pvars + 0x148), throttle_speed * 0.0200000014f, vehicle_type3_throttle_gain * 1.44f,
                              vehicle_type3_throttle_damping * 1.44f, vehicle_type3_throttle_accel_cap * 0.000400000019f);
        } else {
            game_spring((f32 *)(vehicle + 0x310), (f32 *)(pvars + 0x148), 0.0f, vehicle_type3_coast_gain * 1.44f,
                              vehicle_type3_coast_damping * 1.44f, vehicle_type3_coast_accel_cap * 0.000400000019f);
        }
    } else {
        game_spring((f32 *)(vehicle + 0x310), (f32 *)(pvars + 0x148), 0.0f, vehicle_type3_idle_gain * 1.44f,
                          vehicle_type3_idle_damping * 1.44f, vehicle_type3_idle_accel_cap * 0.000400000019f);
    }
    {
        f32 t = *(f32 *)(vehicle + 0x310);
        if (t < 0.0f) {
            speed = -t;
        } else {
            speed = t;
        }
    }
    if (driver != 0) {
        turn_or_pitch = *(f32 *)(driver + 0x110) * vehicle_type3_turn_rate;
        if (reversing) {
            *(f32 *)(moby + 0xF8) = angle_sub(*(f32 *)(moby + 0xF8), turn_or_pitch * 0.017453292f * 0.0200000014f);
        } else {
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), turn_or_pitch * 0.017453292f * 0.0200000014f);
        }
    }
    turn_or_pitch = 0.0f;
    if (vehicle[0x300] != 0) {
        heading = fast_atan2(*(f32 *)(vehicle + 0x270), *(f32 *)(vehicle + 0x274));
    } else {
        turn_or_pitch = -*(f32 *)(moby + 0xF4);
        if (reversing) {
            heading = angle_add(*(f32 *)(moby + 0xF8), 3.1415927f);
        } else {
            heading = *(f32 *)(moby + 0xF8);
        }
    }
    dir_from_angles(&accel, speed, heading, turn_or_pitch);
    velocity = vehicle + 0x270;
    vec_scale(&accel, &accel, vehicle_type3_grip);
    vec_add_ab(vehicle + 0x270, vehicle + 0x270, &accel);
    if (vehicle[0x300] != 0) {
        *(f32 *)(vehicle + 0x278) = *(f32 *)(pvars + 0xF8) - vehicle_type3_gravity * 0.000400000019f;
        func_L01_0040E728(velocity, velocity, speed);
    } else {
        clamp_vector_length(velocity, velocity, speed);
    }
    vehicle_type3_ground_normal(moby);
    if (vehicle[0x300] == 0) {
        tilt_towards_direction_mp(moby + 0xC0, moby + 0xF0, vehicle + 0x284, pvars + 0x100, vehicle_type3_tilt_gain, vehicle_type3_tilt_damping,
                          vehicle_type3_tilt_max_rate);
    } else {
        *(u128_00532BE0 *)(pvars + 0x100) = *(u128_00532BE0 *)&world_up_mp;
        tilt_towards_direction_mp(moby + 0xC0, moby + 0xF0, vehicle + 0x284, pvars + 0x100, vehicle_type3_tilt_gain, vehicle_type3_tilt_damping,
                          vehicle_type3_tilt_max_rate);
    }
    *(u128_00532BE0 *)(pvars + 0xF0) = *(u128_00532BE0 *)(vehicle + 0x270);
    if (vehicle[0x300] != 0) {
        (*(u16 *)(vehicle + 0x302))++;
    } else {
        *(u16 *)(vehicle + 0x302) = 0;
        *(f32 *)(pvars + 0x144) = *(f32 *)(moby + 0x18);
    }
    vehicle_type3_move_and_collide(moby, (VehicleType3Record *)vehicle, (vu0_v4 *)(moby + 0x10), (vu0_v4 *)velocity, (vu0_v4 *)&hit_info, &hit_flag,
                      fabs_asm(*(f32 *)(vehicle + 0x310)), vehicle_type3_collision_height, vehicle_type3_collision_radius);
    if (driver != 0) {
        *(u128_00532BE0 *)(*(u8 **)(driver + 0x2524) + 0x10) = *(u128_00532BE0 *)(moby + 0x10);
        *(u128_00532BE0 *)(*(u8 **)(driver + 0x2524) + 0xF0) = *(u128_00532BE0 *)(moby + 0xF0);
    }
    vehicle_check_fallen(vehicle, 50.0f);
    *(u128_00532BE0 *)(vehicle + 0x230) = *(u128_00532BE0 *)(moby + 0x10);
    *(u128_00532BE0 *)(vehicle + 0x240) = *(u128_00532BE0 *)(moby + 0xF0);
    *(u128_00532BE0 *)(vehicle + 0x250) = *(u128_00532BE0 *)(moby + 0x10);
    *(u128_00532BE0 *)(vehicle + 0x260) = *(u128_00532BE0 *)(moby + 0xF0);
}
/* localdecomp:end func_L39_00532BE0 */
