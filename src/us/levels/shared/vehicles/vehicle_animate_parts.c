#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `vehicle_animate_parts` in
 * src/levels/shared/vehicles/vehicle_exhaust_update.c. Constants changed from PAL to NTSC-U:
 * 0.0523599 -> 0.0436332; 0.00349066 -> 0.00242407; 0.0349066 -> 0.0290888; 0.0288 -> 0.02; 0.216
 * -> 0.15; 0.01152 -> 0.008; 0.288 -> 0.2.
 */
#include "vu0.h"
#include "structs/hero.h"
#include "structs/vehicles_types.h"
#include "structs/pad.h"
extern f32 angle_sub_us(f32, f32);

/* localdecomp:start func_L18_00352128 */
extern struct Hero D_001A4BE0_00352128;
extern u8 *hero_pad_us;
extern u8 camera_setting_us[];
extern VehicleCameraMoveView camera_invert_h_options_us[];
extern f32 approach_float_us(f32 *, f32, f32);
extern void vehicle_exhaust_update_us(struct Moby *);
extern f32 angle_add_us(f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_from_angles_xyz_us(void *, void *);

/* Animates the vehicle's moving parts from the pad sticks while the hero rides it (and settles
   them otherwise), then emits the exhaust. */
void vehicle_animate_parts_us(struct Moby *o) {
    struct VehicleVars *p;
    struct Pad *cam;
    f32 a;
    f32 b;
    f32 c;
    f32 x;
    f32 ax;
    f32 z;
    f32 s;
    f32 t;
    s32 sel;

    p = o->pvar;
    a = 0.0f;
    b = 0.0f;
    c = 0.0f;
    cam = hero_pad_us;
    if (D_001A4BE0_00352128.state != 0x31) {
        approach_float_us(&p->rotor_speed, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED));
    } else {
        x = D_001A4BE0_00352128.stick_x;
        ax = fabs_asm(x);
        if (x > 0.0f) {
            b = ax * -0.6f;
        } else if (x < 0.0f) {
            a = ax * -0.6f;
        }
        c = x * 0.3f;
        x = D_001A4BE0_00352128.stick_y;
        ax = fabs_asm(x);
        if (x > 0.0f) {
            z = ax * 0.5f;
            b += z;
            a += z;
        } else if (x < 0.0f) {
            z = ax * -0.6f;
            b += z;
            a += z;
        }
        sel = camera_setting_us[0];
        s = 1.0f;
        if (*(u32 *)&camera_invert_h_options_us[sel].v != 0) {
            s = -1.0f;
        }
        if (sel == 0) {
            s = 1.0f;
        }
        x = cam->analog[0] * s;
        ax = fabs_asm(x);
        if (x > 0.0f) {
            b += ax * -0.6f;
            a += ax * 0.5f;
        } else if (x < 0.0f) {
            b += ax * 0.5f;
            a += ax * -0.6f;
        }
        if (b > 0.5f) {
            b = 0.5f;
        }
        if (b < -0.6f) {
            b = -0.6f;
        }
        if (a > 0.5f) {
            a = 0.5f;
        }
        if (a < -0.6f) {
            a = -0.6f;
        }
        c += x * 0.3f;
        if (c > 0.3f) {
            c = 0.3f;
        }
        if (c < -0.3f) {
            c = -0.3f;
        }
        if (p->reversing == 0) {
            t = b;
            b = a;
            a = t;
        }
    }
    vehicle_exhaust_update_us(o);
    p->rotor_angle = angle_sub_us(p->rotor_angle, p->rotor_speed);
    p->rotor_angle2 = angle_add_us(p->rotor_angle2, p->rotor_speed);
    quat_from_axis_rotation_us(p->unk_A0, 2, p->rotor_angle);
    quat_from_axis_rotation_us(p->unk_E0, 2, p->rotor_angle2);
    approach_float_us(&p->unk_394, b, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
    approach_float_us(&p->unk_39C, a, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
    quat_from_axis_rotation_us(p->unk_120, 1, p->unk_394);
    quat_from_axis_rotation_us(p->unk_160, 1, p->unk_39C);
    t = angle_add_us(p->unk_350, p->unk_2B0.y);
    angle_spring(&p->angles.y, -t, &p->direction_3A4, 0.0199999996f, 0.150000006f, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, 0);
    angle_spring(&p->angles.z, p->reversing != 0 ? -c : c, &p->direction_3A8, 0.00800000038f, 0.200000003f, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, 0);
    matrix_from_angles_xyz_us(&p->quat, &p->angles);
    p->quat2 = p->quat;
}
/* localdecomp:end func_L18_00352128 */
