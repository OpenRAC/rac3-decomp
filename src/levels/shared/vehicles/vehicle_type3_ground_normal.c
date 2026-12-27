#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/vehicles/vehicle_type3_ground_normal.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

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
void vehicle_type3_ground_normal(struct Moby *moby) {
    struct VehicleType3Vars *pvars = moby->pvar;
    struct VehicleType3Record *vehicle = pvars->vehicle;
    vu0_v4 corner;
    vu0_v4 corner_down;
    vu0_v4 normal_sum;
    vu0_q normal;
    u8 *offset = vehicle_type3_ground_corners;
    s32 i;

    qzero(&normal_sum);
    for (i = 3; i >= 0; i--, offset += 16) {
        vec_rotate_by_matrix(&corner, offset, (u8 *)vehicle->unk_2D0 + 0xC0);
        vec_add_ab(&corner, &corner, (u8 *)vehicle->unk_2D0 + 0x10);
        vec_scale(&corner_down, (u8 *)vehicle->unk_2D0 + 0xE0, -vehicle_type3_ground_ray_length);
        vec_add_ab(&corner_down, &corner_down, &corner);
        if (coll_line(&corner, &corner_down, 4, vehicle->unk_2D0, 0) != 0) {
            normal = coll_hit_normal;
            vec_set_length(&normal, &normal, 1.0f);
            vec_add_ab(&normal_sum, &normal_sum, &normal);
        } else {
            vec_add_ab(&normal_sum, &normal_sum, &world_up_mp);
        }
    }
    vec_set_length(&pvars->unk_100, &normal_sum, 1.0f);
}
/* localdecomp:end func_L39_00532550 */

/* localdecomp:start func_L39_00532698 */


typedef struct {
    u8 pad0[0x300];
    u8 airborne;
    u8 pad301[7];
    f32 health;
} VehicleType3Record;

extern struct CollResult coll_result;
extern s32 net_host_client_index[];

extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 collision_hit_material(void);
extern void vehicle_guber_event_new(void *, u32, s32, s32);

/* Moves the vehicle as a sphere: sweeps along the velocity, slides off what it hits (destroying
   the vehicle on surface types 3, 11 and 13), then probes down to snap to the ground and set the
   airborne flag. Always returns 0. */
s32 vehicle_type3_move_and_collide(struct Moby *moby, VehicleType3Record *vehicle, vu0_v4 *position, vu0_v4 *velocity, vu0_v4 *hit_point, s32 *hit_flag, f32 max_speed,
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
        dir = moby->matrix[1];
    } else {
        vec_scale(&dir, velocity, 1.0f / len);
    }
    vec_add_ab(&target, &center, velocity);
    t = coll_sphere_cast(&center, &target, radius, 4, moby);
    if (t < 1.0f) {
        s32 surface = collision_hit_material();
        if (coll_result.moby == 0 || coll_result.moby->oclass != 0x10C4) {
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
            vec_scale(&normal, &coll_result.normal, 0.01f);
            vec_add_ab(&center, &center, &normal);
        }
        *hit_point = *(vu0_v4 *)&coll_result.pos;
        if (coll_result.normal.z < 0.5f) {
            coll_result.normal.z = 0.0f;
            vec_set_length(&normal, &coll_result.normal, 1.0f);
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
                vec_scale(&normal, &coll_result.normal, 0.01f);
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
        if (coll_result.moby == 0 || coll_result.moby->oclass != 0x10C4) {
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
        vec_set_length(&normal, &coll_result.normal, 1.0f);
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
extern void vehicle_type3_ground_normal(struct Moby *);
extern s32 vehicle_type3_move_and_collide(struct Moby *, VehicleType3Record *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, f32, f32, f32);
extern void tilt_towards_direction_mp(void *, void *, void *, void *, f32, f32, f32);
extern void vehicle_check_fallen(void *, f32);


/* Drives a type 3 vehicle for one frame: springs the speed towards the throttle, turns by the
   driver's steering, applies gravity when airborne, aligns the body to the ground, moves and
   collides, and copies the result to the driver and network state. */
void vehicle_type3_drive(struct Moby *moby) {
    s32 reversing = 0;
    struct VehicleType3Vars *pvars = moby->pvar;
    struct VehicleType3Record *vehicle = pvars->vehicle;
    f32 old_speed = vehicle->old_speed;
    struct VehicleType3DriveDriver *driver = vehicle->driver;
    vu0_v4 accel;
    struct {
        vu0_q a;
        vu0_q pos;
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
    hit_info.pos = *(vu0_q *)&moby->position;
    throttle_speed = vehicle_type3_top_speed;
    if (driver != 0) {
        f32 t = ((VehicleType3DriveDriverUnk2534 *)driver->unk_2534)->unk_10C;
        if (t < 0.0f) {
            throttle_speed *= -t;
        } else {
            throttle_speed = vehicle_type3_reverse_speed * -t;
        }
        if (throttle_speed != 0.0f) {
            game_spring(&vehicle->old_speed, (f32 *)pvars->rate, throttle_speed * 0.0200000014f, vehicle_type3_throttle_gain * 1.44f,
                              vehicle_type3_throttle_damping * 1.44f, vehicle_type3_throttle_accel_cap * 0.000400000019f);
        } else {
            game_spring(&vehicle->old_speed, (f32 *)pvars->rate, 0.0f, vehicle_type3_coast_gain * 1.44f,
                              vehicle_type3_coast_damping * 1.44f, vehicle_type3_coast_accel_cap * 0.000400000019f);
        }
    } else {
        game_spring(&vehicle->old_speed, (f32 *)pvars->rate, 0.0f, vehicle_type3_idle_gain * 1.44f,
                          vehicle_type3_idle_damping * 1.44f, vehicle_type3_idle_accel_cap * 0.000400000019f);
    }
    {
        f32 t = vehicle->old_speed;
        if (t < 0.0f) {
            speed = -t;
        } else {
            speed = t;
        }
    }
    if (driver != 0) {
        turn_or_pitch = driver->unk_110 * vehicle_type3_turn_rate;
        if (reversing) {
            moby->rotation.z = angle_sub(moby->rotation.z, turn_or_pitch * 0.017453292f * 0.0200000014f);
        } else {
            moby->rotation.z = angle_add(moby->rotation.z, turn_or_pitch * 0.017453292f * 0.0200000014f);
        }
    }
    turn_or_pitch = 0.0f;
    if (vehicle->unk_300 != 0) {
        heading = fast_atan2(vehicle->unk_270.x, vehicle->unk_270.y);
    } else {
        turn_or_pitch = -moby->rotation.y;
        if (reversing) {
            heading = angle_add(moby->rotation.z, 3.1415927f);
        } else {
            heading = moby->rotation.z;
        }
    }
    dir_from_angles(&accel, speed, heading, turn_or_pitch);
    velocity = &vehicle->unk_270;
    vec_scale(&accel, &accel, vehicle_type3_grip);
    vec_add_ab(&vehicle->unk_270, &vehicle->unk_270, &accel);
    if (vehicle->unk_300 != 0) {
        vehicle->unk_270.z = pvars->unk_F0.z - vehicle_type3_gravity * 0.000400000019f;
        func_L01_0040E728(velocity, velocity, speed);
    } else {
        clamp_vector_length(velocity, velocity, speed);
    }
    vehicle_type3_ground_normal(moby);
    if (vehicle->unk_300 == 0) {
        tilt_towards_direction_mp(moby->matrix, &moby->rotation, vehicle->spring_rate, &pvars->unk_100, vehicle_type3_tilt_gain, vehicle_type3_tilt_damping,
                          vehicle_type3_tilt_max_rate);
    } else {
        *(vu0_q *)&pvars->unk_100 = *(vu0_q *)&world_up_mp;
        tilt_towards_direction_mp(moby->matrix, &moby->rotation, vehicle->spring_rate, &pvars->unk_100, vehicle_type3_tilt_gain, vehicle_type3_tilt_damping,
                          vehicle_type3_tilt_max_rate);
    }
    pvars->unk_F0 = vehicle->unk_270;
    if (vehicle->unk_300 != 0) {
        (vehicle->counter)++;
    } else {
        vehicle->counter = 0;
        pvars->position_z = moby->position.z;
    }
    vehicle_type3_move_and_collide(moby, (VehicleType3Record *)vehicle, &moby->position, (vu0_v4 *)velocity, (vu0_v4 *)&hit_info, &hit_flag,
                      fabs_asm(vehicle->old_speed), vehicle_type3_collision_height, vehicle_type3_collision_radius);
    if (driver != 0) {
        ((struct Moby *)driver->unk_2524)->position = moby->position;
        ((struct Moby *)driver->unk_2524)->rotation = moby->rotation;
    }
    vehicle_check_fallen(vehicle, 50.0f);
    vehicle->position = moby->position;
    vehicle->rotation = moby->rotation;
    vehicle->position2 = moby->position;
    vehicle->rotation2 = moby->rotation;
}
/* localdecomp:end func_L39_00532BE0 */
