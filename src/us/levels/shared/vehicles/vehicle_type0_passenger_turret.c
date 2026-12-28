#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_005307D0 */
#include "vu0.h"

extern void moby_joint14_position(int, vu0_q *);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void fps_cam_init_us(void *, void *, f32, f32, struct Moby *);
extern f32 vec_length_us(void *);
extern void mp_auto_aim_search();
extern void fps_cam_update_mp_us(void *, void *, void *, void *, void *, s32, f32);
extern void fps_cam_apply_to_scripted_mp(void *, s32);
extern f32 angle_sub_us(f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_aim_point_mp(s32, void *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, f32, f32, s32, s32, f32, f32, f32, f32, f32);
extern s32 colour_lerp_us(f32, u32, u32);
extern f32 vec_distance_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern u8 *laser_bolt_spawn_us(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void moby_play_sound_mp(s32, s32, void *);
extern int rumble_start_id(unsigned int, int);
extern s32 shot_event_send_us(void *, s32, void *, s32, void *);
extern s32 timer_tick_short_us(void *);
extern void camera_end_current(s32, s32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);

extern struct MpPlayerSettings mp_player_settings_us;
__asm__(".extern D_L39_00242AB0, 16");
extern s32 zero_vector_mp_us;
__asm__(".extern D_L39_0024AD44, 4");
extern f32 vehicle_type0_turret_cam_min_pitch_us;
__asm__(".extern D_L39_0024AD48, 4");
extern f32 vehicle_type0_turret_cam_max_pitch_us;
__asm__(".extern D_L39_0024AD4C, 4");
extern f32 vehicle_type0_turret_cam_pitch_offset_us;
extern vu0_q D_L39_0024AD50_005307D0 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AD50_005307D0, 8");
__asm__(".extern D_L39_0024AD60_005307D0, 4");
extern f32 D_L39_0024AD60_005307D0;
__asm__(".extern D_L39_0024ACEC, 4");
extern f32 vehicle_type0_turret_bolt_damage_us;
__asm__(".extern D_L39_0024AC48, 4");
extern s32 vehicle_type0_turret_fire_rumble_id_us;

/* The passenger's turret: while a local passenger is aboard it sets up and aims the turret camera
   from the pad, marks the target and fires alternately from two muzzle joints every 8 frames;
   without one it eases the turret back to rest. */
void vehicle_type0_passenger_turret_us(struct Moby *a0) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_q q;
    vu0_q v30;
    vu0_q v40;
    s32 m;
    struct VehicleType0Vars *vars = a0->pvar;
    struct VehicleType0Record2 *cam = vars->vehicle;
    struct VehicleRecord *pl = cam->passenger;
    f32 t;
    f32 fov;
    f32 scale;
    f32 pitch;
    f32 yaw;
    void *tgt;
    f32 a;
    f32 r;
    f32 d;
    s32 col;

    if (pl->unk_1A14 != 0 && cam->unk_308 > 0.0f && a0->class_byte != 10 && a0->class_byte != 11 &&
        a0->class_byte != 7 && a0->class_byte != 8) {
        if (vars->player == -1 || vars->player == 99) {
            if (vars->rotation_z == -999.0f) {
                vars->rotation_z = a0->rotation.z;
            }
            cam->unk_220.x = 0.0f;
            cam->unk_220.y = vars->last_yaw;
            cam->unk_220.z = vars->rotation_z;
            cam->unk_210 = cam->unk_220;
            vars->player = pl->player;
            camera_scripted_set_mp(pl->player, pl->camera, (u8 *)pl->camera + 0x10, 3, 60, 0);
            vars->frames_left = 0;
            moby_joint14_position((int)a0, &q);
            fps_cam_init_us(&vars->cam, &q, a0->rotation.z, 0.0f, a0);
            vars->unk_150 = 1;
            if (mp_player_settings_us.time[pl->controller] != 2) {
                vars->unk_150 = 9;
            }
            pitch = vehicle_type0_turret_cam_max_pitch_us * DEG_TO_RAD(1.0f);
            yaw = vehicle_type0_turret_cam_min_pitch_us * DEG_TO_RAD(1.0f);
            vars->unk_190 = 75.0f;
            vars->pitch = pitch;
            vars->yaw = yaw;
            fov = vec_length_us(&D_L39_0024AD50_005307D0);
            scale = D_L39_0024AD60_005307D0;
            vars->fov = fov;
            vars->unk_D8 *= scale;
            vars->unk_B8 *= scale;
            vars->unk_BC *= scale;
            vars->unk_152 = pl->unk_1282;
            vars->unk_154 = mp_auto_aim_search;
            vars->player2 = pl->player;
            vars->controller = pl->controller;
            vars->passenger = pl;
            *(vu0_q *)&vars->unk_130 = D_L39_0024AD50_005307D0;
            *(vu0_q *)&vars->unk_140 = *(vu0_q *)&zero_vector_mp_us;
            vars->unk_140.y = vehicle_type0_turret_cam_pitch_offset_us * DEG_TO_RAD(1.0f);
            return;
        }
        moby_joint14_position((int)a0, &q);
        fps_cam_update_mp_us(&vars->cam, pl->unk_2534, &q, vars->unk_620, &q,
                          mp_player_settings_us.time[pl->controller] == 2 ? 2 : -1, 1.0f);
        t = 0.0f;
        fps_cam_apply_to_scripted_mp(&vars->cam, vars->player);
        vars->rotation_z = vars->rotation_z2;
        vars->last_yaw = vars->unk_D0;
        r = angle_sub_us(vars->rotation_z, a0->rotation.z);
        quat_from_axis_rotation_us(vars->unk_570, 2, r);
        quat_from_axis_rotation_us(&vars->unk_5B0, 1, vars->last_yaw);
        vars->unk_5F0 = vars->unk_5B0;
        moby_point_position_us(a0, cam->unk_2FF ? 0x12 : 0x11, &v0);
        if (vars->unk_120 >= 0.85f) {
            t = (vars->unk_120 - 0.85f) / (1.0f - 0.85f);
        }
        if (t != 0.0f) {
            moby_aim_point_mp(vars->target_moby, &v30, 0);
            if (pl->unk_1A14 != 0) {
                reticle_marker_add(pl->player, a0, 0x800F0FFF, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            col = colour_lerp_us(t, 0xFF0FFFFF, 0xFF0F0FFF);
            d = vec_distance_us(&v0, &v30);
            a = fabs_asm(0.9f - d * 0.65f / 150.0f);
            tgt = cam->vehicle_moby;
            if (pl->unk_1A14 != 0) {
                reticle_marker_add(pl->player, tgt, col, &v30, 0x26, a, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            vec_scale_us(&v40, &vars->unk_110, d / 1.50000011921f * t);
            vec_add_ba(&v30, &v30, &v40);
            vec_sub_ab(&v10, &v30, &v0);
        } else {
            if (pl->unk_1A14 != 0) {
                reticle_marker_add(pl->player, a0, 0x800FFF0F, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            vec_sub_ab(&v10, &vars->unk_180, &v0);
        }
        if (vec3_dot_us(&v10, &vars->cam) > 0.0f) {
            vec_set_length_us(&v10, &v10, 1.50000011921f);
        } else {
            vec_set_length_us(&v10, &vars->cam, 1.50000011921f);
        }
        if (pl->unk_320 == 0 && (((struct VehicleType0DriverFireRecord *)pl->unk_2534)->unk_1A0 & 0x28) &&
            vars->timer <= 0) {
            struct Moby *m2;
            s32 idx;
            idx = pl->controller;
            m = 0x80000000;
            m2 = laser_bolt_spawn_us(&v0, &v10, a0, 1, &m, idx, 0xFFFFFFFF, 4.0f, vehicle_type0_turret_bolt_damage_us);
            moby_play_sound_mp(3, 0, a0);
            rumble_start_id(vehicle_type0_turret_fire_rumble_id_us, (s32)pl->unk_2534);
            if (m2 != 0) {
                s32 r = shot_event_send_us(pl, 7, m2, vars->target_moby, &v10);
                ((struct VehicleType0PassengerTurretVars *)m2->pvar)->unk_44 = r;
                ((struct VehicleType0PassengerTurretVars *)m2->pvar)->unk_24 = 60;
                ((struct VehicleType0PassengerTurretVars *)m2->pvar)->unk_28 = NTSC_FRAME_TIME;
                cam->unk_2FF ^= 1;
                vars->timer = 10;
            }
        }
        timer_tick_short_us(&vars->timer);
        cam->unk_210.y = vars->last_yaw;
        cam->unk_210.z = vars->rotation_z;
        return;
    }
    if (vars->player == -1) {
        if (vars->rotation_z == -999.0f) {
            vars->rotation_z = a0->rotation.z;
        }
        cam->unk_220.x = 0.0f;
        cam->unk_220.y = vars->last_yaw;
        cam->unk_220.z = vars->rotation_z;
        vars->player = 99;
        vars->frames_left = 0;
        return;
    }
    if (vars->player != 99 && a0->class_byte == 9) {
        moby_joint14_position((int)a0, &q);
        ((struct VehicleType0DriverFireRecord *)pl->unk_2534)->unk_108 = 0;
        ((struct VehicleType0DriverFireRecord *)pl->unk_2534)->unk_10C = 0;
        ((struct VehicleType0DriverFireRecord *)pl->unk_2534)->unk_100 = 0;
        ((struct VehicleType0DriverFireRecord *)pl->unk_2534)->unk_104 = 0;
        fps_cam_update_mp_us(&vars->cam, pl->unk_2534, &q, vars->unk_620, &q, -1, 1.0f);
        fps_cam_apply_to_scripted_mp(&vars->cam, vars->player);
    }
    if (a0->class_byte == 11 && vars->player != 99) {
        camera_end_current(vars->player, 0);
    }
    angle_spring((s32)(&vars->rotation_z), cam->unk_220.z, (s32)(vars->unk_740), (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED),
                      (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, 0);
    angle_spring((s32)(&vars->last_yaw), cam->unk_220.y, (s32)(&vars->unk_740[4]), (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED),
                      (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME, 0);
    r = angle_sub_us(vars->rotation_z, a0->rotation.z);
    quat_from_axis_rotation_us(vars->unk_570, 2, r);
    quat_from_axis_rotation_us(&vars->unk_5B0, 1, vars->last_yaw);
    vars->unk_5F0 = vars->unk_5B0;
}
/* localdecomp:end func_L39_005307D0 */
