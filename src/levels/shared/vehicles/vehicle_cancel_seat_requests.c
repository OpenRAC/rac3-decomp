#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x2D8]; s32 x2D8; s32 x2DC; u8 pad2E0[0x2F8 - 0x2E0]; s32 x2F8; } X_006683F8;
typedef struct { u8 pad[0x2528]; X_006683F8 *x2528; u8 pad2[0x254C - 0x252C]; s32 x254C; } P_006683F8;

/* localdecomp:start func_L39_00667908 */
typedef struct {
    u8 pad0[0x252C];
    s32 *x252C;
    u8 pad2530[0x254C - 0x2530];
    s32 x254C;
} S_00667908;

typedef struct {
    s32 count;
} LocalPlayerCount;

extern LocalPlayerCount *mp_local_player_count;
extern S_00667908 *hero_local_get(s32);

/* Clears the seat state of every local hero who is in the given state and whose requested
   vehicle has the given UID. */
void vehicle_cancel_seat_requests(s32 seat_state, s32 uid)
{
    s32 i;
    S_00667908 *ratchet;

    for (i = 0; i < mp_local_player_count->count; i++) {
        ratchet = hero_local_get(i);
        if (ratchet->x254C == seat_state && ratchet->x252C != 0 && *ratchet->x252C == uid) {
            ratchet->x254C = 0;
        }
    }
}
/* localdecomp:end func_L39_00667908 */

/* localdecomp:start func_L39_006679A0 */
typedef struct { s32 w0; u8 pad4[0x252C - 4]; void *x252C; u8 pad2530[0x254C - 0x2530]; s32 x254C; } SeatRequestHero;
typedef struct { u8 pad[0xBC]; u8 xBC; } M_006679A0;
typedef struct { u8 pad[0x2D0]; M_006679A0 *moby; u8 pad2D4[0x308 - 0x2D4]; f32 health; u8 pad30C[0x324 - 0x30C]; s32 x324; u8 pad328[0x340 - 0x328]; } SeatRequestVehicle;
typedef struct { u8 pad[0x16C]; s32 w16C; } NetState;
extern s32 mp_vehicle_count;
extern char mp_vehicles[];
extern void vehicle_guber_event_new(void *, u32, s32, s32);
__asm__(".extern D_L39_002461F8, 4");
extern SeatRequestHero *mp_player_objects[] __attribute__((section(".sdata")));
extern NetState mp_network_state;
/* Per frame: resends the pending seat request (event 0 driver, 1 gunner) of each local hero, and
   sends event 6 for every vehicle whose health is gone and whose moby is not already being
   destroyed. */
void vehicle_update_requests(void) {
    s32 i;
    SeatRequestVehicle *vehicle;
    s32 moby_state;
    s32 seat;
    for (i = 0; i < mp_local_player_count->count; i++) {
        if (mp_player_objects[i] != 0 && *((u8 *)mp_player_objects[i] + 0x1A14) != 0) {
            seat = 0;
            switch (mp_player_objects[i]->x254C) {
            case 1:
            case 4:
                seat = 0;
                break;
            case 2:
            case 3:
                seat = 1;
                break;
            }
            if (seat != 0) {
                if (mp_player_objects[i]->x252C != 0) {
                    vehicle_guber_event_new(mp_player_objects[i]->x252C, mp_player_objects[i]->w0, seat, mp_network_state.w16C);
                } else {
                    mp_player_objects[i]->x254C = 0;
                }
            }
        }
    }
    for (i = 0; i < mp_vehicle_count; i++) {
        vehicle = &((SeatRequestVehicle *)mp_vehicles)[i];
        if (vehicle != 0 && vehicle->moby != 0 && vehicle->health <= 0.0f) {
            moby_state = vehicle->moby->xBC;
            if (moby_state != 7 && moby_state != 9 && moby_state != 11 && moby_state != 10) {
                vehicle->x324 = 0;
                vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, mp_network_state.w16C);
            }
        }
    }
}
/* localdecomp:end func_L39_006679A0 */

/* localdecomp:start func_L39_00667B68 */
typedef struct { u8 pad[0xBC]; u8 bBC; } Sub_00667B68;
typedef struct {
    s32 id;
    u8 pad4[0x2D0 - 4];
    Sub_00667B68 *moby;
    u8 pad2D4[4];
    u8 *driver;
    u8 *gunner;
    u8 pad2E0[8];
    s32 w2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    u32 w2F8;
    s16 type;
    u8 pad2FE[0x304 - 0x2FE];
    s16 s304;
    u8 pad306[2];
    f32 health;
    u8 pad30C[0x31C - 0x30C];
    s32 driver_grant_timer;
    s32 gunner_grant_timer;
    u8 pad324[0x340 - 0x324];
} MpVehicle;
typedef struct { u8 pad[0x27B]; u8 b27B; } HeroCamera;
typedef struct { s32 w0; } HeroNetRecord;
typedef struct {
    u8 pad0[0x19E4];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1A14 - 0x19E7];
    u8 b1A14;
    u8 pad1A15[0x2476 - 0x1A15];
    u8 b2476;
    u8 pad2477[0x24C9 - 0x2477];
    u8 b24C9;
    u8 pad24CA[0x2530 - 0x24CA];
    HeroCamera *p2530;
    u8 pad2534[0x254C - 0x2534];
    s32 seat_state;
    u8 pad2550[8];
    HeroNetRecord *p2558;
} VehicleEventHero;
typedef struct { u32 w0; u8 pad4[4]; s32 w8; } VehicleGuberEvent;
typedef struct { void (*fn)(void *); } Dummy_00667B68;
typedef struct { u8 pad[0x18]; void (*fn18)(void *); } VehicleTypeCallbacks;
typedef union { u8 b[8]; u32 w[2]; f32 f[2]; } HeroValueBuf;

extern VehicleTypeCallbacks vehicle_type_callbacks[];
extern u8 hero_value_decode_table[];
extern s32 D_001DAAF4_sda;
__asm__(".extern D_001DAAF4_sda, 4");
__asm__(".extern D_L39_002461F8, 4");
extern s32 net_time[];
extern s32 net_host_client_index[];
extern void guber_event_read(void *, void *, s32);
extern VehicleEventHero *guber_find_player(u32);
extern MpVehicle *vehicle_find(s32);
extern void vehicle_remove_gunner(void *, void *, s32);
extern void vehicle_set_driver(void *, void *);
extern void vehicle_remove_driver(void *, void *, s32);
extern void vehicle_set_gunner(void *, void *);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);


/* Reads the encrypted 32-bit value whose index byte is at q: gathers 8 table bytes chosen by the
   index and address, XORs them with the address and returns the second word, or 0 when the index
   is 0. */
static __inline__ u32 decU_00667B68(u8 *q) {
    HeroValueBuf buf;
    s32 n, k, m, i;
    u8 *out;
    u32 value;

    if (*q == 0) {
        value = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        out = buf.b;
        for (i = 0; i < 40; i += 5) {
            *out++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        value = buf.w[1];
    }
    return value;
}

/* Reads the encrypted float whose index byte is at q, the same way as the integer read; 0.0 when
   the index is 0. */
static __inline__ f32 decF_00667B68(u8 *q) {
    HeroValueBuf buf;
    s32 n, k, m, i;
    u8 *out;
    f32 value;

    if (*q == 0) {
        value = 0.0f;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        out = buf.b;
        for (i = 0; i < 40; i += 5) {
            *out++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        value = buf.f[1];
    }
    return value;
}

/* Returns 1 when the hero's encrypted value at +0x19E6 is 0x14, probably the death state. */
static __inline__ u8 isDead_00667B68(VehicleEventHero *ratchet) {
    return decU_00667B68(&ratchet->b19E6) == 0x14;
}

/* Returns 1 when the hero's encrypted float at +0x2476, probably health, is above zero. */
static __inline__ u8 isAlive_00667B68(VehicleEventHero *ratchet) {
    f32 zero_value = 0.0f; if (!(decF_00667B68(&ratchet->b2476) > zero_value)) return 0; return 1;
}

/* Handles a vehicle guber event, by type: seat requests, grants and cancellations (0, 1, 10-13),
   entering and leaving the driver and gunner seats (2-5), destruction (6, 7, 14), setting the
   UID (9) and lowering health (15). */
void vehicle_handle_event(s32 a0, VehicleGuberEvent *event) {
    u32 value;
    VehicleEventHero *player;
    s32 uid;
    MpVehicle *vehicle;
    HeroCamera *q;
    u8 in_vehicle_state;

    uid = event->w8;
    guber_event_read(event, &value, 4);
    player = guber_find_player(value);
    switch (event->w0 & 0xF) {
    case 9: {
        MpVehicle *p;
        s32 j;
        for (j = 0; j < mp_vehicle_count; j++) {
            p = &((MpVehicle *)mp_vehicles)[j];
            if (p->s304 == value) {
                p->id = uid;
                return;
            }
        }
        break;
    }
    case 15: {
        f32 f;
        vehicle = vehicle_find(uid);
        f = (f32)value;
        if (f < vehicle->health) {
            if (vehicle_type_callbacks[vehicle->type].fn18 != 0) {
                (vehicle_type_callbacks + vehicle->type)->fn18(vehicle->moby);
            }
            vehicle->health = f;
        }
        break;
    }
    case 14:
        vehicle = vehicle_find(uid);
        if (vehicle->moby->bBC == 0) {
            vehicle->moby->bBC = 11;
            vehicle->w2E8 = 150;
        }
        break;
    case 6: {
        s32 s = net_time[0] + D_001DAAF4_sda;
        vehicle = vehicle_find(uid);
        if (vehicle->moby->bBC == 0) {
            vehicle_guber_event_new((void *)vehicle, s, 7, -1);
        }
        break;
    }
    case 7:
        vehicle = vehicle_find(uid);
        if (vehicle->moby->bBC == 0) {
            vehicle->moby->bBC = 9;
            vehicle->w2E8 = value;
        }
        break;
    case 13:
        vehicle_cancel_seat_requests(2, uid);
        vehicle = vehicle_find(uid);
        vehicle->gunner_grant_timer = 0;
        break;
    case 12:
        vehicle_cancel_seat_requests(1, uid);
        vehicle = vehicle_find(uid);
        vehicle->driver_grant_timer = 0;
        break;
    /* A request is granted to one player at a time: the timer blocks further grants. */
    case 0:
        if (player != 0) {
            vehicle = vehicle_find(uid);
            if (vehicle->driver_grant_timer <= 0 && vehicle->driver == 0) {
                vehicle->driver_grant_timer = 250;
                vehicle_guber_event_new((void *)vehicle, value, 10, player->p2558->w0);
            }
        }
        break;
    case 10:
        vehicle = vehicle_find(uid);
        if (!isDead_00667B68(player) && isAlive_00667B68(player) && !(in_vehicle_state = (q = player->p2530) != 0 ? (q->b27B != 0 && (decU_00667B68(&player->b19E4) ^ 0x31) == 0) : 0)
            && (player->seat_state == 1 || player->seat_state == 4) && vehicle->driver == 0) {
            vehicle_guber_event_new((void *)vehicle, value, 2, -1);
        } else {
            vehicle_guber_event_new((void *)vehicle, value, 12, net_host_client_index[0]);
        }
        break;
    case 1:
        if (player != 0) {
            vehicle = vehicle_find(uid);
            if (vehicle->gunner_grant_timer <= 0 && vehicle->gunner == 0) {
                vehicle->gunner_grant_timer = 250;
                vehicle_guber_event_new((void *)vehicle, value, 11, player->p2558->w0);
            }
        }
        break;
    case 11:
        if (player != 0) {
            vehicle = vehicle_find(uid);
            if (!isDead_00667B68(player) && isAlive_00667B68(player)
                && (player->seat_state == 2 || player->seat_state == 3) && !(in_vehicle_state = (q = player->p2530) != 0 ? (q->b27B != 0 && (decU_00667B68(&player->b19E4) ^ 0x31) == 0) : 0) && vehicle->gunner == 0) {
                vehicle_guber_event_new((void *)vehicle, value, 3, -1);
            } else {
                vehicle_guber_event_new((void *)vehicle, value, 13, net_host_client_index[0]);
            }
        }
        break;
    case 2:
        if (player != 0) {
            vehicle_cancel_seat_requests(1, uid);
            vehicle = vehicle_find(uid);
            vehicle->driver_grant_timer = 0;
            if (vehicle != 0 && vehicle->driver == 0) {
                if ((u8 *)player == vehicle->gunner) {
                    vehicle_remove_gunner(vehicle, player, 0);
                }
                vehicle_set_driver(vehicle, player);
            }
        }
        break;
    case 3:
        if (player != 0) {
            vehicle_cancel_seat_requests(2, uid);
            vehicle = vehicle_find(uid);
            vehicle->gunner_grant_timer = 0;
            if (vehicle != 0 && vehicle->gunner == 0) {
                if (vehicle->driver == (u8 *)player) {
                    if (player->b1A14 != 0) {
                        camera_fov_set(player->b24C9, 30, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
                        vehicle->w2F8 |= 2;
                    }
                    vehicle_remove_driver(vehicle, player, 0);
                }
                vehicle_set_gunner(vehicle, player);
            }
        }
        break;
    case 4:
        vehicle = vehicle_find(uid);
        if (vehicle != 0) {
            vehicle_remove_driver(vehicle, player, 0);
        }
        break;
    case 5:
        vehicle = vehicle_find(uid);
        if (vehicle != 0) {
            vehicle_remove_gunner(vehicle, player, 0);
        }
        break;
    }
}
/* localdecomp:end func_L39_00667B68 */
