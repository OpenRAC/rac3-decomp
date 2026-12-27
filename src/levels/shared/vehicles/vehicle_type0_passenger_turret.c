#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_movie.h"

/* declared by functions of L39_00530DE0.c, which this file was cut from */

/* localdecomp:start func_L39_00530E18 */
#include "vu0.h"

extern void moby_joint14_position(int, vu0_q *);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void fps_cam_init(void *, void *, f32, f32, struct Moby *);
extern f32 vec_length(void *);
extern void mp_auto_aim_search();
extern void fps_cam_update_mp(void *, void *, void *, void *, void *, s32, f32);
extern void fps_cam_apply_to_scripted_mp(void *, s32);
extern f32 angle_sub(f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void moby_point_position(void *, s32, void *);
extern void moby_aim_point_mp(s32, void *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, f32, f32, s32, s32, f32, f32, f32, f32, f32);
extern s32 colour_lerp(f32, u32, u32);
extern f32 vec_distance(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern u8 *laser_bolt_spawn(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void moby_play_sound_mp(s32, s32, void *);
extern int rumble_start_id(unsigned int, int);
extern s32 shot_event_send(void *, s32, void *, s32, void *);
extern s32 timer_tick_short(void *);
extern void camera_end_current(s32, s32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);

extern struct MpPlayerSettings mp_player_settings;
__asm__(".extern D_L39_00242930, 16");
extern s32 zero_vector;
__asm__(".extern D_L39_0024AC34, 4");
extern f32 vehicle_type0_turret_cam_min_pitch;
__asm__(".extern D_L39_0024AC38, 4");
extern f32 vehicle_type0_turret_cam_max_pitch;
__asm__(".extern D_L39_0024AC3C, 4");
extern f32 vehicle_type0_turret_cam_pitch_offset;
extern vu0_q vehicle_type0_turret_cam_offset __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AC40, 8");
__asm__(".extern D_L39_0024AC50, 4");
extern f32 vehicle_type0_turret_cam_look_scale;
__asm__(".extern D_L39_0024ABDC, 4");
extern f32 vehicle_type0_turret_bolt_damage;
__asm__(".extern D_L39_0024AB38, 4");
extern s32 vehicle_type0_turret_fire_rumble_id;

/* The passenger's turret: while a local passenger is aboard it sets up and aims the turret
   camera from the pad, marks the target and fires alternately from two muzzle joints every 8
   frames; without one it eases the turret back to rest. */
void vehicle_type0_passenger_turret(struct Moby *moby) {
    vu0_v4 muzzle;
    vu0_v4 shot_velocity;
    vu0_q seat_pos;
    vu0_q target_point;
    vu0_q lead;
    s32 colors;
    struct VehicleType0Vars *pvars = moby->pvar;
    struct VehicleType0Record2 *vehicle = pvars->vehicle;
    struct VehicleRecord *passenger = vehicle->passenger;
    f32 lock_blend;
    f32 fov;
    f32 scale;
    f32 pitch;
    f32 yaw;
    void *vehicle_moby;
    f32 marker_alpha;
    f32 r;
    f32 target_distance;
    s32 marker_color;

    if (passenger->unk_1A14 != 0 && vehicle->unk_308 > 0.0f && moby->class_byte != 10 && moby->class_byte != 11 &&
        moby->class_byte != 7 && moby->class_byte != 8) {
        if (pvars->player == -1 || pvars->player == 99) {
            if (pvars->rotation_z == -999.0f) {
                pvars->rotation_z = moby->rotation.z;
            }
            vehicle->unk_220.x = 0.0f;
            vehicle->unk_220.y = pvars->last_yaw;
            vehicle->unk_220.z = pvars->rotation_z;
            vehicle->unk_210 = vehicle->unk_220;
            pvars->player = passenger->player;
            camera_scripted_set_mp(passenger->player, passenger->camera, (u8 *)passenger->camera + 0x10, 3, 60, 0);
            pvars->frames_left = 0;
            moby_joint14_position((int)moby, &seat_pos);
            fps_cam_init(&pvars->cam, &seat_pos, moby->rotation.z, 0.0f, moby);
            pvars->unk_150 = 1;
            if (mp_player_settings.time[passenger->controller] != 2) {
                pvars->unk_150 = 9;
            }
            pitch = vehicle_type0_turret_cam_max_pitch * 0.017453292f;
            yaw = vehicle_type0_turret_cam_min_pitch * 0.017453292f;
            pvars->unk_190 = 75.0f;
            pvars->pitch = pitch;
            pvars->yaw = yaw;
            fov = vec_length(&vehicle_type0_turret_cam_offset);
            scale = vehicle_type0_turret_cam_look_scale;
            pvars->fov = fov;
            pvars->unk_D8 *= scale;
            pvars->unk_B8 *= scale;
            pvars->unk_BC *= scale;
            pvars->unk_152 = passenger->unk_1282;
            pvars->unk_154 = mp_auto_aim_search;
            pvars->player2 = passenger->player;
            pvars->controller = passenger->controller;
            pvars->passenger = passenger;
            *(vu0_q *)&pvars->unk_130 = vehicle_type0_turret_cam_offset;
            *(vu0_q *)&pvars->unk_140 = *(vu0_q *)&zero_vector;
            pvars->unk_140.y = vehicle_type0_turret_cam_pitch_offset * 0.017453292f;
            return;
        }
        moby_joint14_position((int)moby, &seat_pos);
        fps_cam_update_mp(&pvars->cam, passenger->unk_2534, &seat_pos, pvars->unk_620, &seat_pos,
                          mp_player_settings.time[passenger->controller] == 2 ? 2 : -1, 1.0f);
        lock_blend = 0.0f;
        fps_cam_apply_to_scripted_mp(&pvars->cam, pvars->player);
        pvars->rotation_z = pvars->rotation_z2;
        pvars->last_yaw = pvars->unk_D0;
        r = angle_sub(pvars->rotation_z, moby->rotation.z);
        quat_from_axis_rotation(pvars->unk_570, 2, r);
        quat_from_axis_rotation(&pvars->unk_5B0, 1, pvars->last_yaw);
        pvars->unk_5F0 = pvars->unk_5B0;
        moby_point_position(moby, vehicle->unk_2FF ? 0x12 : 0x11, &muzzle);
        if (pvars->unk_120 >= 0.85f) {
            lock_blend = (pvars->unk_120 - 0.85f) / (1.0f - 0.85f);
        }
        if (lock_blend != 0.0f) {
            moby_aim_point_mp(pvars->target_moby, &target_point, 0);
            if (passenger->unk_1A14 != 0) {
                reticle_marker_add(passenger->player, moby, 0x800F0FFF, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            marker_color = colour_lerp(lock_blend, 0xFF0FFFFF, 0xFF0F0FFF);
            target_distance = vec_distance(&muzzle, &target_point);
            marker_alpha = fabs_asm(0.9f - target_distance * 0.65f / 150.0f);
            vehicle_moby = vehicle->vehicle_moby;
            if (passenger->unk_1A14 != 0) {
                reticle_marker_add(passenger->player, vehicle_moby, marker_color, &target_point, 0x26, marker_alpha, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            vec_scale(&lead, &pvars->unk_110, target_distance / 1.8000001f * lock_blend);
            vec_add_ba(&target_point, &target_point, &lead);
            vec_sub_ab(&shot_velocity, &target_point, &muzzle);
        } else {
            if (passenger->unk_1A14 != 0) {
                reticle_marker_add(passenger->player, moby, 0x800FFF0F, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            vec_sub_ab(&shot_velocity, &pvars->unk_180, &muzzle);
        }
        if (vec3_dot(&shot_velocity, &pvars->cam) > 0.0f) {
            vec_set_length(&shot_velocity, &shot_velocity, 1.8000001f);
        } else {
            vec_set_length(&shot_velocity, &pvars->cam, 1.8000001f);
        }
        if (passenger->unk_320 == 0 && (((struct VehicleType0DriverFireRecord *)passenger->unk_2534)->unk_1A0 & 0x28) &&
            pvars->timer <= 0) {
            struct Moby *bolt;
            s32 controller;
            controller = passenger->controller;
            colors = 0x80000000;
            bolt = laser_bolt_spawn(&muzzle, &shot_velocity, moby, 1, &colors, controller, 0xFFFFFFFF, 4.0f, vehicle_type0_turret_bolt_damage);
            moby_play_sound_mp(3, 0, moby);
            rumble_start_id(vehicle_type0_turret_fire_rumble_id, (s32)passenger->unk_2534);
            if (bolt != 0) {
                s32 r = shot_event_send(passenger, 7, bolt, pvars->target_moby, &shot_velocity);
                ((struct VehicleType0PassengerTurretVars *)bolt->pvar)->unk_44 = r;
                ((struct VehicleType0PassengerTurretVars *)bolt->pvar)->unk_24 = 50;
                ((struct VehicleType0PassengerTurretVars *)bolt->pvar)->unk_28 = 0.016666668f;
                vehicle->unk_2FF ^= 1;
                pvars->timer = 8;
            }
        }
        timer_tick_short(&pvars->timer);
        vehicle->unk_210.y = pvars->last_yaw;
        vehicle->unk_210.z = pvars->rotation_z;
        return;
    }
    if (pvars->player == -1) {
        if (pvars->rotation_z == -999.0f) {
            pvars->rotation_z = moby->rotation.z;
        }
        vehicle->unk_220.x = 0.0f;
        vehicle->unk_220.y = pvars->last_yaw;
        vehicle->unk_220.z = pvars->rotation_z;
        pvars->player = 99;
        pvars->frames_left = 0;
        return;
    }
    if (pvars->player != 99 && moby->class_byte == 9) {
        moby_joint14_position((int)moby, &seat_pos);
        ((struct VehicleType0DriverFireRecord *)passenger->unk_2534)->unk_108 = 0;
        ((struct VehicleType0DriverFireRecord *)passenger->unk_2534)->unk_10C = 0;
        ((struct VehicleType0DriverFireRecord *)passenger->unk_2534)->unk_100 = 0;
        ((struct VehicleType0DriverFireRecord *)passenger->unk_2534)->unk_104 = 0;
        fps_cam_update_mp(&pvars->cam, passenger->unk_2534, &seat_pos, pvars->unk_620, &seat_pos, -1, 1.0f);
        fps_cam_apply_to_scripted_mp(&pvars->cam, pvars->player);
    }
    if (moby->class_byte == 11 && pvars->player != 99) {
        camera_end_current(pvars->player, 0);
    }
    angle_spring((s32)(&pvars->rotation_z), vehicle->unk_220.z, (s32)(pvars->unk_740), 0.020943953f,
                      0.0034906587f, 0.10471976f, 0);
    angle_spring((s32)(&pvars->last_yaw), vehicle->unk_220.y, (s32)(&pvars->unk_740[4]), 0.020943953f,
                      0.0034906587f, 0.06981318f, 0);
    r = angle_sub(pvars->rotation_z, moby->rotation.z);
    quat_from_axis_rotation(pvars->unk_570, 2, r);
    quat_from_axis_rotation(&pvars->unk_5B0, 1, pvars->last_yaw);
    pvars->unk_5F0 = pvars->unk_5B0;
}
/* localdecomp:end func_L39_00530E18 */
