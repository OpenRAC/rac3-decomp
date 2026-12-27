#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_vehicles.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/vehicles_types.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
extern struct VehicleTypeCallbacks vehicle_type_callbacks[];
extern s32 hero_local_index(void *);

/* localdecomp:start func_L39_0066A690 */
typedef struct VehicleSendThreshold {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ f32 unk_14;
} VehicleSendThreshold;
typedef struct VehicleMotionRecord {
    u8 pad0[0x20];
    u8 track[0x10];
    u8 pad30[0xB0 - 0x30];
    u8 unk_B0[0x10];
    u8 padC0[0x110 - 0xC0];
    VehicleSendThreshold *unk_110;
    u8 pad114[0x120 - 0x114];
    GatlingVec4 position2;
    u8 pad130[0x1F0 - 0x130];
    GatlingVec4 sample;
    GatlingVec4 unk_200;
    u8 pad210[0x230 - 0x210];
    GatlingVec4 position;
    GatlingVec4 unk_240;
    u8 pad250[0x2D0 - 0x250];
    void *moby;
    u8 pad2D4[4];
    void *driver;
    u8 pad2DC[4];
    s32 last_send_time;
    u8 pad2E4[0x2F8 - 0x2E4];
    s32 flags;
    s16 type;
    u8 pad2FE[2];
    u8 unk_300;
    u8 pad301[0x310 - 0x301];
    f32 unk_310;
} VehicleMotionRecord;
typedef void (*Fn_0066A690)(void *);
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ Fn_0066A690 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
    /* 0x10 */ s32 e;
    /* 0x14 */ s32 f;
    /* 0x18 */ s32 g;
} VehicleMotionCallbacks;
extern void net_smooth_reset(void *, void *, s32);
extern void net_smooth_extrapolate(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 angle_between(f32, f32);
extern void vehicle_send_state(void *, s32, s32, s32, s32);
extern void net_smooth_add_sample_snap(void *, void *, s32);
extern void vehicle_update_remote(void *);

/* Per-frame movement of a vehicle: when this console drives it, runs the class's drive callback,
   updates the motion tracker and sends the state when it has moved or turned far enough or a
   correction is due. Otherwise a remotely driven vehicle (flag 0x20) follows the received state. */
void vehicle_update_motion(VehicleMotionRecord *vehicle, s32 time) {
    s32 send = 0;
    s32 local_index;

    if (vehicle->flags & 8) {
        return;
    }
    local_index = hero_local_index(vehicle->driver);
    if ((*(unsigned long *)&vehicle->flags & 6) == 6 || local_index >= 0) {
        if (vehicle_type_callbacks[vehicle->type].unk_04 != 0) {
            ((VehicleMotionCallbacks *)vehicle_type_callbacks)[vehicle->type].b(vehicle->moby);
        }
        if ((*(unsigned long *)&vehicle->flags & 0x802) == 0x802 && vehicle->unk_310 == 0.0f && vehicle->unk_300 == 0) {
            vehicle->flags &= 0xFFFFF7F9;
            net_smooth_reset(vehicle->track, &vehicle->position, time);
            send = 1;
            vehicle->flags |= 8;
        } else {
            vehicle->position2 = vehicle->position;
            net_smooth_extrapolate(vehicle->track);
        }
        if (time >= vehicle->last_send_time + 0x43) {
            f32 d = vec_distance_squared(vehicle->unk_B0, &vehicle->position);
            if (vehicle->unk_110->unk_14 < d) {
                send = 1;
            }
            if (angle_between(vehicle->unk_200.f[0], vehicle->unk_240.f[0]) > 0.1f ||
                angle_between(vehicle->unk_200.f[1], vehicle->unk_240.f[1]) > 0.1f ||
                angle_between(vehicle->unk_200.f[2], vehicle->unk_240.f[2]) > 0.1f) {
                send = 1;
            }
        }
        if (send != 0) {
            vehicle_send_state(vehicle, time, 0, (vehicle->flags >> 3) & 1, 0);
            vehicle->sample = vehicle->position;
            vehicle->last_send_time = time;
            vehicle->unk_200 = vehicle->unk_240;
            net_smooth_add_sample_snap(vehicle->track, &vehicle->sample, time);
        }
    } else if (vehicle->flags & 0x20) {
        vehicle_update_remote(vehicle);
    }
}
/* localdecomp:end func_L39_0066A690 */

/* localdecomp:start func_L39_0066A8C8 */
#include "vu0.h"
extern s32 net_time[];
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern struct VehicleSpawnSmokeParticle *particle_spawn_smoke(f32, f32, f32, f32, void *, s32, void *, u32, s32);

/* from the shape of `moby_point_dark_smoke` */
void vehicle_spawn_smoke(struct VehicleRecord2 *vehicle, struct Moby *moby) {
    GatlingVec4 velocity;
    GatlingVec4 pos;
    struct VehicleSpawnSmokeParticle *particle;
    struct VehicleSpawnSmokeRecord *data;
    s32 size;

    if (moby->class_byte == 9 && vehicle->unk_2E8 - 100 >= net_time[0]) {
        pos.q = *(vu0_q *)&moby->position;
        qzero(&velocity);
        pos.f[2] += 0.75f;
        velocity.f[2] += (rand_range_mp(0.0f, 1.25f) + 0.25f) * 0.020000001f;
        particle = particle_spawn_smoke(0.0f, 1.0f, 1.01f, 210000.0f, &pos, 1, &velocity, 0x101010, 0);
        if (particle != 0) {
            particle->unk_03 = 0x44;
            particle->unk_0A = (rand_int_mp(0x3C, 0xA0) * 5 + 2) / 6;
            particle->unk_09 = 100;
            data = (u8 *)particle + 0x20;
            size = rand_int_mp(1, 10);
            data->unk_04 = 3;
            data->unk_0A = 0x7F;
            data->unk_1C = (size * 5 + 2) / 6;
            data->unk_0B = particle->unk_0A;
        }
    }
}
/* localdecomp:end func_L39_0066A8C8 */

/* localdecomp:start func_L39_0066AA50 */
extern f32 D_001DAB08_sda;
extern f32 D_001DAB00_sda;
extern f32 D_001DAB04_sda;
__asm__(".extern D_001DAB08_sda, 4");
__asm__(".extern D_001DAB00_sda, 4");
__asm__(".extern D_001DAB04_sda, 4");
extern s32 rand_below_mp(s32);
extern void moby_point_position(void *, s32, void *);
extern void fire_burst_spawn(void *, void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* While the moby is in state 9 with at least 100 frames left, emits particles at three of its
   points (ids in arg3), and picks a point for a small extra explosion: none when rand_below(15)
   is nonzero, else rand_below(arg2). */
void vehicle_spawn_damage_effects(VehicleBurnRecord *vehicle, struct Moby *moby, s32 burst_choices, s32 *point_ids) {
    s32 i;
    s32 burst_index;
    f32 point[4];
    GatlingVec4 velocity;
    GatlingVec4 b;
    f32 size;

    if (moby->class_byte != 9) {
        return;
    }
    if (vehicle->unk_2E8 - 100 < net_time[0]) {
        return;
    }
    burst_index = rand_below_mp(15) ? -1 : rand_below_mp(burst_choices);
    b.q = 0;
    b.f[2] = D_001DAB08_sda * 0.020000001f;
    velocity.q = b.q;
    for (i = 0; i < 3; i++) {
        size = rand_range_mp(D_001DAB00_sda, D_001DAB00_sda + 0.3f);
        moby_point_position(moby, point_ids[i], point);
        fire_burst_spawn(point, &velocity, -100000.0f, size, D_001DAB04_sda, 10, 2, 0, 2, 0x40, 0);
        fire_burst_spawn(point, &velocity, -100000.0f, size, D_001DAB04_sda, 20, 2, 0, 2, 0x40, 0);
        if (burst_index == i) {
            explosion_spawn(point, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
}
/* localdecomp:end func_L39_0066AA50 */

/* localdecomp:start func_L39_0066ACA8 */
typedef struct {
    u8 pad0[0x2D0];
    u8 *unk_2D0;
    u8 pad2D4[0x2FC - 0x2D4];
    s16 unk_2FC;
} VehicleTintView;
extern struct TeamColourTableMp team_colour_table_mp[1];
extern void moby_set_colour(void *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 unk_78;
} VehicleTintViewUnk2D0;

/* Tints the vehicle moby for a team: blue or red (teams 0 and 1), or the team color table entry
   for the others. Type 0 takes the packed color at moby +0x78, other types use moby_set_colour. */
void vehicle_set_team_color(VehicleTintView *vehicle, s32 team) {
    s32 r, g, b;
    if (team == 0) {
        if (vehicle->unk_2FC == 0) {
            r = 10; g = 10; b = 250;
        } else {
            r = 60; g = 60; b = 100;
        }
    } else if (team == 1) {
        if (vehicle->unk_2FC == team) {
            r = 120; g = 15; b = 0;
        } else if (vehicle->unk_2FC == 0) {
            r = 250; g = 10; b = 10;
        } else {
            r = 100; g = 60; b = 60;
        }
    } else {
        r = team_colour_table_mp[team].unk_00[0];
        g = team_colour_table_mp[team].unk_01;
        b = team_colour_table_mp[team].unk_02;
    }
    if (vehicle->unk_2FC == 0) {
        ((VehicleTintViewUnk2D0 *)vehicle->unk_2D0)->unk_78 = (b << 16) | (g << 8) | r;
    } else {
        moby_set_colour(vehicle->unk_2D0, r, g, b);
    }
}
/* localdecomp:end func_L39_0066ACA8 */
