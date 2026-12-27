#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
extern s32 mp_vehicle_count;
extern struct MpVehicles mp_vehicles[];

/* declared by functions of L39_0066ADA0.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0066AFA0 */
#include "vu0.h"
typedef struct VehicleUpdateRecord {
    u8 pad0[0x20];
    u8 track[0x1F0 - 0x20];
    vu0_q position2;
    vu0_q unk_200;
    u8 pad210[0x290 - 0x210];
    vu0_q position;
    vu0_q rotation;
    u8 pad2B0[0x2D0 - 0x2B0];
    VehicleUpdateMoby *moby;
    u8 pad2D4[4];
    VehicleUpdateRider *driver;
    VehicleUpdateRider *gunner;
    u8 pad2E0[0x2EC - 0x2E0];
    s32 counter;
    s32 respawn_timer;
    s32 respawn_frames;
    s32 flags;
    s16 type;
    u8 pad2FE[0x308 - 0x2FE];
    f32 health;
    u8 pad30C[0x314 - 0x30C];
    f32 unk_314;
    u8 pad318[0x31C - 0x318];
    s32 timer;
    s32 timer2;
    s32 unk_324;
    u8 pad328[0x32C - 0x328];
    s32 unk_32C;
    s32 counter2;
    u8 pad334[0x340 - 0x334];
} VehicleUpdateRecord;
typedef void (*Fn_0066AFA0)(void *);
typedef struct VehicleClassCallbacks {
    /* 0x00 */ Fn_0066AFA0 reset_callback;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ Fn_0066AFA0 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} VehicleClassCallbacks;

extern struct MpNetworkState mp_network_state;
extern VehicleClassCallbacks vehicle_type_callbacks[];
extern VehicleUpdateMoby *coll_query_moby_list __attribute__((section(".data")));
extern s32 *mp_player_objects[8] __attribute__((section(".sdata")));
extern s32 timer_tick(void *);
extern f32 vec3_dot(void *, void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 ball_damage(void *, s32, s32, s32, f32);
extern void vehicle_set_team_color(void *, s32);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern void net_smooth_reset(void *, void *, s32);
extern void vehicle_update_damage(void *);
extern void vehicle_update_motion(void *, s32);
extern void vehicle_update_seats(void *, u8 *);
extern void vehicle_remove_driver(void *, void *, s32);
extern void vehicle_remove_gunner(void *, void *, s32);
extern void hero_die_mp(void *, s32);
extern void vehicle_update_gunner(void *, u8);

/* reads an encrypted u32 (the same sequence as `mp_vehicle_view_mode_update`'s) */
static __inline__ u32 decrypt_0066AFA0(u8 *q) {
    VehicleUpdateDecodeBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 j;
    u8 *out;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    out = buf.b;
    for (j = 0; j < 40; j += 5) {
        *out++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Per-frame update of all vehicles: keeps riders in the vehicle state, tints by team, sends
   unused vehicles that strayed from home back after 6000 frames, respawns wrecked ones, runs
   damage, movement and seat handling, then updates each local gunner. */
void vehicle_update_all(void) {
    s32 i;
    s32 k;
    u8 seat_done;
    s32 now;
    VehicleUpdateRecord *vehicle;
    VehicleUpdateRider *ratchet;
    struct Moby *moby;
    u8 b;
    s32 v;

    seat_done = 0;
    now = mp_network_state.time;
    for (i = 0; i < mp_vehicle_count; i++) {
        vehicle = (VehicleUpdateRecord *)&mp_vehicles[i];
        if (vehicle != 0 && vehicle->moby != 0) {
            if (++vehicle->counter2 > 100) {
                vehicle->counter2 = 100;
            }
            if (vehicle->counter2 > 60 && vehicle->health <= 0.0f && vehicle->unk_324 != 0) {
                b = vehicle->moby->class_byte;
                if (b != 9) {
                    if (b != 10) {
                        if (b != 11) {
                            if (b != 7) {
                                if (b != 8) {
                                    if (vehicle->driver != 0) {
                                        vehicle->driver->unk_320 = 2;
                                    }
                                    if (vehicle->gunner != 0) {
                                        vehicle->driver->unk_320 = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (mp_network_state.host != 0) {
                timer_tick(&vehicle->timer);
                timer_tick(&vehicle->timer2);
            }
            vehicle->unk_32C = -1;
            if (vehicle->driver != 0) {
                u32 dec = decrypt_0066AFA0(&vehicle->driver->unk_19E4);
                if ((dec ^ 0x31) != 0 && vehicle->moby->oclass != 0x10C2) {
                    vehicle->driver->vt->unk_34(vehicle->driver, 0x31, 1, 0, 1);
                    if (!(vehicle->flags & 0x4000000)) {
                        vehicle->driver->unk_1A0A = 1;
                    }
                }
            }
            if (vehicle->gunner != 0) {
                u32 dec = decrypt_0066AFA0(&vehicle->gunner->unk_19E4);
                if ((dec ^ 0x31) != 0) {
                    vehicle->gunner->vt->unk_34(vehicle->gunner, 0x31, 1, 0, 1);
                    if (!(vehicle->flags & 0x4000000)) {
                        vehicle->gunner->unk_1A0A = 1;
                    }
                }
            }
            if (vehicle->driver != 0) {
                v = vehicle->driver->team;
                vehicle_set_team_color(vehicle, v);
                vehicle->unk_32C = v;
                vehicle->counter = 0;
            } else if (vehicle->gunner != 0) {
                v = vehicle->gunner->team;
                vehicle_set_team_color(vehicle, v);
                vehicle->unk_32C = v;
                vehicle->counter = 0;
            } else {
                s32 f = vehicle->flags;
                if (f & 0x400) {
                    if (f & 0x100) {
                        vehicle_set_team_color(vehicle, 0);
                        vehicle->unk_32C = 0;
                    } else if (f & 0x200) {
                        vehicle_set_team_color(vehicle, 1);
                        vehicle->unk_32C = 1;
                    }
                } else if (vehicle->type == 0) {
                    vehicle->moby->glow_color = 0x787878;
                } else {
                    moby_set_colour(vehicle->moby, 0x80, 0x80, 0x80);
                }
                if (vehicle->moby->class_byte == 0) {
                    vu0_v4 d;
                    vec_sub_ba(&d, &vehicle->position, &vehicle->moby->position);
                    if (vec3_dot(&d, &d) > 10.0f) {
                        if (++vehicle->counter > 6000) {
                            vehicle->health = 0.0f;
                            vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, mp_network_state.host_client);
                        }
                    }
                }
            }
            moby = vehicle->moby;
            if (moby->class_byte == 7) {
                moby->collision = 0;
                vehicle->moby->mode_flags |= 0x41;
                timer_tick(&vehicle->respawn_timer);
                if (vehicle->respawn_timer <= 0) {
                    s32 r = ball_damage(&vehicle->position, 1, 0, 0, vehicle->unk_314 * 1.75f);
                    if (r == 0 || (r == 1 && coll_query_moby_list->oclass == 0x1981)) {
                        Fn_0066AFA0 reset_callback;
                        vehicle->moby->position = vehicle->position;
                        vehicle->moby->rotation = vehicle->rotation;
                        vehicle->position2 = vehicle->position;
                        vehicle->unk_200 = vehicle->rotation;
                        reset_callback = vehicle_type_callbacks[vehicle->type].reset_callback;
                        if (reset_callback != 0) {
                            reset_callback(vehicle->moby);
                        }
                        net_smooth_reset(vehicle->track, &vehicle->moby->position, mp_network_state.time);
                        vehicle->unk_324 = 0;
                        vehicle->moby->hit = 0xFF;
                        vehicle->flags |= 8;
                        if (vehicle->flags & 0x300) {
                            vehicle->flags |= 0x400;
                        }
                        vehicle->moby->collision = vehicle->moby->pclass->collision;
                        vehicle->moby->mode_flags &= 0xFFBE;
                        vehicle->moby->class_byte = 0;
                    }
                }
            } else if (moby->class_byte == 8) {
                moby->collision = 0;
                vehicle->moby->mode_flags |= 0x41;
            } else if (moby->class_byte != 10) {
                vehicle_update_damage(vehicle);
                vehicle_update_motion(vehicle, now);
                vehicle_update_seats(vehicle, &seat_done);
                if (vehicle_type_callbacks[vehicle->type].unk_10 != 0) {
                    (vehicle_type_callbacks + vehicle->type)->unk_10(vehicle->moby);
                }
            } else if (moby->state_time > 0x96) {
                moby->class_byte = 7;
                vehicle->respawn_timer = vehicle->respawn_frames;
                vehicle->moby->counter = 0;
                if (vehicle->driver != 0) {
                    ratchet = vehicle->driver;
                    if (!(vehicle->flags & 0x4000000)) {
                        ratchet->vt->unk_34(vehicle->driver, 0x76, 0, 0, 0);
                        ratchet->unk_1A0A = 1;
                    }
                    vehicle_remove_driver(vehicle, ratchet, 0);
                    if (!(vehicle->flags & 0x4000000)) {
                        hero_die_mp(ratchet, 0);
                        ratchet->unk_1A0A = 1;
                    }
                }
                if (vehicle->gunner != 0) {
                    ratchet = vehicle->gunner;
                    if (!(vehicle->flags & 0x4000000)) {
                        ratchet->vt->unk_34(vehicle->gunner, 0x76, 0, 0, 0);
                        ratchet->unk_1A0A = 1;
                    }
                    vehicle_remove_gunner(vehicle, ratchet, 0);
                    if (!(vehicle->flags & 0x4000000)) {
                        hero_die_mp(ratchet, 0);
                        ratchet->unk_1A0A = 1;
                    }
                }
            }
            vehicle->moby->counter++;
        }
    }
    for (k = 0; k < 8; k++) {
        ratchet = (VehicleUpdateRider *)mp_player_objects[k];
        if (ratchet != 0) {
            vehicle_update_gunner(ratchet, seat_done);
        }
    }
}
/* localdecomp:end func_L39_0066AFA0 */
