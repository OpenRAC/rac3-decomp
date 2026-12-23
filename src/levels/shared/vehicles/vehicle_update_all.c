#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
typedef struct { s32 id; u8 p4[0x2CC]; s32 w2D0; u8 p2D4[0x340 - 0x2D4]; } MpVehicleListEntry;
extern s32 mp_vehicle_count;
extern MpVehicleListEntry mp_vehicles[];

/* declared by functions of L39_0066ADA0.c, which this file was cut from */
extern s32 mp_vehicle_count;
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0066AFA0 */
#include "vu0.h"
typedef struct VehicleUpdateRiderMethods { u8 pad0[0x34]; void (*f34)(void *, s32, s32, s32, s32); } VehicleUpdateRiderMethods;
typedef struct VehicleUpdateMobyClass { u8 pad0[0x10]; s32 w10; } VehicleUpdateMobyClass;
typedef struct VehicleUpdateRider {
    u8 pad0[0x14];
    VehicleUpdateRiderMethods *vt;
    u8 pad18[0x320 - 0x18];
    s16 h320;
    u8 pad322[0x19E4 - 0x322];
    u8 b19E4;
    u8 pad19E5[0x1A0A - 0x19E5];
    u8 b1A0A;
    u8 pad1A0B[0x2548 - 0x1A0B];
    s32 w2548;
} VehicleUpdateRider;
typedef struct VehicleUpdateMoby {
    u8 pad0[0x10];
    vu0_q v10;
    u8 pad20[4];
    VehicleUpdateMobyClass *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x78 - 0x36];
    s32 w78;
    u8 pad7C[0x96 - 0x7C];
    u16 h96;
    s32 w98;
    u8 pad9C[0xA8 - 0x9C];
    u8 bA8;
    u8 padA9;
    s16 hAA;
    u8 padAC[0xBC - 0xAC];
    u8 bBC;
    u8 padBD[0xF0 - 0xBD];
    vu0_q qF0;
} VehicleUpdateMoby;
typedef struct VehicleUpdateRecord {
    u8 pad0[0x20];
    u8 v20[0x1F0 - 0x20];
    vu0_q q1F0;
    vu0_q q200;
    u8 pad210[0x290 - 0x210];
    vu0_q q290;
    vu0_q q2A0;
    u8 pad2B0[0x2D0 - 0x2B0];
    VehicleUpdateMoby *moby;
    u8 pad2D4[4];
    VehicleUpdateRider *driver;
    VehicleUpdateRider *gunner;
    u8 pad2E0[0x2EC - 0x2E0];
    s32 w2EC;
    s32 respawn_timer;
    s32 respawn_frames;
    s32 flags;
    s16 type;
    u8 pad2FE[0x308 - 0x2FE];
    f32 health;
    u8 pad30C[0x314 - 0x30C];
    f32 f314;
    u8 pad318[0x31C - 0x318];
    s32 w31C;
    s32 w320;
    s32 w324;
    u8 pad328[0x32C - 0x328];
    s32 w32C;
    s32 w330;
    u8 pad334[0x340 - 0x334];
} VehicleUpdateRecord;
typedef struct VehicleUpdateNetState { u8 pad0[0x128]; s32 w128; u8 pad12C[0x168 - 0x12C]; u8 b168; u8 pad169[3]; s32 w16C; } VehicleUpdateNetState;
typedef void (*Fn_0066AFA0)(void *);
typedef struct VehicleClassCallbacks { Fn_0066AFA0 f0; s32 w4, w8, wC; Fn_0066AFA0 f10; s32 w14, w18; } VehicleClassCallbacks;
typedef union VehicleUpdateDecodeBuf { u8 b[8]; u32 w[2]; } VehicleUpdateDecodeBuf;

extern VehicleUpdateNetState mp_network_state;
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
    VehicleUpdateMoby *moby;
    u8 b;
    s32 v;

    seat_done = 0;
    now = mp_network_state.w128;
    for (i = 0; i < mp_vehicle_count; i++) {
        vehicle = (VehicleUpdateRecord *)&mp_vehicles[i];
        if (vehicle != 0 && vehicle->moby != 0) {
            if (++vehicle->w330 > 100) {
                vehicle->w330 = 100;
            }
            if (vehicle->w330 > 60 && vehicle->health <= 0.0f && vehicle->w324 != 0) {
                b = vehicle->moby->bBC;
                if (b != 9) {
                    if (b != 10) {
                        if (b != 11) {
                            if (b != 7) {
                                if (b != 8) {
                                    if (vehicle->driver != 0) {
                                        vehicle->driver->h320 = 2;
                                    }
                                    if (vehicle->gunner != 0) {
                                        vehicle->driver->h320 = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (mp_network_state.b168 != 0) {
                timer_tick(&vehicle->w31C);
                timer_tick(&vehicle->w320);
            }
            vehicle->w32C = -1;
            if (vehicle->driver != 0) {
                u32 dec = decrypt_0066AFA0(&vehicle->driver->b19E4);
                if ((dec ^ 0x31) != 0 && vehicle->moby->hAA != 0x10C2) {
                    vehicle->driver->vt->f34(vehicle->driver, 0x31, 1, 0, 1);
                    if (!(vehicle->flags & 0x4000000)) {
                        vehicle->driver->b1A0A = 1;
                    }
                }
            }
            if (vehicle->gunner != 0) {
                u32 dec = decrypt_0066AFA0(&vehicle->gunner->b19E4);
                if ((dec ^ 0x31) != 0) {
                    vehicle->gunner->vt->f34(vehicle->gunner, 0x31, 1, 0, 1);
                    if (!(vehicle->flags & 0x4000000)) {
                        vehicle->gunner->b1A0A = 1;
                    }
                }
            }
            if (vehicle->driver != 0) {
                v = vehicle->driver->w2548;
                vehicle_set_team_color(vehicle, v);
                vehicle->w32C = v;
                vehicle->w2EC = 0;
            } else if (vehicle->gunner != 0) {
                v = vehicle->gunner->w2548;
                vehicle_set_team_color(vehicle, v);
                vehicle->w32C = v;
                vehicle->w2EC = 0;
            } else {
                s32 f = vehicle->flags;
                if (f & 0x400) {
                    if (f & 0x100) {
                        vehicle_set_team_color(vehicle, 0);
                        vehicle->w32C = 0;
                    } else if (f & 0x200) {
                        vehicle_set_team_color(vehicle, 1);
                        vehicle->w32C = 1;
                    }
                } else if (vehicle->type == 0) {
                    vehicle->moby->w78 = 0x787878;
                } else {
                    moby_set_colour(vehicle->moby, 0x80, 0x80, 0x80);
                }
                if (vehicle->moby->bBC == 0) {
                    vu0_v4 d;
                    vec_sub_ba(&d, &vehicle->q290, &vehicle->moby->v10);
                    if (vec3_dot(&d, &d) > 10.0f) {
                        if (++vehicle->w2EC > 6000) {
                            vehicle->health = 0.0f;
                            vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, mp_network_state.w16C);
                        }
                    }
                }
            }
            moby = vehicle->moby;
            if (moby->bBC == 7) {
                moby->w98 = 0;
                vehicle->moby->h34 |= 0x41;
                timer_tick(&vehicle->respawn_timer);
                if (vehicle->respawn_timer <= 0) {
                    s32 r = ball_damage(&vehicle->q290, 1, 0, 0, vehicle->f314 * 1.75f);
                    if (r == 0 || (r == 1 && coll_query_moby_list->hAA == 0x1981)) {
                        Fn_0066AFA0 reset_callback;
                        vehicle->moby->v10 = vehicle->q290;
                        vehicle->moby->qF0 = vehicle->q2A0;
                        vehicle->q1F0 = vehicle->q290;
                        vehicle->q200 = vehicle->q2A0;
                        reset_callback = vehicle_type_callbacks[vehicle->type].f0;
                        if (reset_callback != 0) {
                            reset_callback(vehicle->moby);
                        }
                        net_smooth_reset(vehicle->v20, &vehicle->moby->v10, mp_network_state.w128);
                        vehicle->w324 = 0;
                        vehicle->moby->bA8 = 0xFF;
                        vehicle->flags |= 8;
                        if (vehicle->flags & 0x300) {
                            vehicle->flags |= 0x400;
                        }
                        vehicle->moby->w98 = vehicle->moby->p24->w10;
                        vehicle->moby->h34 &= 0xFFBE;
                        vehicle->moby->bBC = 0;
                    }
                }
            } else if (moby->bBC == 8) {
                moby->w98 = 0;
                vehicle->moby->h34 |= 0x41;
            } else if (moby->bBC != 10) {
                vehicle_update_damage(vehicle);
                vehicle_update_motion(vehicle, now);
                vehicle_update_seats(vehicle, &seat_done);
                if (vehicle_type_callbacks[vehicle->type].f10 != 0) {
                    (vehicle_type_callbacks + vehicle->type)->f10(vehicle->moby);
                }
            } else if (moby->h96 > 0x96) {
                moby->bBC = 7;
                vehicle->respawn_timer = vehicle->respawn_frames;
                vehicle->moby->h96 = 0;
                if (vehicle->driver != 0) {
                    ratchet = vehicle->driver;
                    if (!(vehicle->flags & 0x4000000)) {
                        ratchet->vt->f34(vehicle->driver, 0x76, 0, 0, 0);
                        ratchet->b1A0A = 1;
                    }
                    vehicle_remove_driver(vehicle, ratchet, 0);
                    if (!(vehicle->flags & 0x4000000)) {
                        hero_die_mp(ratchet, 0);
                        ratchet->b1A0A = 1;
                    }
                }
                if (vehicle->gunner != 0) {
                    ratchet = vehicle->gunner;
                    if (!(vehicle->flags & 0x4000000)) {
                        ratchet->vt->f34(vehicle->gunner, 0x76, 0, 0, 0);
                        ratchet->b1A0A = 1;
                    }
                    vehicle_remove_gunner(vehicle, ratchet, 0);
                    if (!(vehicle->flags & 0x4000000)) {
                        hero_die_mp(ratchet, 0);
                        ratchet->b1A0A = 1;
                    }
                }
            }
            vehicle->moby->h96++;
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
