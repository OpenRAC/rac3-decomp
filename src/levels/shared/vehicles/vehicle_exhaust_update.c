#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_exhaust_update.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/pad.h"


/* declared by functions of L18_003514B8.c, which this file was cut from */

/* localdecomp:start func_L18_00352AF8 */

extern f32 angle_sub(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern f32 vec_length(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 particle_spawn_jet(void *, void *, void *, void *, s32);
extern void vec_scale(void *, void *, f32);
__asm__(".extern D_L18_001DD358, 8");
extern VehicleExhaustUpdateView vehicle_exhaust_jet_params[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L18_001DD388, 4");
extern f32 vehicle_exhaust_jitter;
__asm__(".extern D_L18_001DD38C, 4");
extern f32 vehicle_exhaust_speed_min;
__asm__(".extern D_L18_001DD390, 4");
extern f32 vehicle_exhaust_speed_max;
__asm__(".extern D_L18_001DD394, 4");
extern f32 vehicle_exhaust_speed_scale_min;
__asm__(".extern D_L18_001DD398, 4");
extern f32 vehicle_exhaust_speed_scale_max;

/* Spawns the exhaust jets from the vehicle's two engine joints (6 and 7), longer the faster it
   goes. */
void vehicle_exhaust_update(struct Moby *moby) {
    struct VehicleVars *pvars = moby->pvar;
    f32 yaw;
    f32 pitch;
    f32 speed_scale;
    s32 i;
    s32 color_set;
    VehicleExhaustUpdateView jet_velocity;
    VehicleExhaustUpdateView nozzle_pos;
    VehicleExhaustUpdateView jet_pos_a;
    VehicleExhaustUpdateView jet_pos_b;
    VehicleExhaustUpdateView jet_pos_c;

    yaw = angle_sub(moby->rotation.y, pvars->angles.y);
    pitch = pvars->angles.z;
    *(vu0_q *)&jet_velocity = 0;
    speed_scale = vec_length(&pvars->drift_offset) / 0.48000002f;
    if (speed_scale > 1.0f) {
        speed_scale = 1.0f;
    } else if (speed_scale < 0.5f) {
        speed_scale = 0.5f;
    }
    color_set = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position(moby, i == 0 ? 6 : 7, &nozzle_pos);
        nozzle_pos.v[3] = 0.0f;
        jet_pos_a = nozzle_pos;
        jet_pos_b = nozzle_pos;
        jet_pos_c = nozzle_pos;
        vec_jitter(&jet_pos_a, vehicle_exhaust_jitter);
        vec_jitter(&jet_pos_b, vehicle_exhaust_jitter);
        vec_jitter(&jet_pos_c, vehicle_exhaust_jitter);
        dir_from_angles(&jet_velocity, -(rand_range(vehicle_exhaust_speed_min, vehicle_exhaust_speed_max) * 0.020000001f) * speed_scale, pitch, yaw);
        particle_spawn_jet(moby, &jet_pos_a, &jet_velocity, &vehicle_exhaust_jet_params[color_set][0], 1);
        vec_scale(&jet_velocity, &jet_velocity, rand_range(vehicle_exhaust_speed_scale_min, vehicle_exhaust_speed_scale_max));
        particle_spawn_jet(moby, &jet_pos_b, &jet_velocity, &vehicle_exhaust_jet_params[color_set][1], 1);
        vec_scale(&jet_velocity, &jet_velocity, rand_range(vehicle_exhaust_speed_scale_min, vehicle_exhaust_speed_scale_max));
        particle_spawn_jet(moby, &jet_pos_c, &jet_velocity, &vehicle_exhaust_jet_params[color_set][2], 1);
    }
}
/* localdecomp:end func_L18_00352AF8 */

/* localdecomp:start func_L18_00352D30 */
extern struct Hero hero;
extern u8 *hero_pad;
extern u8 camera_setting[];
extern VehicleCameraMoveView camera_invert_h_options[];
extern f32 approach_float(f32 *, f32, f32);
extern void vehicle_exhaust_update(struct Moby *);
extern f32 angle_add(f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_from_angles_xyz(void *, void *);

/* Animates the vehicle's moving parts from the pad sticks while the hero rides it (and settles
   them otherwise), then emits the exhaust. */
void vehicle_animate_parts(struct Moby *moby) {
    struct VehicleVars *pvars;
    struct Pad *pad;
    f32 flap_a;
    f32 flap_b;
    f32 rudder;
    f32 stick;
    f32 stick_abs;
    f32 z;
    f32 invert_sign;
    f32 t;
    s32 pad_index;

    pvars = moby->pvar;
    flap_a = 0.0f;
    flap_b = 0.0f;
    rudder = 0.0f;
    pad = hero_pad;
    if (hero.state != 0x31) {
        approach_float(&pvars->rotor_speed, 0.05235988f, 0.0034906587f);
    } else {
        stick = hero.stick_x;
        stick_abs = fabs_asm(stick);
        if (stick > 0.0f) {
            flap_b = stick_abs * -0.6f;
        } else if (stick < 0.0f) {
            flap_a = stick_abs * -0.6f;
        }
        rudder = stick * 0.3f;
        stick = hero.stick_y;
        stick_abs = fabs_asm(stick);
        if (stick > 0.0f) {
            z = stick_abs * 0.5f;
            flap_b += z;
            flap_a += z;
        } else if (stick < 0.0f) {
            z = stick_abs * -0.6f;
            flap_b += z;
            flap_a += z;
        }
        pad_index = camera_setting[0];
        invert_sign = 1.0f;
        if (*(u32 *)&camera_invert_h_options[pad_index].v != 0) {
            invert_sign = -1.0f;
        }
        if (pad_index == 0) {
            invert_sign = 1.0f;
        }
        stick = pad->analog[0] * invert_sign;
        stick_abs = fabs_asm(stick);
        if (stick > 0.0f) {
            flap_b += stick_abs * -0.6f;
            flap_a += stick_abs * 0.5f;
        } else if (stick < 0.0f) {
            flap_b += stick_abs * 0.5f;
            flap_a += stick_abs * -0.6f;
        }
        if (flap_b > 0.5f) {
            flap_b = 0.5f;
        }
        if (flap_b < -0.6f) {
            flap_b = -0.6f;
        }
        if (flap_a > 0.5f) {
            flap_a = 0.5f;
        }
        if (flap_a < -0.6f) {
            flap_a = -0.6f;
        }
        rudder += stick * 0.3f;
        if (rudder > 0.3f) {
            rudder = 0.3f;
        }
        if (rudder < -0.3f) {
            rudder = -0.3f;
        }
        if (pvars->reversing == 0) {
            t = flap_b;
            flap_b = flap_a;
            flap_a = t;
        }
    }
    vehicle_exhaust_update(moby);
    pvars->rotor_angle = angle_sub(pvars->rotor_angle, pvars->rotor_speed);
    pvars->rotor_angle2 = angle_add(pvars->rotor_angle2, pvars->rotor_speed);
    quat_from_axis_rotation(pvars->unk_A0, 2, pvars->rotor_angle);
    quat_from_axis_rotation(pvars->unk_E0, 2, pvars->rotor_angle2);
    approach_float(&pvars->unk_394, flap_b, 0.034906588f);
    approach_float(&pvars->unk_39C, flap_a, 0.034906588f);
    quat_from_axis_rotation(pvars->unk_120, 1, pvars->unk_394);
    quat_from_axis_rotation(pvars->unk_160, 1, pvars->unk_39C);
    t = angle_add(pvars->unk_350, pvars->unk_2B0.y);
    angle_spring(&pvars->angles.y, -t, &pvars->direction_3A4, 0.028800001f, 0.21600002f, 0.034906588f, 0);
    angle_spring(&pvars->angles.z, pvars->reversing != 0 ? -rudder : rudder, &pvars->direction_3A8, 0.011520001f, 0.28800002f, 0.034906588f, 0);
    matrix_from_angles_xyz(&pvars->quat, &pvars->angles);
    pvars->quat2 = pvars->quat;
}
/* localdecomp:end func_L18_00352D30 */

/* localdecomp:start func_L18_00353110 */
/* Restores the position saved after last frame's movement: only the height on flat levels, the
   whole position on round worlds. */
void vehicle_restore_position(struct Moby *moby) {
    struct VehicleRestorePositionVars *pvars = moby->pvar;

    if (pvars->unk_3BC != 0) {
        moby->position.z = pvars->position_z;
    } else {
        moby->position = pvars->unk_420;
    }
}
/* localdecomp:end func_L18_00353110 */
