#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_update_damage.h"
#include "vu0.h"
#include "structs/globals_network.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L39_00668D60 */
typedef struct MpVehicleDamageView {
    u8 pad0[0x270];
    u8 pos270[0x60];
    VehicleDamageMoby *moby;
    u8 pad2D4[4];
    VehicleDamageHero *driver;
    VehicleDamageHero *gunner;
    u8 pad2E0[8];
    s32 destroy_time;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 flags;
    u8 pad2FC[0x308 - 0x2FC];
    f32 health;
    u8 pad30C[0x328 - 0x30C];
    s32 unk_328;
} MpVehicleDamageView;

extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage(void *, void *);
extern s32 hero_record_attacker_mp(void *, void *, s32);
extern s32 func_00132100(f32);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern s32 hero_local_index(void *);
extern void rumble_start_id(s32, s32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern u8 net_is_host[];
extern s32 net_host_client_index[];
extern s32 net_time[];
extern f32 D_001DAAEC_sda;
extern f32 D_001DAAF0_sda;
__asm__(".extern D_001DAAEC_sda, 4");
__asm__(".extern D_001DAAF0_sda, 4");

/* Handles damage and destruction of a vehicle: ignores hits from the riders' own team, and on
   the console in charge sends the new health (event 15) and the destroy request (event 6). When
   the destruction timer expires it throws the riders out (or kills them), spawns the explosion
   and marks the moby wrecked (state 10). */
void vehicle_update_damage(MpVehicleDamageView *vehicle) {
    struct MobyHit *hit;
    f32 damage;
    f32 new_health;
    f32 vec[4];
    VehicleDamageHero *x;
    s32 local_index;

    hit = damage_queue_get(vehicle->moby, -1, 0);
    if (hit != 0 && hit->attacker != 0) {
        if ((vehicle->driver != 0 && hero_record_attacker_mp(vehicle->driver, hit->attacker, 0) == 0) ||
            (vehicle->gunner != 0 && hero_record_attacker_mp(vehicle->gunner, hit->attacker, 0) == 0)) {
            vehicle->moby->hit = 0xFF;
            return;
        }
    }
    damage = moby_hit_damage(vehicle->moby, hit);
    if (damage != 0.0f) {
        if ((vehicle->driver == 0 && vehicle->gunner == 0 && net_is_host[0] != 0) || (vehicle->driver != 0 && vehicle->driver->unk_1A14 != 0) ||
            (vehicle->gunner != 0 && vehicle->gunner->unk_1A14 != 0)) {
            if (hit->unk_29[0] >= 3 && (hit->attacker == 0 || ((VehicleDamageMoby *)hit->attacker)->oclass != 0x15A5)) {
                damage *= 2.2f;
            }
            new_health = vehicle->health - damage;
            if (vehicle->driver != 0) {
                hero_record_attacker_mp(vehicle->driver, hit->attacker, 0);
            }
            if (vehicle->gunner != 0) {
                hero_record_attacker_mp(vehicle->gunner, hit->attacker, 0);
            }
            vehicle_guber_event_new(vehicle, func_00132100(new_health), 0xF, -1);
        }
    }
    if (vehicle->health < 0.0f) {
        vehicle->health = 0.0f;
    }
    if (vehicle->health <= 0.0f) {
        vehicle_guber_event_new(vehicle, 0xFFFFFFFF, 6, net_host_client_index[0]);
    }
    vehicle->moby->hit = 0xFF;
    if ((vehicle->moby->class_byte == 9 && net_time[0] >= vehicle->destroy_time) || (vehicle->moby->class_byte == 0xB && vehicle->destroy_time <= 0)) {
        vehicle->moby->collision = 0;
        vehicle->moby->mode_flags |= 0x41;
        if (vehicle->driver != 0) {
            local_index = hero_local_index(vehicle->driver);
            if (local_index >= 0) {
                vehicle->unk_328 = local_index + 1;
            }
            if (vehicle->flags & 0x4000000) {
                vehicle->driver->vt->unk_34(vehicle->driver, 0x39, 1, 0, 1);
            } else {
                vehicle->driver->unk_2524->unk_98 = 0;
                vehicle->driver->unk_1A0A = 1;
            }
            if (vehicle->driver->unk_1A14 != 0) {
                rumble_start_id(0x1C, vehicle->driver->unk_2534);
            }
        }
        if (vehicle->gunner != 0) {
            local_index = hero_local_index(vehicle->gunner);
            if (local_index >= 0) {
                vehicle->unk_328 = local_index + 1;
            }
            if (vehicle->flags & 0x4000000) {
                vehicle->gunner->vt->unk_34(vehicle->gunner, 0x39, 1, 0, 1);
            } else {
                vehicle->gunner->unk_2524->unk_98 = 0;
                vehicle->gunner->unk_1A0A = 1;
            }
            if (vehicle->gunner->unk_1A14 != 0) {
                rumble_start_id(0x1C, vehicle->gunner->unk_2534);
            }
        }
        if (vehicle->moby->oclass == 0x10C2) {
            class_sound_play_mp(0, 0, vehicle->moby, 0x10C2);
        }
        vec_set_length(vec, vehicle->pos270, 0.10000001f);
        if (vehicle->moby->class_byte != 0xB) {
            explosion_spawn(vehicle->moby->pos10, 1, 25, 20, 20, 20, 45, 2, 1.5f, 10.0f, D_001DAAEC_sda, D_001DAAF0_sda,
                              0, 0, 0, 0, 1, 0, 0x1010001, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_break_apart(vehicle->moby, 0x3FF, vec, 1, 35, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
        } else {
            crate_debris_spawn(vehicle->moby, 0x3FF, vec, 0xFF, 1.0f, 1.5f, 0.5f, 0.75f, 1.0f, 0xB4, 0, 0, 0x23, -1.0f, 1.0f, 1.0f, 0, 3);
        }
        vehicle->moby->class_byte = 0xA;
        vehicle->moby->state_time = 0;
    }
}
/* localdecomp:end func_L39_00668D60 */

/* localdecomp:start func_L39_006692A0 */
typedef struct VehicleSeatHero {
    s32 unk_00;
    u8 pad4[0x20 - 0x4];
    VehicleUpdateSeatsView unk_20;
    VehicleUpdateSeatsView unk_30;
    VehicleUpdateSeatsView unk_40;
    u8 pad50[0xA0 - 0x50];
    VehicleUpdateSeatsView unk_A0;
    VehicleUpdateSeatsView unk_B0;
    u8 padC0[0x2CC - 0xC0];
    VehicleSeatMoby *unk_2CC;
    u8 pad2D0[0x2F0 - 0x2D0];
    s32 unk_2F0;
    u8 pad2F4[0x19E4 - 0x2F4];
    u8 unk_19E4;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x2450 - 0x19E7];
    s32 unk_2450;
    u8 pad2454[0x2476 - 0x2454];
    u8 unk_2476;
    u8 pad2477[0x24C9 - 0x2477];
    u8 unk_24C9;
    u8 pad24CA[0x251C - 0x24CA];
    s32 unk_251C;
    u8 pad2520[0x252C - 0x2520];
    void *unk_252C;
    HeroCamera *unk_2530;
    VehicleUpdateSeatsHeroPad *pad;
    u8 pad2538[0x2544 - 0x2538];
    s32 mp_request_slot_index;
    s32 team;
    s32 seat_state;
    s32 unk_2550;
} VehicleSeatHero;
typedef struct MpVehicle {
    u8 pad0[0x2D0];
    VehicleSeatMoby *moby;
    u8 pad2D4[4];
    VehicleSeatHero *driver;
    VehicleSeatHero *gunner;
    u8 pad2E0[0x2F8 - 0x2E0];
    s32 flags;
    s16 type;
    u8 pad2FE[0x308 - 0x2FE];
    f32 health;
    u8 pad30C[0x328 - 0x30C];
    s32 unk_328;
} MpVehicle;
extern u8 hero_value_decode_table[];
extern struct MpLocalPlayerCount *mp_local_player_count;
extern struct MpNetworkState mp_network_state;
extern struct MpRequestSlots mp_request_slots[];
extern VehicleUpdateSeatsVehicleTypeCallbacks vehicle_type_callbacks_006692A0[];

extern VehicleSeatHero *hero_local_get(s32);
extern void vehicle_find_exit_position(void *, void *, s32);
extern void vehicle_remove_driver(void *, void *, s32);
extern void pad_history_clear(void *);
extern void hero_teleport_mp(void *, void *, void *, s32, s32);
extern void hero_trail_reset_mp(void *);
extern f32 dist2_xy(void *, void *);
extern void message_show(s32, s32, s32);

/* Reads the encrypted 32-bit value whose index byte is at q: gathers 8 table bytes chosen by the
   index and address, XORs them with the address and returns the second word, or 0 when the index
   is 0. */
static __inline__ u32 decU_006692A0(u8 *q) {
    VehicleUpdateDamageView buf;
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
static __inline__ f32 decF_006692A0(u8 *q) {
    VehicleUpdateDamageView buf;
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

/* Returns 1 when the hero's encrypted value is 0x14, probably the death state. */
static __inline__ u8 isDead_006692A0(VehicleSeatHero *ratchet) {
    return decU_006692A0(&ratchet->unk_19E6) == 0x14;
}

/*
 * Returns 1 when the hero's +0x2530 object has its byte +0x27B set and the encrypted state equals
 * st.
 */
static __inline__ s32 isState_006692A0(VehicleSeatHero *ratchet, u32 state) {
    u8 result;

    if (ratchet->unk_2530 != 0) {
        result = 0;
        if (ratchet->unk_2530->unk_27B != 0 && (decU_006692A0(&ratchet->unk_19E4) ^ state) == 0) {
            result |= 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/* Returns 1 when the hero's encrypted float, probably health, is zero or less. */
static __inline__ u8 isDown_006692A0(VehicleSeatHero *ratchet) {
    f32 zero_value = 0.0f; if (!(decF_006692A0(&ratchet->unk_2476) <= zero_value)) return 0; return 1;
}

/* Returns 1 when the hero's encrypted float, probably health, is above zero. */
static __inline__ u8 isAlive_006692A0(VehicleSeatHero *ratchet) {
    f32 zero_value = 0.0f; if (!(decF_006692A0(&ratchet->unk_2476) > zero_value)) return 0; return 1;
}

/* Records the vehicle as the hero's requested one and queues a seat request event for it (side 0
   the driver seat, 1 the gunner seat). Returns 1. */
static __inline__ u8 attach_006692A0(MpVehicle *vehicle, VehicleSeatHero *ratchet, s32 seat) {
    ratchet->unk_2550 = 0;
    ratchet->unk_252C = vehicle;
    vehicle_guber_event_new(vehicle, ratchet->unk_00, seat, mp_network_state.host_client);
    return 1;
}

/* Per-frame seat handling for one vehicle: ejects a local driver who pressed to get out, died or
   is in a blocking state, keeps a seated driver on the vehicle, and sends seat requests for
   local heroes near it who press the button. done is set once a seat action has been taken. */
void vehicle_update_seats(MpVehicle *vehicle, u8 *done) {
    f32 vec[4] __attribute__((aligned(16)));
    VehicleSeatHero *ratchet;
    s32 local_index;
    s32 i;
    s32 t;

    local_index = hero_local_index(vehicle->driver);
    if (local_index >= 0) {
        ratchet = hero_local_get(local_index);
        if ((ratchet->unk_2F0 >= 0x1A && vehicle->moby->class_byte != 0xB && (ratchet->pad->unk_1A4 & 0x10)) || isDown_006692A0(ratchet) ||
            (u8)isState_006692A0(ratchet, 0x31)) {
            vehicle_find_exit_position(vehicle, vec, 1);
            *done = 1;
            vehicle->flags |= 2;
            vehicle_remove_driver(vehicle, ratchet, 1);
            pad_history_clear(ratchet->pad);
            vehicle->unk_328 = local_index + 1;
            if (!(vehicle->flags & 0x10000000)) {
                hero_teleport_mp(ratchet, vec, &ratchet->unk_B0, 1, 0);
            }
        } else if (ratchet->seat_state == 5 || ratchet->seat_state == 3) {
            if (vehicle_type_callbacks_006692A0[vehicle->type].unk_0C != 0) {
                (vehicle_type_callbacks_006692A0 + vehicle->type)->unk_0C(vehicle->moby);
            }
            if (!(vehicle->flags & 0x2000000)) {
                ratchet->unk_2450 = 0x1D;
            }
            if (!(vehicle->flags & 0x10000000)) {
                ratchet->unk_A0.q = vehicle->moby->position.q;
                ratchet->unk_B0.q = vehicle->moby->rotation.q;
                ratchet->unk_20.q = vehicle->moby->matrix.q;
                ratchet->unk_30.q = vehicle->moby->unk_D0.q;
                ratchet->unk_40.q = vehicle->moby->unk_E0.q;
                hero_trail_reset_mp(ratchet);
            }
        }
    }
    for (i = 0; i < mp_local_player_count->count; i++) {
        ratchet = hero_local_get(i);
        if (*done == 0 && vehicle->driver == 0 && ratchet->unk_251C == 0 && mp_network_state.host_silent == 0 &&
            (ratchet->unk_2CC == 0 || ratchet->unk_2CC->oclass != 0x10C3) && ratchet->seat_state == 0 &&
            (decU_006692A0(&ratchet->unk_19E4) ^ 0x31) != 0 && (decU_006692A0(&ratchet->unk_19E4) ^ 0x37) != 0 &&
            ((t = mp_request_slots[ratchet->mp_request_slot_index].unk_00) == 0 || t == 7) &&
            (vehicle->gunner == 0 || vehicle->gunner->team == ratchet->team) &&
            isAlive_006692A0(ratchet) && vehicle->health > 0.0f &&
            (!(vehicle->flags & 0x400) || ((vehicle->flags & 0x100) && ratchet->team == 0) || ((vehicle->flags & 0x200) && ratchet->team == 1)) &&
            !isDead_006692A0(ratchet) &&
            (((vehicle->flags & 0x1000000) && vehicle->moby->position.f[2] - 2.5f <= ratchet->unk_A0.f[2] && ratchet->unk_A0.f[2] <= vehicle->moby->position.f[2] + 3.0f &&
              dist2_xy(&vehicle->moby->position, &ratchet->unk_A0) < 8.0f) ||
             (!(vehicle->flags & 0x1000000) && vehicle->moby->position.f[2] - 2.5f <= ratchet->unk_A0.f[2] && ratchet->unk_A0.f[2] <= vehicle->moby->position.f[2] + 3.0f &&
              dist2_xy(&vehicle->moby->position, &ratchet->unk_A0) < 20.0f))) {
            mp_request_slots[ratchet->mp_request_slot_index].unk_00 = 7;
            mp_request_slots[ratchet->mp_request_slot_index].left_slot = 10;
            mp_request_slots[ratchet->mp_request_slot_index].unk_04 = 0;
            if (vehicle->flags & 0x1000000) {
                message_show(0x8C5, 4, ratchet->unk_24C9);
            } else {
                message_show(0x8C2, 4, ratchet->unk_24C9);
            }
            if (ratchet->pad->unk_1A4 & 0x10) {
                ratchet->seat_state = 1;
                attach_006692A0(vehicle, ratchet, 0);
            }
        }
        /* The gunner seat is offered only to the driver's team. */
        if (vehicle->driver != 0 && mp_network_state.host_silent == 0 && !(vehicle->flags & 0x100000) && vehicle->driver->team == ratchet->team &&
            (ratchet->unk_2CC == 0 || ratchet->unk_2CC->oclass != 0x10C3) && vehicle->gunner == 0 &&
            (decU_006692A0(&ratchet->unk_19E4) ^ 0x31) != 0 && (decU_006692A0(&ratchet->unk_19E4) ^ 0x37) != 0 && ratchet->seat_state == 0 &&
            isAlive_006692A0(ratchet) && vehicle->health > 0.0f &&
            (!(vehicle->flags & 0x400) || ((vehicle->flags & 0x100) && ratchet->team == 0) || ((vehicle->flags & 0x200) && ratchet->team == 1)) &&
            !isDead_006692A0(ratchet) &&
            ((t = mp_request_slots[ratchet->mp_request_slot_index].unk_00) == 0 || t == 7) &&
            vehicle->moby->position.f[2] - 2.5f <= ratchet->unk_A0.f[2] && ratchet->unk_A0.f[2] <= vehicle->moby->position.f[2] + 3.0f &&
            dist2_xy(&vehicle->moby->position, &ratchet->unk_A0) < 20.0f) {
            mp_request_slots[ratchet->mp_request_slot_index].unk_00 = 7;
            mp_request_slots[ratchet->mp_request_slot_index].left_slot = 10;
            mp_request_slots[ratchet->mp_request_slot_index].unk_04 = 0;
            message_show(0x8C3, 4, ratchet->unk_24C9);
            if (ratchet->pad->unk_1A4 & 0x10) {
                ratchet->seat_state = 2;
                *done = attach_006692A0(vehicle, ratchet, 1);
            }
        }
        if (vehicle->driver == ratchet && (ratchet->pad->unk_1A4 & 2) && (vehicle->moby->oclass == 0x107C || vehicle->moby->oclass == 0x107E) &&
            vehicle->moby->class_byte != 0xB && vehicle->moby->class_byte != 10 && ratchet->seat_state != 3 && vehicle->gunner == 0) {
            ratchet->seat_state = 3;
            *done = attach_006692A0(vehicle, ratchet, 1);
        }
        if (vehicle->gunner == ratchet && ratchet->unk_251C == 0 && (ratchet->pad->unk_1A4 & 2) && vehicle->moby->class_byte != 0xB &&
            vehicle->moby->class_byte != 10 && ratchet->seat_state != 4 && (vehicle->moby->oclass == 0x107C || vehicle->moby->oclass == 0x107E) &&
            vehicle->driver == 0) {
            ratchet->seat_state = 4;
            *done = attach_006692A0(vehicle, ratchet, 0);
        }
    }
}
/* localdecomp:end func_L39_006692A0 */

/* localdecomp:start func_L39_0066A028 */
typedef struct Ent_0066A028 {
    s32 a, b, c, d, e;
    void (*f)(void *);
    s32 g;
} Ent_0066A028;
typedef struct MpVehicleAimView {
    u8 pad0[0x210];
    VehicleUpdateSeatsView unk_210;
    VehicleUpdateSeatsView unk_220;
    u8 pad230[0x2D0 - 0x230];
    struct Moby *moby;
    u8 pad2D4[0x2E4 - 0x2D4];
    s32 aim_send_time;
    u8 pad2E8[0x2F8 - 0x2E8];
    s32 flags;
    s16 type;
    u8 pad2FE[0x328 - 0x2FE];
    s32 unk_328;
} MpVehicleAimView;
typedef struct VehicleGunnerHero {
    u8 pad0[0x20];
    vu0_q matrix_x;
    vu0_q matrix_y;
    vu0_q matrix_z;
    u8 pad50[0xA0 - 0x50];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x2F0 - 0xC0];
    s32 state_timer;
    u8 pad2F4[0x19E4 - 0x2F4];
    u8 state;
    u8 pad19E5[0x1A14 - 0x19E5];
    u8 is_local;
    u8 pad1A15[0x2450 - 0x1A15];
    s32 camera_request;
    u8 pad2454[0x2476 - 0x2454];
    u8 unk_2476;
    u8 pad2477[0x24C9 - 0x2477];
    u8 local_player;
    u8 pad24CA[0x2528 - 0x24CA];
    MpVehicleAimView *vehicle;
    u8 pad252C[4];
    HeroCamera *own_camera;
    VehicleUpdateSeatsHeroPad *unk_2534;
    u8 pad2538[0x254C - 0x2538];
    s32 seat_state;
} VehicleGunnerHero;

extern struct VehicleTypeCallbacks vehicle_type_callbacks[];
extern void vehicle_remove_gunner(void *, void *, s32);
extern f32 angle_between(f32, f32);
extern void vehicle_send_state(void *, s32, s32, s32, s32);

/* Reads the encrypted 32-bit value whose index byte is at q: gathers 8 table bytes chosen by the
   index and address, XORs them with the address and returns the second word, or 0 when the index
   is 0. */
static __inline__ u32 DecU_0066A028(u8 *q) {
    VehicleUpdateDamageView buf;
    u32 value;

    if (*q == 0) {
        value = 0;
    } else {
        u32 x;
        s32 n = *q;
        s32 k = ((u32)q - n) & 7;
        s32 m = n + 1;
        s32 i;
        u8 *out = buf.b;

        for (i = 0; i < 40; i += 5) {
            *out++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        buf.w[0] = x;
        buf.w[1] ^= x;
        value = buf.w[1];
    }
    return value;
}

/* Reads the encrypted float whose index byte is at q, the same way as the integer read; 0.0 when
   the index is 0. */
static __inline__ f32 DecF_0066A028(u8 *q) {
    VehicleUpdateDamageView buf;
    u32 x;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *out;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    x = buf.w[0] ^ (u32)q;
    buf.w[0] = x;
    buf.w[1] ^= x;
    return buf.f[1];
}

/* Returns 1 when the encrypted float at q is at most v. */
static __inline__ s32 LeF_0066A028(u8 *q, f32 limit) {
    return DecF_0066A028(q) <= limit;
}

/* Per-frame update of a local hero in the gunner seat: runs the vehicle class's callback, holds
   the hero on the vehicle, lets him out (exit button, death or blocking state, unless done is
   set), and sends the aim vector when it has changed, at most every 0x39 frames. */
void vehicle_update_gunner(VehicleGunnerHero *ratchet, s32 done) {
    MpVehicleAimView *vehicle;
    VehicleUpdateSeatsView exit_pos;
    s32 now;
    u8 in_vehicle_state;

    if (ratchet->seat_state != 6) {
        return;
    }
    vehicle = ratchet->vehicle;
    if (vehicle == 0) {
        return;
    }
    if (vehicle_type_callbacks[vehicle->type].unk_14 != 0) {
        ((Ent_0066A028 *)vehicle_type_callbacks)[vehicle->type].f(vehicle->moby);
    }
    if (ratchet->is_local == 0) {
        return;
    }
    now = net_time[0];
    if (!(vehicle->flags & 0x8000000)) {
        ratchet->camera_request = 0x1D;
    }
    ratchet->position = *(vu0_q *)&vehicle->moby->position;
    ratchet->rotation = *(vu0_q *)&vehicle->moby->rotation;
    ratchet->matrix_x = *(vu0_q *)&vehicle->moby->matrix;
    ratchet->matrix_y = *(vu0_q *)&vehicle->moby->matrix[1];
    ratchet->matrix_z = *(vu0_q *)&vehicle->moby->matrix[2];
    hero_trail_reset_mp(ratchet);
    if (done == 0 && vehicle->moby->class_byte != 0xB) {
        if ((ratchet->state_timer >= 0x1A && (ratchet->unk_2534->unk_1A4 & 0x10)) || (u8)LeF_0066A028(&ratchet->unk_2476, 0.0f) || (in_vehicle_state = (ratchet->own_camera != 0 ? (ratchet->own_camera->unk_27B != 0 && (DecU_0066A028(&ratchet->state) ^ 0x31) == 0) : 0))) {
            pad_history_clear(ratchet->unk_2534);
            vehicle->unk_328 = ratchet->local_player + 1;
            vehicle_find_exit_position(vehicle, &exit_pos, 0);
            vehicle_remove_gunner(vehicle, ratchet, 1);
            hero_teleport_mp(ratchet, &exit_pos, &ratchet->rotation, 1, 0);
        }
    }
    if (now >= vehicle->aim_send_time + 0x39) {
        if (angle_between(vehicle->unk_220.f[0], vehicle->unk_210.f[0]) > 0.03f ||
            angle_between(vehicle->unk_220.f[1], vehicle->unk_210.f[1]) > 0.03f ||
            angle_between(vehicle->unk_220.f[2], vehicle->unk_210.f[2]) > 0.03f) {
            vehicle->aim_send_time = now;
            vehicle_send_state(vehicle, now, 0, 0, 1);
            vehicle->unk_220 = vehicle->unk_210;
        }
    }
}
/* localdecomp:end func_L39_0066A028 */
