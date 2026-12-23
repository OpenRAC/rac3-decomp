#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00530DE0.c, which this file was cut from */
typedef int Q_00530798 __attribute__((mode(TI)));

/* localdecomp:start func_L39_00530E18 */
#include "vu0.h"

extern void moby_joint14_position(int, Q_00530798 *);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void fps_cam_init(void *, void *, f32, f32, u8 *);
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

typedef struct {
    u8 pad[0xA4];
    u8 fA4[4];
} G_00530E18;
extern G_00530E18 mp_player_settings;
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
void vehicle_type0_passenger_turret(u8 *moby) {
    vu0_v4 muzzle;
    vu0_v4 shot_velocity;
    Q_00530798 seat_pos;
    vu0_q target_point;
    vu0_q lead;
    s32 colors;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x6D0);
    u8 *passenger = *(u8 **)(vehicle + 0x2DC);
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

    if (passenger[0x1A14] != 0 && *(f32 *)(vehicle + 0x308) > 0.0f && moby[0xBC] != 10 && moby[0xBC] != 11 &&
        moby[0xBC] != 7 && moby[0xBC] != 8) {
        if (*(s32 *)(pvars + 0x72C) == -1 || *(s32 *)(pvars + 0x72C) == 99) {
            if (*(f32 *)(pvars + 0x724) == -999.0f) {
                *(f32 *)(pvars + 0x724) = *(f32 *)(moby + 0xF8);
            }
            *(f32 *)(vehicle + 0x220) = 0.0f;
            *(f32 *)(vehicle + 0x224) = *(f32 *)(pvars + 0x728);
            *(f32 *)(vehicle + 0x228) = *(f32 *)(pvars + 0x724);
            *(vu0_q *)(vehicle + 0x210) = *(vu0_q *)(vehicle + 0x220);
            *(s32 *)(pvars + 0x72C) = passenger[0x24C9];
            camera_scripted_set_mp(passenger[0x24C9], *(u8 **)(passenger + 0x2530), *(u8 **)(passenger + 0x2530) + 0x10, 3, 60, 0);
            *(s32 *)(pvars + 0x730) = 0;
            moby_joint14_position((int)moby, &seat_pos);
            fps_cam_init(pvars + 0x70, &seat_pos, *(f32 *)(moby + 0xF8), 0.0f, moby);
            *(s16 *)(pvars + 0x150) = 1;
            if (mp_player_settings.fA4[*(s32 *)(passenger + 0x2544)] != 2) {
                *(s16 *)(pvars + 0x150) = 9;
            }
            pitch = vehicle_type0_turret_cam_max_pitch * 0.017453292f;
            yaw = vehicle_type0_turret_cam_min_pitch * 0.017453292f;
            *(f32 *)(pvars + 0x190) = 75.0f;
            *(f32 *)(pvars + 0x124) = pitch;
            *(f32 *)(pvars + 0x128) = yaw;
            fov = vec_length(&vehicle_type0_turret_cam_offset);
            scale = vehicle_type0_turret_cam_look_scale;
            *(f32 *)(pvars + 0x194) = fov;
            *(f32 *)(pvars + 0xD8) *= scale;
            *(f32 *)(pvars + 0xB8) *= scale;
            *(f32 *)(pvars + 0xBC) *= scale;
            *(s16 *)(pvars + 0x152) = *(u16 *)(passenger + 0x1282);
            *(void **)(pvars + 0x154) = mp_auto_aim_search;
            *(s32 *)(pvars + 0x19C) = passenger[0x24C9];
            *(s32 *)(pvars + 0x1A8) = *(s32 *)(passenger + 0x2544);
            *(u8 **)(pvars + 0x1A0) = passenger;
            *(vu0_q *)(pvars + 0x130) = vehicle_type0_turret_cam_offset;
            *(vu0_q *)(pvars + 0x140) = *(vu0_q *)&zero_vector;
            *(f32 *)(pvars + 0x144) = vehicle_type0_turret_cam_pitch_offset * 0.017453292f;
            return;
        }
        moby_joint14_position((int)moby, &seat_pos);
        fps_cam_update_mp(pvars + 0x70, *(void **)(passenger + 0x2534), &seat_pos, pvars + 0x620, &seat_pos,
                          mp_player_settings.fA4[*(s32 *)(passenger + 0x2544)] == 2 ? 2 : -1, 1.0f);
        lock_blend = 0.0f;
        fps_cam_apply_to_scripted_mp(pvars + 0x70, *(s32 *)(pvars + 0x72C));
        *(f32 *)(pvars + 0x724) = *(f32 *)(pvars + 0xB0);
        *(f32 *)(pvars + 0x728) = *(f32 *)(pvars + 0xD0);
        r = angle_sub(*(f32 *)(pvars + 0x724), *(f32 *)(moby + 0xF8));
        quat_from_axis_rotation(pvars + 0x570, 2, r);
        quat_from_axis_rotation(pvars + 0x5B0, 1, *(f32 *)(pvars + 0x728));
        *(vu0_q *)(pvars + 0x5F0) = *(vu0_q *)(pvars + 0x5B0);
        moby_point_position(moby, vehicle[0x2FF] ? 0x12 : 0x11, &muzzle);
        if (*(f32 *)(pvars + 0x120) >= 0.85f) {
            lock_blend = (*(f32 *)(pvars + 0x120) - 0.85f) / (1.0f - 0.85f);
        }
        if (lock_blend != 0.0f) {
            moby_aim_point_mp(*(s32 *)(pvars + 0xFC), &target_point, 0);
            if (passenger[0x1A14] != 0) {
                reticle_marker_add(passenger[0x24C9], moby, 0x800F0FFF, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            marker_color = colour_lerp(lock_blend, 0xFF0FFFFF, 0xFF0F0FFF);
            target_distance = vec_distance(&muzzle, &target_point);
            marker_alpha = fabs_asm(0.9f - target_distance * 0.65f / 150.0f);
            vehicle_moby = *(void **)(vehicle + 0x2D0);
            if (passenger[0x1A14] != 0) {
                reticle_marker_add(passenger[0x24C9], vehicle_moby, marker_color, &target_point, 0x26, marker_alpha, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            vec_scale(&lead, pvars + 0x110, target_distance / 1.8000001f * lock_blend);
            vec_add_ba(&target_point, &target_point, &lead);
            vec_sub_ab(&shot_velocity, &target_point, &muzzle);
        } else {
            if (passenger[0x1A14] != 0) {
                reticle_marker_add(passenger[0x24C9], moby, 0x800FFF0F, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            vec_sub_ab(&shot_velocity, pvars + 0x180, &muzzle);
        }
        if (vec3_dot(&shot_velocity, pvars + 0x70) > 0.0f) {
            vec_set_length(&shot_velocity, &shot_velocity, 1.8000001f);
        } else {
            vec_set_length(&shot_velocity, pvars + 0x70, 1.8000001f);
        }
        if (*(s16 *)(passenger + 0x320) == 0 && (*(s32 *)(*(u8 **)(passenger + 0x2534) + 0x1A0) & 0x28) &&
            *(s16 *)(pvars + 0x716) <= 0) {
            u8 *bolt;
            s32 controller;
            controller = *(s32 *)(passenger + 0x2544);
            colors = 0x80000000;
            bolt = laser_bolt_spawn(&muzzle, &shot_velocity, moby, 1, &colors, controller, 0xFFFFFFFF, 4.0f, vehicle_type0_turret_bolt_damage);
            moby_play_sound_mp(3, 0, moby);
            rumble_start_id(vehicle_type0_turret_fire_rumble_id, *(s32 *)(passenger + 0x2534));
            if (bolt != 0) {
                s32 r = shot_event_send(passenger, 7, bolt, *(s32 *)(pvars + 0xFC), &shot_velocity);
                *(s32 *)(*(u8 **)(bolt + 0x68) + 0x44) = r;
                *(s32 *)(*(u8 **)(bolt + 0x68) + 0x24) = 50;
                *(f32 *)(*(u8 **)(bolt + 0x68) + 0x28) = 0.016666668f;
                vehicle[0x2FF] ^= 1;
                *(s16 *)(pvars + 0x716) = 8;
            }
        }
        timer_tick_short(pvars + 0x716);
        *(f32 *)(vehicle + 0x214) = *(f32 *)(pvars + 0x728);
        *(f32 *)(vehicle + 0x218) = *(f32 *)(pvars + 0x724);
        return;
    }
    if (*(s32 *)(pvars + 0x72C) == -1) {
        if (*(f32 *)(pvars + 0x724) == -999.0f) {
            *(f32 *)(pvars + 0x724) = *(f32 *)(moby + 0xF8);
        }
        *(f32 *)(vehicle + 0x220) = 0.0f;
        *(f32 *)(vehicle + 0x224) = *(f32 *)(pvars + 0x728);
        *(f32 *)(vehicle + 0x228) = *(f32 *)(pvars + 0x724);
        *(s32 *)(pvars + 0x72C) = 99;
        *(s32 *)(pvars + 0x730) = 0;
        return;
    }
    if (*(s32 *)(pvars + 0x72C) != 99 && moby[0xBC] == 9) {
        moby_joint14_position((int)moby, &seat_pos);
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x108) = 0;
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x10C) = 0;
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x100) = 0;
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x104) = 0;
        fps_cam_update_mp(pvars + 0x70, *(void **)(passenger + 0x2534), &seat_pos, pvars + 0x620, &seat_pos, -1, 1.0f);
        fps_cam_apply_to_scripted_mp(pvars + 0x70, *(s32 *)(pvars + 0x72C));
    }
    if (moby[0xBC] == 11 && *(s32 *)(pvars + 0x72C) != 99) {
        camera_end_current(*(s32 *)(pvars + 0x72C), 0);
    }
    angle_spring((s32)(pvars + 0x724), *(f32 *)(vehicle + 0x228), (s32)(pvars + 0x740), 0.020943953f,
                      0.0034906587f, 0.10471976f, 0);
    angle_spring((s32)(pvars + 0x728), *(f32 *)(vehicle + 0x224), (s32)(pvars + 0x744), 0.020943953f,
                      0.0034906587f, 0.06981318f, 0);
    r = angle_sub(*(f32 *)(pvars + 0x724), *(f32 *)(moby + 0xF8));
    quat_from_axis_rotation(pvars + 0x570, 2, r);
    quat_from_axis_rotation(pvars + 0x5B0, 1, *(f32 *)(pvars + 0x728));
    *(vu0_q *)(pvars + 0x5F0) = *(vu0_q *)(pvars + 0x5B0);
}
/* localdecomp:end func_L39_00530E18 */
