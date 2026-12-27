#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"
#include "structs/globals_network.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `vehicle_update_seats` in src/levels/shared/vehicles/vehicle_update_damage.c.
 * Constants changed from PAL to NTSC-U: 26 -> 31.
 */
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern s32 hero_local_index(void *);

/* localdecomp:start func_L39_006669C8 */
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
    VehicleUpdateSeatsHeroPad *unk_2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 mp_request_slot_index;
    s32 team;
    s32 seat_state;
    s32 unk_2550;
} VehicleSeatHero;
typedef struct MpVehicle {
    u8 pad0[0x2D0];
    VehicleSeatMoby *o2D0;
    u8 pad2D4[4];
    VehicleSeatHero *ratchet;
    VehicleSeatHero *unk_2DC;
    u8 pad2E0[0x2F8 - 0x2E0];
    s32 unk_2F8;
    s16 unk_2FC;
    u8 pad2FE[0x308 - 0x2FE];
    f32 unk_308;
    u8 pad30C[0x328 - 0x30C];
    s32 unk_328;
} MpVehicle;

extern u8 hero_value_decode_table_us[];
extern struct MpLocalPlayerCount *mp_local_player_count_us;
extern struct MpNetworkState mp_network_state_us;
extern struct MpRequestSlots mp_request_slots_us[];
extern VehicleUpdateSeatsVehicleTypeCallbacks D_L39_0033AC08_006669C8[];

extern VehicleSeatHero *hero_local_get_us(s32);
extern void vehicle_find_exit_position(void *, void *, s32);
extern void vehicle_remove_driver_us(void *, void *, s32);
extern void pad_history_clear(void *);
extern void hero_teleport_mp_us(void *, void *, void *, s32, s32);
extern void hero_trail_reset_mp(void *);
extern f32 dist2_xy(void *, void *);
extern void message_show(s32, s32, s32);

static __inline__ u32 decU_006692A0(u8 *q) {
    VehicleUpdateDamageView buf;
    s32 n, k, m, i;
    u8 *d;
    u32 r;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        r = buf.w[1];
    }
    return r;
}

static __inline__ f32 decF_006692A0(u8 *q) {
    VehicleUpdateDamageView buf;
    s32 n, k, m, i;
    u8 *d;
    f32 r;

    if (*q == 0) {
        r = 0.0f;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        r = buf.f[1];
    }
    return r;
}

/* Returns 1 when the hero's encrypted value is 0x14, probably the death state. */
static __inline__ u8 isDead_006692A0(VehicleSeatHero *g) {
    return decU_006692A0(&g->unk_19E6) == 0x14;
}

static __inline__ s32 isState_006692A0(VehicleSeatHero *g, u32 st) {
    u8 r;

    if (g->unk_2530 != 0) {
        r = 0;
        if (g->unk_2530->unk_27B != 0 && (decU_006692A0(&g->unk_19E4) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

/* Returns 1 when the hero's encrypted float, probably health, is zero or less. */
static __inline__ u8 isDown_006692A0(VehicleSeatHero *g) {
    f32 z = 0.0f; if (!(decF_006692A0(&g->unk_2476) <= z)) return 0; return 1;
}

/* Returns 1 when the hero's encrypted float, probably health, is above zero. */
static __inline__ u8 isAlive_006692A0(VehicleSeatHero *g) {
    f32 z = 0.0f; if (!(decF_006692A0(&g->unk_2476) > z)) return 0; return 1;
}

/* Records the vehicle as the hero's requested one and queues a seat request event for it (side 0
   the driver seat, 1 the gunner seat). Returns 1. */
static __inline__ u8 attach_006692A0(MpVehicle *s, VehicleSeatHero *p, s32 side) {
    p->unk_2550 = 0;
    p->unk_252C = s;
    vehicle_guber_event_new(s, p->unk_00, side, mp_network_state_us.host_client);
    return 1;
}

/* Per-frame seat handling for one vehicle: ejects a local driver who pressed to get out, died or
   is in a blocking state, keeps a seated driver on the vehicle, and sends seat requests for local
   heroes near it who press the button. done is set once a seat action has been taken. */
void vehicle_update_seats_us(MpVehicle *s, u8 *done) {
    f32 vec[4] __attribute__((aligned(16)));
    VehicleSeatHero *p;
    s32 r;
    s32 i;
    s32 t;

    r = hero_local_index(s->ratchet);
    if (r >= 0) {
        p = hero_local_get_us(r);
        if ((p->unk_2F0 >= 0x1F && s->o2D0->unk_BC != 0xB && (p->unk_2534->unk_1A4 & 0x10)) || isDown_006692A0(p) ||
            (u8)isState_006692A0(p, 0x31)) {
            vehicle_find_exit_position(s, vec, 1);
            *done = 1;
            s->unk_2F8 |= 2;
            vehicle_remove_driver_us(s, p, 1);
            pad_history_clear(p->unk_2534);
            s->unk_328 = r + 1;
            if (!(s->unk_2F8 & 0x10000000)) {
                hero_teleport_mp_us(p, vec, &p->unk_B0, 1, 0);
            }
        } else if (p->seat_state == 5 || p->seat_state == 3) {
            if (D_L39_0033AC08_006669C8[s->unk_2FC].unk_0C != 0) {
                (D_L39_0033AC08_006669C8 + s->unk_2FC)->unk_0C(s->o2D0);
            }
            if (!(s->unk_2F8 & 0x2000000)) {
                p->unk_2450 = 0x1D;
            }
            if (!(s->unk_2F8 & 0x10000000)) {
                p->unk_A0.q = s->o2D0->unk_10.q;
                p->unk_B0.q = s->o2D0->unk_F0.q;
                p->unk_20.q = s->o2D0->unk_C0.q;
                p->unk_30.q = s->o2D0->unk_D0.q;
                p->unk_40.q = s->o2D0->unk_E0.q;
                hero_trail_reset_mp(p);
            }
        }
    }
    for (i = 0; i < mp_local_player_count_us->count; i++) {
        p = hero_local_get_us(i);
        if (*done == 0 && s->ratchet == 0 && p->unk_251C == 0 && mp_network_state_us.host_silent == 0 &&
            (p->unk_2CC == 0 || p->unk_2CC->unk_AA != 0x10C3) && p->seat_state == 0 &&
            (decU_006692A0(&p->unk_19E4) ^ 0x31) != 0 && (decU_006692A0(&p->unk_19E4) ^ 0x37) != 0 &&
            ((t = mp_request_slots_us[p->mp_request_slot_index].unk_00) == 0 || t == 7) &&
            (s->unk_2DC == 0 || s->unk_2DC->team == p->team) &&
            isAlive_006692A0(p) && s->unk_308 > 0.0f &&
            (!(s->unk_2F8 & 0x400) || ((s->unk_2F8 & 0x100) && p->team == 0) || ((s->unk_2F8 & 0x200) && p->team == 1)) &&
            !isDead_006692A0(p) &&
            (((s->unk_2F8 & 0x1000000) && s->o2D0->unk_10.f[2] - 2.5f <= p->unk_A0.f[2] && p->unk_A0.f[2] <= s->o2D0->unk_10.f[2] + 3.0f &&
              dist2_xy(&s->o2D0->unk_10, &p->unk_A0) < 8.0f) ||
             (!(s->unk_2F8 & 0x1000000) && s->o2D0->unk_10.f[2] - 2.5f <= p->unk_A0.f[2] && p->unk_A0.f[2] <= s->o2D0->unk_10.f[2] + 3.0f &&
              dist2_xy(&s->o2D0->unk_10, &p->unk_A0) < 20.0f))) {
            mp_request_slots_us[p->mp_request_slot_index].unk_00 = 7;
            mp_request_slots_us[p->mp_request_slot_index].left_slot = 10;
            mp_request_slots_us[p->mp_request_slot_index].unk_04 = 0;
            if (s->unk_2F8 & 0x1000000) {
                message_show(0x8C5, 4, p->unk_24C9);
            } else {
                message_show(0x8C2, 4, p->unk_24C9);
            }
            if (p->unk_2534->unk_1A4 & 0x10) {
                p->seat_state = 1;
                attach_006692A0(s, p, 0);
            }
        }
        if (s->ratchet != 0 && mp_network_state_us.host_silent == 0 && !(s->unk_2F8 & 0x100000) && s->ratchet->team == p->team &&
            (p->unk_2CC == 0 || p->unk_2CC->unk_AA != 0x10C3) && s->unk_2DC == 0 &&
            (decU_006692A0(&p->unk_19E4) ^ 0x31) != 0 && (decU_006692A0(&p->unk_19E4) ^ 0x37) != 0 && p->seat_state == 0 &&
            isAlive_006692A0(p) && s->unk_308 > 0.0f &&
            (!(s->unk_2F8 & 0x400) || ((s->unk_2F8 & 0x100) && p->team == 0) || ((s->unk_2F8 & 0x200) && p->team == 1)) &&
            !isDead_006692A0(p) &&
            ((t = mp_request_slots_us[p->mp_request_slot_index].unk_00) == 0 || t == 7) &&
            s->o2D0->unk_10.f[2] - 2.5f <= p->unk_A0.f[2] && p->unk_A0.f[2] <= s->o2D0->unk_10.f[2] + 3.0f &&
            dist2_xy(&s->o2D0->unk_10, &p->unk_A0) < 20.0f) {
            mp_request_slots_us[p->mp_request_slot_index].unk_00 = 7;
            mp_request_slots_us[p->mp_request_slot_index].left_slot = 10;
            mp_request_slots_us[p->mp_request_slot_index].unk_04 = 0;
            message_show(0x8C3, 4, p->unk_24C9);
            if (p->unk_2534->unk_1A4 & 0x10) {
                p->seat_state = 2;
                *done = attach_006692A0(s, p, 1);
            }
        }
        if (s->ratchet == p && (p->unk_2534->unk_1A4 & 2) && (s->o2D0->unk_AA == 0x107C || s->o2D0->unk_AA == 0x107E) &&
            s->o2D0->unk_BC != 0xB && s->o2D0->unk_BC != 10 && p->seat_state != 3 && s->unk_2DC == 0) {
            p->seat_state = 3;
            *done = attach_006692A0(s, p, 1);
        }
        if (s->unk_2DC == p && p->unk_251C == 0 && (p->unk_2534->unk_1A4 & 2) && s->o2D0->unk_BC != 0xB &&
            s->o2D0->unk_BC != 10 && p->seat_state != 4 && (s->o2D0->unk_AA == 0x107C || s->o2D0->unk_AA == 0x107E) &&
            s->ratchet == 0) {
            p->seat_state = 4;
            *done = attach_006692A0(s, p, 0);
        }
    }
}
/* localdecomp:end func_L39_006669C8 */
