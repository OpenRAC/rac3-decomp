#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_type0_hit_shake.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vector.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0052D348 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ s32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0x460 - 0x4C];
} MpCameraShakeView;
typedef struct {
    /* 0x0000 */ u8 unk_00[0x1A14];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0x24C9 - 0x1A15];
    /* 0x24C9 */ u8 player_index;
    /* 0x24CA */ u8 unk_24CA[0x2534 - 0x24CA];
    /* 0x2534 */ s32 unk_2534;
} VehicleShakeOccupant;
typedef struct {
    /* 0x000 */ u8 unk_00[0x2D8];
    /* 0x2D8 */ VehicleShakeOccupant *driver;
    /* 0x2DC */ VehicleShakeOccupant *passenger;
} VehicleShakeRecord;
typedef struct {
    /* 0x000 */ u8 unk_00[0x6D0];
    /* 0x6D0 */ VehicleShakeRecord *vehicle;
} VehicleShakeVars;
extern MpCameraShakeView mp_game_cameras[];
extern int rumble_start_id(s32, s32);

/* Shakes the camera and starts rumble pattern 18 for each local occupant of the vehicle (driver
   and passenger); probably run when the vehicle takes a hit. */
void vehicle_type0_hit_shake(struct Moby *moby) {
    VehicleShakeVars *pvars = moby->pvar;
    VehicleShakeOccupant *occupant = pvars->vehicle->driver;
    s32 passenger_index;
    if (occupant != 0 && occupant->is_local != 0) {
        rumble_start_id(0x12, occupant->unk_2534);
        (mp_game_cameras + occupant->player_index)->unk_20 = 0.3f;
        (mp_game_cameras + occupant->player_index)->unk_28 = 20;
        (mp_game_cameras + occupant->player_index)->unk_2C = 0;
        (mp_game_cameras + occupant->player_index)->unk_30 = 0.1f;
        (mp_game_cameras + occupant->player_index)->unk_38 = 20;
        (mp_game_cameras + occupant->player_index)->unk_2C = 0;
        (mp_game_cameras + occupant->player_index)->unk_40 = 0.01f;
        (mp_game_cameras + occupant->player_index)->unk_48 = 20;
        (mp_game_cameras + occupant->player_index)->unk_2C = 0;
    }
    occupant = pvars->vehicle->passenger;
    passenger_index = -1;
    if (occupant != 0 && occupant->is_local != 0) {
        rumble_start_id(0x12, occupant->unk_2534);
        passenger_index = occupant->player_index;
    }
    if (passenger_index >= 0) {
        (mp_game_cameras + passenger_index)->unk_20 = 0.3f;
        (mp_game_cameras + passenger_index)->unk_28 = 20;
        (mp_game_cameras + passenger_index)->unk_2C = 0;
        (mp_game_cameras + passenger_index)->unk_30 = 0.1f;
        (mp_game_cameras + passenger_index)->unk_38 = 20;
        (mp_game_cameras + passenger_index)->unk_2C = 0;
        (mp_game_cameras + passenger_index)->unk_40 = 0.01f;
        (mp_game_cameras + passenger_index)->unk_48 = 20;
        (mp_game_cameras + passenger_index)->unk_2C = 0;
    }
}
/* localdecomp:end func_L39_0052D348 */

/* localdecomp:start func_L39_0052D4E8 */
#include "vu0.h"

extern int rumble_start_id_0052D4E8(s32, s32);
extern void vec_scale(void *, void *, f32);
extern struct Moby *hero_aim_target_mp(void *, void *, void *, f32, f32, f32, f32, f32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_distance(void *, void *);
extern struct DamageRecord *moby_damage_record(void *);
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

typedef struct {
    /* 0x000 */ u8 pad_00[0x140];
    /* 0x140 */ vu0_q unk_140;
} VehicleType0HitShakeTargetBody;

typedef struct {
    /* 0x000 */ u8 pad_00[0x270];
    /* 0x270 */ vu0_q unk_270;
} VehicleType0HitShakeTarget;



/* The driver's gun: finds a target ahead, marks it, leads it by its velocity, and on a fire
   button spawns a bolt from one of two alternating gun points, then waits out the cooldown. */
void vehicle_type0_driver_fire(struct Moby *moby)
{
    struct VehicleType0Vars *pvars = moby->pvar;
    struct VehicleType0Record2 *vehicle = pvars->vehicle;
    struct VehicleRecord *driver = vehicle->driver;
    u8 *m;
    struct Moby *target;
    VehicleType0HitShakeTargetBody *target_body;
    struct Moby *bolt;
    struct DamageRecord *target_record;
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

    if (driver->unk_1A14 == 0) {
        return;
    }
    if (driver->unk_320 > 0) {
        return;
    }
    if (vehicle->unk_308 <= 0.0f) {
        return;
    }
    state = moby->class_byte;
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
    ((struct Moby *)vehicle->vehicle_moby)->collision = 0;
    aim_dir = ((struct Moby *)vehicle->vehicle_moby)->matrix[0];
    vec_scale(&muzzle, (u8 *)vehicle->vehicle_moby + 0xE0, 0.5f);
    vec_add_ab(&muzzle, &muzzle, (u8 *)vehicle->vehicle_moby + 0x10);
    target = hero_aim_target_mp(driver, &muzzle, &aim_dir, 0.08726646f, 0.17453292f, 70.0f, 0.6981317f, 0.2617994f, 1);
    ((struct Moby *)vehicle->vehicle_moby)->collision = ((struct MobyClass *)((struct Moby *)vehicle->vehicle_moby)->pclass)->collision;
    vec_rotate_by_matrix(&muzzle, &vehicle_type0_muzzle_offsets[vehicle->unk_2FE], moby->matrix);
    vec_add_ab(&muzzle, &muzzle, &moby->position);
    if (target != 0) {
        scale = 0.1f;
        range_ratio = vec_distance(driver->camera, &target->position) / 150.0f;
        target_record = moby_damage_record(target);
        if (target_record != 0) {
            scale = target_record->aim_height;
        }
        vec_scale(&target_point, &target->matrix[2], scale);
        vec_add_ab(&target_point, &target->position, &target_point);
        marker_alpha = fabs_asm(0.9f - range_ratio * 0.65f);
        m = vehicle->vehicle_moby;
        if (driver->unk_1A14 != 0) {
            reticle_marker_add(driver->player, m, 0xFF0FFF0F, &target_point, 0x26, -1, 4, marker_alpha, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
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
            *(vu0_q *)&target_velocity = target_body->unk_140;
            target_velocity.z += 0.015f;
        } else {
            target_class = target->oclass;
            if (target_class < 0x1080) {
                if (target_class >= 0x107C) {
                    *(vu0_q *)&target_velocity = ((VehicleType0HitShakeTarget *)vehicle_find_by_moby(target))->unk_270;
                }
            }
        }
        if (0.0f < scale) {
            vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead / scale);
            vec_scale(&shot_velocity, &shot_velocity, (vehicle->speed + 1.8000001f) / scale);
        } else {
            vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead);
            vec_scale(&shot_velocity, &shot_velocity, vehicle->speed + 1.8000001f);
        }
        vec_add_ab(&shot_velocity, &shot_velocity, &target_velocity);
    } else {
        dir_from_angles(&shot_velocity, vehicle->speed + 1.8000001f, ((struct Moby *)vehicle->vehicle_moby)->rotation.z, -(((struct Moby *)vehicle->vehicle_moby)->rotation.y + 0.03f));
    }
    if ((((struct VehicleType0DriverFireRecord *)driver->unk_2534)->unk_1A0 & 0x28) && pvars->timer <= 0) {
        controller = driver->controller;
        colors = 0x80000000;
        bolt = laser_bolt_spawn(&muzzle, &shot_velocity, moby, 1, &colors, controller, 0xFFFFFFFF, 6.0f, vehicle_type0_bolt_damage);
        moby_play_sound_mp(3, 0, moby);
        rumble_start_id_0052D4E8(vehicle_type0_turret_fire_rumble_id, (s32)driver->unk_2534);
        if (bolt != 0) {
            bolt->guber = driver->shooter;
            state = shot_event_send(driver, 6, bolt, target, 0);
            ((struct VehicleType0DriverFireVars *)bolt->pvar)->state = state;
            ((struct VehicleType0DriverFireVars *)bolt->pvar)->unk_24 = 50;
            ((struct VehicleType0DriverFireVars *)bolt->pvar)->unk_28 = 0.016666668f;
            vehicle->unk_2FE ^= 1;
            pvars->timer = (D_L39_0024ABD0_0052D4E8 * 5 + 2) / 6;
        }
    }
    timer_tick_short(&pvars->timer);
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


/* Resets the vehicle to a standstill: health by map, handling values, velocities, timers and the
   four suspension probe lengths, then poses the hover pods and the two turning parts. */
void vehicle_type0_reset(struct Moby *moby) {
    struct VehicleType0ResetVars *pvars = moby->pvar;
    struct VehicleType0ResetRecord *vehicle = pvars->vehicle;
    struct VehicleType0ResetHandling *handling;
    f32 health;
    s32 i;
    s32 map_id;
    s32 *compression;
    f32 *posed_values;
    Vec4f angles;

    qzero(&vehicle->unk_270);
    map_id = current_level_mp;
    vehicle->unk_310 = 0;
    if (map_id == 0x12) {
        health = vehicle_type0_max_health_map18;
        vehicle->health_308 = health;
        vehicle->health_30C = health;
    } else if (map_id == 0x14) {
        health = 200.0f;
        vehicle->health_308 = health;
        vehicle->health_30C = health;
    } else {
        health = vehicle_type0_max_health;
        vehicle->health_308 = health;
        vehicle->health_30C = health;
    }
    handling = pvars->handling;
    pvars->unk_700 = handling->unk_80;
    pvars->unk_6F8 = 0;
    qzero(&pvars->unk_620);
    qzero(&pvars->unk_6A0);
    pvars->unk_704 = 0;
    qzero(&pvars->unk_630);
    pvars->unk_708 = 0;
    qzero(&pvars->unk_640);
    pvars->unk_718 = 0;
    qzero(&pvars->unk_650);
    pvars->unk_71A = 0;
    pvars->unk_6DC = 0;
    pvars->unk_6D4 = 0;
    pvars->unk_6D8 = handling->unk_70;
    pvars->unk_724 = -999.0f;
    pvars->unk_72C = -1;
    pvars->unk_714 = 0;
    pvars->unk_713 = 0;
    pvars->unk_7A4 = 0;
    pvars->unk_7A8 = 0;
    pvars->unk_710 = 0;
    *(s32 *)&pvars->unk_6F0 = 0;
    pvars->unk_6F4 = 0;
    *(s32 *)&pvars->unk_74C = 0;
    pvars->unk_750 = 0;
    pvars->unk_70C = 0;
    pvars->unk_71C = 0;
    pvars->unk_71E = 0;
    pvars->unk_728 = 0;
    pvars->unk_730 = 0;
    pvars->unk_6E8 = 0;
    pvars->unk_6E0 = 0;
    compression = (s32 *)pvars->unk_6B0;
    posed_values = (f32 *)&pvars->unk_6B0[16];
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
    angles.x = pvars->unk_6F0;
    angles.y = pvars->unk_74C;
    matrix_from_angles_xyz(pvars->unk_2B0, &angles);
    qzero(&angles);
    angles.x = pvars->unk_6F0;
    angles.y = -pvars->unk_74C;
    matrix_from_angles_xyz(pvars->unk_3B0, &angles);
}
/* localdecomp:end func_L39_0052D9D0 */
