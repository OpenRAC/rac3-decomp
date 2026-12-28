#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

#include "vu0.h"
#include "structs/vehicles_types.h"
extern vu0_v4 D_L39_002440A0_00532550 __attribute__((section(".sdata")));
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L39_00532580 */

__asm__(".extern D_L39_0024AD90_00532580, 4");
extern f32 D_L39_0024AD90_00532580;
__asm__(".extern D_L39_0024AD94_00532580, 4");
extern f32 D_L39_0024AD94_00532580;
__asm__(".extern D_L39_0024AD9C_00532580, 4");
extern f32 D_L39_0024AD9C_00532580;
__asm__(".extern D_L39_0024ADB0_00532580, 4");
extern f32 D_L39_0024ADB0_00532580;
__asm__(".extern D_L39_0024ADB4, 4");
extern f32 vehicle_type3_throttle_accel_cap_us;
__asm__(".extern D_L39_0024ADB8, 4");
extern f32 vehicle_type3_throttle_gain_us;
__asm__(".extern D_L39_0024ADBC, 4");
extern f32 vehicle_type3_throttle_damping_us;
__asm__(".extern D_L39_0024ADC0, 4");
extern f32 vehicle_type3_coast_accel_cap_us;
__asm__(".extern D_L39_0024ADC4, 4");
extern f32 vehicle_type3_coast_gain_us;
__asm__(".extern D_L39_0024ADC8, 4");
extern f32 vehicle_type3_coast_damping_us;
__asm__(".extern D_L39_0024ADD8, 4");
extern f32 vehicle_type3_idle_accel_cap_us;
__asm__(".extern D_L39_0024ADDC, 4");
extern f32 vehicle_type3_idle_gain_us;
__asm__(".extern D_L39_0024ADE0_00532580, 4");
extern f32 D_L39_0024ADE0_00532580;
__asm__(".extern D_L39_0024ADE4, 4");
extern f32 vehicle_type3_gravity_us;
__asm__(".extern D_L39_0024ADE8, 4");
extern f32 vehicle_type3_collision_height_us;
__asm__(".extern D_L39_0024ADEC, 4");
extern f32 vehicle_type3_collision_radius_us;
__asm__(".extern D_L39_0024ADF4, 4");
extern f32 vehicle_type3_tilt_gain_us;
__asm__(".extern D_L39_0024ADF8, 4");
extern f32 vehicle_type3_tilt_damping_us;
__asm__(".extern D_L39_0024ADFC, 4");
extern f32 vehicle_type3_tilt_max_rate_us;

extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 func_L01_0040C1F8(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void vehicle_type3_ground_normal(struct Moby *);
extern s32 vehicle_type3_move_and_collide_us(struct Moby *, VehicleType3MoveAndCollideVehicleType3Record *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, f32, f32, f32);
extern void tilt_towards_direction_mp(void *, void *, void *, void *, f32, f32, f32);
extern void vehicle_check_fallen_us(void *, f32);


/* Drives a type 3 vehicle for one frame: springs the speed towards the throttle, turns by the
   driver's steering, applies gravity when airborne, aligns the body to the ground, moves and
   collides, and copies the result to the driver and network state. */
void vehicle_type3_drive_us(struct Moby *a0) {
    s32 back = 0;
    struct VehicleType3Vars *p = a0->pvar;
    struct VehicleType3Record *q = p->vehicle;
    f32 t0 = q->old_speed;
    struct VehicleType3DriveDriver *g = q->driver;
    vu0_v4 v;
    struct {
        vu0_q a;
        vu0_q pos;
    } out;
    s32 k;
    u8 *pp;
    f32 x;
    f32 ang;
    f32 rot;
    f32 roll;

    k = 0;
    if (t0 < -0.0083333338f) {
        back = 1;
    }
    out.pos = *(vu0_q *)&a0->position;
    x = D_L39_0024AD90_00532580;
    if (g != 0) {
        f32 t = ((VehicleType3DriveDriverUnk2534 *)g->unk_2534)->unk_10C;
        if (t < 0.0f) {
            x *= -t;
        } else {
            x = D_L39_0024AD94_00532580 * -t;
        }
        if (x != 0.0f) {
            game_spring(&q->old_speed, (f32 *)p->rate, x * NTSC_FRAME_TIME, vehicle_type3_throttle_gain_us,
                              vehicle_type3_throttle_damping_us, vehicle_type3_throttle_accel_cap_us * 0.00027777778f);
        } else {
            game_spring(&q->old_speed, (f32 *)p->rate, 0.0f, vehicle_type3_coast_gain_us,
                              vehicle_type3_coast_damping_us, vehicle_type3_coast_accel_cap_us * 0.00027777778f);
        }
    } else {
        game_spring(&q->old_speed, (f32 *)p->rate, 0.0f, vehicle_type3_idle_gain_us,
                          D_L39_0024ADE0_00532580, vehicle_type3_idle_accel_cap_us * 0.00027777778f);
    }
    {
        f32 t = q->old_speed;
        if (t < 0.0f) {
            ang = -t;
        } else {
            ang = t;
        }
    }
    if (g != 0) {
        roll = g->unk_110 * D_L39_0024ADB0_00532580;
        if (back) {
            a0->rotation.z = angle_sub_us(a0->rotation.z, roll * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        } else {
            a0->rotation.z = angle_add_us(a0->rotation.z, roll * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        }
    }
    roll = 0.0f;
    if (q->unk_300 != 0) {
        rot = fast_atan2_us(q->unk_270.x, q->unk_270.y);
    } else {
        roll = -a0->rotation.y;
        if (back) {
            rot = angle_add_us(a0->rotation.z, 3.1415927f);
        } else {
            rot = a0->rotation.z;
        }
    }
    dir_from_angles_us(&v, ang, rot, roll);
    pp = &q->unk_270;
    vec_scale_us(&v, &v, D_L39_0024AD9C_00532580);
    vec_add_ab(&q->unk_270, &q->unk_270, &v);
    if (q->unk_300 != 0) {
        q->unk_270.z = p->unk_F0.z - vehicle_type3_gravity_us * 0.00027777778f;
        func_L01_0040C1F8(pp, pp, ang);
    } else {
        clamp_vector_length(pp, pp, ang);
    }
    vehicle_type3_ground_normal(a0);
    if (q->unk_300 == 0) {
        tilt_towards_direction_mp(a0->matrix, &a0->rotation, q->spring_rate, &p->unk_100, vehicle_type3_tilt_gain_us, vehicle_type3_tilt_damping_us,
                          vehicle_type3_tilt_max_rate_us);
    } else {
        *(vu0_q *)&p->unk_100 = *(vu0_q *)&D_L39_002440A0_00532550;
        tilt_towards_direction_mp(a0->matrix, &a0->rotation, q->spring_rate, &p->unk_100, vehicle_type3_tilt_gain_us, vehicle_type3_tilt_damping_us,
                          vehicle_type3_tilt_max_rate_us);
    }
    p->unk_F0 = q->unk_270;
    if (q->unk_300 != 0) {
        (q->counter)++;
    } else {
        q->counter = 0;
        p->position_z = a0->position.z;
    }
    vehicle_type3_move_and_collide_us(a0, (VehicleType3MoveAndCollideVehicleType3Record *)q, &a0->position, (vu0_v4 *)pp, (vu0_v4 *)&out, &k,
                      fabs_asm(q->old_speed), vehicle_type3_collision_height_us, vehicle_type3_collision_radius_us);
    if (g != 0) {
        ((struct Moby *)g->unk_2524)->position = a0->position;
        ((struct Moby *)g->unk_2524)->rotation = a0->rotation;
    }
    vehicle_check_fallen_us(q, 50.0f);
    q->position = a0->position;
    q->rotation = a0->rotation;
    q->position2 = a0->position;
    q->rotation2 = a0->rotation;
}
/* localdecomp:end func_L39_00532580 */
