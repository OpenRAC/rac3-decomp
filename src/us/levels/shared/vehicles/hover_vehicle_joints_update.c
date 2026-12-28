#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/vehicles_types.h"
extern f32 angle_sub_us(f32, f32);

/* localdecomp:start func_L39_00544798 */

extern struct MpPlayerSettings mp_player_settings_us;
extern s32 net_camera_invert_x_us[][8];
extern f32 approach_float_us(f32 *, f32, f32);
extern void hover_vehicle_exhaust_spawn_us(struct Moby *);
extern f32 angle_add_us(f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern f32 angle_spring(f32 *pos, f32 target, f32 *vel, f32 a, f32 b, f32 c, s32 mode);
extern void matrix_from_angles_xyz_us(void *, void *);

/* Animates a vehicle's movable joints from the driver's pad: eases two pairs of joint angles
   toward targets set by the sticks, springs the body joint, and spawns the exhaust while there is
   a driver record. */
void hover_vehicle_joints_update_us(struct Moby *a) {
    struct HoverVehicle3Vars *o = a->pvar;
    HoverJointDriver *p;
    HoverJointPad *q;
    HoverJointDriver *r;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    f32 f;
    f32 m;
    f32 d;
    f32 sgn;
    s32 b;
    f32 k;
    f32 t;
    f32 v;

    if (o->vehicle != 0) {
        p = ((HoverJointVehicle *)o->vehicle)->unk_2D8;
        if (p != 0) {
            q = p->unk_2534;
        }
        if (((HoverJointVehicle *)o->vehicle)->unk_2D8 == 0) {
            approach_float_us(&o->unk_390, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED));
        } else {
            f = p->unk_110;
            m = fabs_asm(f);
            if (o->vehicle != 0 && p != 0 && p->unk_320 > 0) {
                f = 0.0f;
            }
            if (f > 0.0f) {
                y = m * -0.6f;
            } else if (f < 0.0f) {
                x = m * -0.6f;
            }
            z = f * 0.3f;

            f = ((HoverJointVehicle *)o->vehicle)->unk_2D8->unk_114;
            if ((HoverJointVehicle *)(void *)o->vehicle != 0 && ((HoverJointVehicle *)o->vehicle)->unk_2D8 != 0 && ((HoverJointVehicle *)o->vehicle)->unk_2D8->unk_320 > 0) {
                f = 0.0f;
            }
            m = fabs_asm(f);
            if (f > 0.0f) {
                d = m * 0.5f;
                y += d;
                x += d;
            } else if (f < 0.0f) {
                d = m * -0.6f;
                y += d;
                x += d;
            }

            r = ((HoverJointVehicle *)o->vehicle)->unk_2D8;
            b = mp_player_settings_us.time[r->unk_2544];
            sgn = 1.0f;
            if (net_camera_invert_x_us[b][r->unk_2544] != 0) {
                sgn = -1.0f;
            }
            if (b == 0) {
                sgn = 1.0f;
            }
            f = q->unk_100 * sgn;
            if ((HoverJointVehicle *)(void *)o->vehicle != 0 && ((HoverJointVehicle *)o->vehicle)->unk_2D8 != 0 && ((HoverJointVehicle *)o->vehicle)->unk_2D8->unk_320 > 0) {
                f = 0.0f;
            }
            m = fabs_asm(f);
            if (f > 0.0f) {
                y += m * -0.6f;
                x += m * 0.5f;
            } else if (f < 0.0f) {
                y += m * 0.5f;
                x += m * -0.6f;
            }
            if (y > 0.5f) {
                y = 0.5f;
            }
            if (y < -0.6f) {
                y = -0.6f;
            }
            if (x > 0.5f) {
                x = 0.5f;
            }
            if (x < -0.6f) {
                x = -0.6f;
            }
            z += f * 0.3f;
            if (z > 0.3f) {
                z = 0.3f;
            }
            if (z < -0.3f) {
                z = -0.3f;
            }
            if (o->unk_3BC == 0) {
                t = y;
                y = x;
                x = t;
            }
        }
        hover_vehicle_exhaust_spawn_us(a);
    }
    k = DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME;
    o->unk_388 = angle_sub_us(o->unk_388, o->unk_390);
    o->unk_38C = angle_add_us(o->unk_38C, o->unk_390);
    quat_from_axis_rotation_us(&o->unk_00[160], 2, o->unk_388);
    quat_from_axis_rotation_us(&o->unk_00[224], 2, o->unk_38C);
    approach_float_us(&o->unk_394, y, k);
    approach_float_us(&o->unk_39C, x, k);
    quat_from_axis_rotation_us(&o->unk_00[288], 1, o->unk_394);
    quat_from_axis_rotation_us(&o->unk_00[352], 1, o->unk_39C);
    v = angle_add_us(o->unk_350, o->unk_2B4);
    angle_spring(&o->unk_2C4, -v, o->direction, 0.019999999552965164f, 0.15000000596046448f, k, 0);
    angle_spring(&o->pitch, o->unk_3BC != 0 ? -z : z, o->direction2, 0.00800000037997961f, 0.20000000298023224f, k, 0);
    matrix_from_angles_xyz_us(&o->quat, o->angles);
    o->quat2 = o->quat;
}
/* localdecomp:end func_L39_00544798 */
