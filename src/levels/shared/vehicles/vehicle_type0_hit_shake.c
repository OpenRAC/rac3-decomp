#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_type0_hit_shake.h"

/* localdecomp:start func_L39_0052D348 */
typedef struct { u8 p0[0x20]; f32 f20; s32 w24; s32 w28; s32 w2C; f32 f30; s32 w34; s32 w38; s32 w3C; f32 f40; s32 w44; s32 w48; u8 p4C[0x460 - 0x4C]; } MpCameraShakeView;
typedef struct { u8 p0[0x1A14]; u8 is_local; u8 p1A15[0x24C9 - 0x1A15]; u8 player_index; u8 p24CA[0x2534 - 0x24CA]; s32 w2534; } VehicleShakeOccupant;
typedef struct { u8 p0[0x2D8]; VehicleShakeOccupant *driver; VehicleShakeOccupant *passenger; } VehicleShakeRecord;
typedef struct { u8 p0[0x6D0]; VehicleShakeRecord *vehicle; } VehicleShakeVars;
typedef struct { u8 p0[0x68]; VehicleShakeVars *q; } VehicleShakeMoby;
extern MpCameraShakeView mp_game_cameras[];
extern int rumble_start_id(s32, s32);

/* Shakes the camera and starts rumble pattern 18 for each local occupant of the vehicle (driver
   and passenger); probably run when the vehicle takes a hit. */
void vehicle_type0_hit_shake(VehicleShakeMoby *moby) {
    VehicleShakeVars *pvars = moby->q;
    VehicleShakeOccupant *occupant = pvars->vehicle->driver;
    s32 passenger_index;
    if (occupant != 0 && occupant->is_local != 0) {
        rumble_start_id(0x12, occupant->w2534);
        (mp_game_cameras + occupant->player_index)->f20 = 0.3f;
        (mp_game_cameras + occupant->player_index)->w28 = 20;
        (mp_game_cameras + occupant->player_index)->w2C = 0;
        (mp_game_cameras + occupant->player_index)->f30 = 0.1f;
        (mp_game_cameras + occupant->player_index)->w38 = 20;
        (mp_game_cameras + occupant->player_index)->w2C = 0;
        (mp_game_cameras + occupant->player_index)->f40 = 0.01f;
        (mp_game_cameras + occupant->player_index)->w48 = 20;
        (mp_game_cameras + occupant->player_index)->w2C = 0;
    }
    occupant = pvars->vehicle->passenger;
    passenger_index = -1;
    if (occupant != 0 && occupant->is_local != 0) {
        rumble_start_id(0x12, occupant->w2534);
        passenger_index = occupant->player_index;
    }
    if (passenger_index >= 0) {
        (mp_game_cameras + passenger_index)->f20 = 0.3f;
        (mp_game_cameras + passenger_index)->w28 = 20;
        (mp_game_cameras + passenger_index)->w2C = 0;
        (mp_game_cameras + passenger_index)->f30 = 0.1f;
        (mp_game_cameras + passenger_index)->w38 = 20;
        (mp_game_cameras + passenger_index)->w2C = 0;
        (mp_game_cameras + passenger_index)->f40 = 0.01f;
        (mp_game_cameras + passenger_index)->w48 = 20;
        (mp_game_cameras + passenger_index)->w2C = 0;
    }
}
/* localdecomp:end func_L39_0052D348 */

/* localdecomp:start func_L39_0052D4E8 */
#include "vu0.h"

extern int rumble_start_id_0052D4E8(s32, s32);
extern void vec_scale(void *, void *, f32);
extern void *hero_aim_target_mp(void *, void *, void *, f32, f32, f32, f32, f32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_distance(void *, void *);
extern u8 *moby_damage_record(void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern f32 vec_length(void *);
extern s32 moby_get_guber(void *);
extern u8 *vehicle_find_by_moby(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *laser_bolt_spawn(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 shot_event_send(void *, s32, void *, void *, void *);
extern s32 timer_tick_short(void *);
__asm__(".extern D_L39_0024ABF0_0052D4E8, 4");
extern vu0_v4 vehicle_type0_muzzle_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AB3C_0052D4E8, 4");
extern f32 vehicle_type0_shot_lead;
__asm__(".extern D_L39_0024ABD4_0052D4E8, 4");
extern f32 vehicle_type0_bolt_damage;
__asm__(".extern D_L39_0024AB38_0052D4E8, 4");
extern s32 vehicle_type0_turret_fire_rumble_id;
__asm__(".extern D_L39_0024ABD0_0052D4E8, 4");
extern s32 D_L39_0024ABD0_0052D4E8;

/* The driver's gun: finds a target ahead, marks it, leads it by its velocity, and on a fire
   button spawns a bolt from one of two alternating gun points, then waits out the cooldown. */
void vehicle_type0_driver_fire(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x6D0);
    u8 *driver = *(u8 **)(vehicle + 0x2D8);
    u8 *m;
    u8 *target;
    u8 *target_body;
    u8 *bolt;
    u8 *target_record;
    u8 *target_guber;
    s32 state;
    s32 controller;
    s16 target_class;
    f32 scale;
    f32 range_ratio;
    f32 marker_alpha;
    s32 colors;
    vu0_v4 muzzle;
    vu0_v4 shot_velocity;
    vu0_v4 aim_dir;
    vu0_v4 target_point;
    vu0_v4 target_velocity;

    if (driver[0x1A14] == 0) {
        return;
    }
    if (*(s16 *)(driver + 0x320) > 0) {
        return;
    }
    if (*(f32 *)(vehicle + 0x308) <= 0.0f) {
        return;
    }
    state = moby[0xBC];
    if (state == 10) {
        return;
    }
    if (state == 11) {
        return;
    }
    if (state == 7) {
        return;
    }
    if (state == 8) {
        return;
    }
    *(s32 *)(*(u8 **)(vehicle + 0x2D0) + 0x98) = 0;
    *(vu0_q *)&aim_dir = *(vu0_q *)(*(u8 **)(vehicle + 0x2D0) + 0xC0);
    vec_scale(&muzzle, *(u8 **)(vehicle + 0x2D0) + 0xE0, 0.5f);
    vec_add_ab(&muzzle, &muzzle, *(u8 **)(vehicle + 0x2D0) + 0x10);
    target = hero_aim_target_mp(driver, &muzzle, &aim_dir, 0.08726646f, 0.17453292f, 70.0f, 0.6981317f, 0.2617994f, 1);
    *(s32 *)(*(u8 **)(vehicle + 0x2D0) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(vehicle + 0x2D0) + 0x24) + 0x10);
    vec_rotate_by_matrix(&muzzle, &vehicle_type0_muzzle_offsets[vehicle[0x2FE]], moby + 0xC0);
    vec_add_ab(&muzzle, &muzzle, moby + 0x10);
    if (target != 0) {
        scale = 0.1f;
        range_ratio = vec_distance(*(void **)(driver + 0x2530), target + 0x10) / 150.0f;
        target_record = moby_damage_record(target);
        if (target_record != 0) {
            scale = *(f32 *)(target_record + 0x10);
        }
        vec_scale(&target_point, target + 0xE0, scale);
        vec_add_ab(&target_point, target + 0x10, &target_point);
        marker_alpha = fabs_asm(0.9f - range_ratio * 0.65f);
        m = *(u8 **)(vehicle + 0x2D0);
        if (driver[0x1A14] != 0) {
            reticle_marker_add(driver[0x24C9], m, 0xFF0FFF0F, &target_point, 0x26, -1, 4, marker_alpha, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        vec_sub_ab(&shot_velocity, &target_point, &muzzle);
        scale = vec_length(&shot_velocity);
        qzero(&target_velocity);
        target_guber = moby_get_guber(target);
        target_body = 0;
        if (target_guber != 0) {
            target_body = (target_guber[3] & 0xF) ? 0 : target_guber;
        }
        if (target_body != 0) {
            *(vu0_q *)&target_velocity = *(vu0_q *)(target_body + 0x140);
            target_velocity.z += 0.015f;
        } else {
            target_class = *(s16 *)(target + 0xAA);
            if (target_class < 0x1080) {
                if (target_class >= 0x107C) {
                    *(vu0_q *)&target_velocity = *(vu0_q *)(vehicle_find_by_moby(target) + 0x270);
                }
            }
        }
        if (0.0f < scale) {
            vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead / scale);
            vec_scale(&shot_velocity, &shot_velocity, (*(f32 *)(vehicle + 0x310) + 1.8000001f) / scale);
        } else {
            vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead);
            vec_scale(&shot_velocity, &shot_velocity, *(f32 *)(vehicle + 0x310) + 1.8000001f);
        }
        vec_add_ab(&shot_velocity, &shot_velocity, &target_velocity);
    } else {
        dir_from_angles(&shot_velocity, *(f32 *)(vehicle + 0x310) + 1.8000001f, *(f32 *)(*(u8 **)(vehicle + 0x2D0) + 0xF8), -(*(f32 *)(*(u8 **)(vehicle + 0x2D0) + 0xF4) + 0.03f));
    }
    if ((*(s32 *)(*(u8 **)(driver + 0x2534) + 0x1A0) & 0x28) && *(s16 *)(pvars + 0x716) <= 0) {
        controller = *(s32 *)(driver + 0x2544);
        colors = 0x80000000;
        bolt = laser_bolt_spawn(&muzzle, &shot_velocity, moby, 1, &colors, controller, 0xFFFFFFFF, 6.0f, vehicle_type0_bolt_damage);
        moby_play_sound_mp(3, 0, moby);
        rumble_start_id_0052D4E8(vehicle_type0_turret_fire_rumble_id, *(s32 *)(driver + 0x2534));
        if (bolt != 0) {
            *(s32 *)(bolt + 0x90) = *(s32 *)driver;
            state = shot_event_send(driver, 6, bolt, target, 0);
            *(s32 *)(*(u8 **)(bolt + 0x68) + 0x44) = state;
            *(s32 *)(*(u8 **)(bolt + 0x68) + 0x24) = 50;
            *(f32 *)(*(u8 **)(bolt + 0x68) + 0x28) = 0.016666668f;
            vehicle[0x2FE] ^= 1;
            *(s16 *)(pvars + 0x716) = (D_L39_0024ABD0_0052D4E8 * 5 + 2) / 6;
        }
    }
    timer_tick_short(pvars + 0x716);
}
/* localdecomp:end func_L39_0052D4E8 */

/* localdecomp:start func_L39_0052D9D0 */
#include "vu0.h"

extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern f32 vehicle_type0_max_health_map18;
extern f32 vehicle_type0_max_health;
extern f32 vehicle_type0_suspension_lengths[] __attribute__((section(".sdata")));
extern const f32 vehicle_type0_suspension_ground_offsets[] __attribute__((section(".sdata")));
extern const f32 vehicle_type0_suspension_air_offsets[] __attribute__((section(".sdata")));
extern void hover_vehicle_front_pod_pose(void *, s32);
extern void hover_vehicle_sprung_pod_pose(void *, s32);
extern void matrix_from_angles_xyz(void *, void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} VehiclePodAngles;

/* Resets the vehicle to a standstill: health by map, handling values, velocities, timers and the
   four suspension probe lengths, then poses the hover pods and the two turning parts. */
void vehicle_type0_reset(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x6D0);
    u8 *handling;
    f32 health;
    s32 i;
    s32 map_id;
    s32 *compression;
    f32 *posed_values;
    VehiclePodAngles angles;

    qzero(vehicle + 0x270);
    map_id = current_level_mp;
    *(s32 *)(vehicle + 0x310) = 0;
    if (map_id == 0x12) {
        health = vehicle_type0_max_health_map18;
        *(f32 *)(vehicle + 0x308) = health;
        *(f32 *)(vehicle + 0x30C) = health;
    } else if (map_id == 0x14) {
        health = 200.0f;
        *(f32 *)(vehicle + 0x308) = health;
        *(f32 *)(vehicle + 0x30C) = health;
    } else {
        health = vehicle_type0_max_health;
        *(f32 *)(vehicle + 0x308) = health;
        *(f32 *)(vehicle + 0x30C) = health;
    }
    handling = *(u8 **)(pvars + 0x720);
    *(f32 *)(pvars + 0x700) = *(f32 *)(handling + 0x80);
    *(s32 *)(pvars + 0x6F8) = 0;
    qzero(pvars + 0x620);
    qzero(pvars + 0x6A0);
    *(s32 *)(pvars + 0x704) = 0;
    qzero(pvars + 0x630);
    *(s32 *)(pvars + 0x708) = 0;
    qzero(pvars + 0x640);
    *(s16 *)(pvars + 0x718) = 0;
    qzero(pvars + 0x650);
    *(s16 *)(pvars + 0x71A) = 0;
    *(s32 *)(pvars + 0x6DC) = 0;
    *(s32 *)(pvars + 0x6D4) = 0;
    *(f32 *)(pvars + 0x6D8) = *(f32 *)(handling + 0x70);
    *(f32 *)(pvars + 0x724) = -999.0f;
    *(s32 *)(pvars + 0x72C) = -1;
    *(u8 *)(pvars + 0x714) = 0;
    *(u8 *)(pvars + 0x713) = 0;
    *(s32 *)(pvars + 0x7A4) = 0;
    *(s32 *)(pvars + 0x7A8) = 0;
    *(s16 *)(pvars + 0x710) = 0;
    *(s32 *)(pvars + 0x6F0) = 0;
    *(s32 *)(pvars + 0x6F4) = 0;
    *(s32 *)(pvars + 0x74C) = 0;
    *(s32 *)(pvars + 0x750) = 0;
    *(s32 *)(pvars + 0x70C) = 0;
    *(s16 *)(pvars + 0x71C) = 0;
    *(s16 *)(pvars + 0x71E) = 0;
    *(s32 *)(pvars + 0x728) = 0;
    *(s32 *)(pvars + 0x730) = 0;
    *(s32 *)(pvars + 0x6E8) = 0;
    *(s32 *)(pvars + 0x6E0) = 0;
    compression = (s32 *)(pvars + 0x6B0);
    posed_values = (f32 *)(pvars + 0x6C0);
    for (i = 0; i < 4; i++) {
        compression[i] = 0;
        posed_values[i] = -1.0f;
        vehicle_type0_suspension_lengths[i] = vehicle_type0_suspension_ground_offsets[i] + fabs_asm(vehicle_type0_suspension_air_offsets[i]);
    }
    hover_vehicle_front_pod_pose(pvars, 0);
    hover_vehicle_front_pod_pose(pvars, 1);
    hover_vehicle_sprung_pod_pose(pvars, 2);
    hover_vehicle_sprung_pod_pose(pvars, 3);
    qzero(&angles);
    angles.x = *(f32 *)(pvars + 0x6F0);
    angles.y = *(f32 *)(pvars + 0x74C);
    matrix_from_angles_xyz(pvars + 0x2B0, &angles);
    qzero(&angles);
    angles.x = *(f32 *)(pvars + 0x6F0);
    angles.y = -*(f32 *)(pvars + 0x74C);
    matrix_from_angles_xyz(pvars + 0x3B0, &angles);
}
/* localdecomp:end func_L39_0052D9D0 */
