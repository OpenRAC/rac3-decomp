#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/vehicles_types.h"
#include "structs/mp_hero.h"

/*
 * NTSC-U version of `vehicle_handle_event` in
 * src/levels/shared/vehicles/vehicle_cancel_seat_requests.c. Constants changed from PAL to NTSC-U:
 * 150 -> 180; 250 -> 300.
 */
extern s32 mp_vehicle_count_us;
extern char mp_vehicles_us[];
extern void vehicle_guber_event_new(void *, u32, s32, s32);

/* localdecomp:start func_L39_00665290 */
typedef struct {
    s32 id;
    u8 pad4[0x2D0 - 4];
    VehicleHandleEventView *moby;
    u8 pad2D4[4];
    u8 *driver;
    u8 *gunner;
    u8 pad2E0[8];
    s32 unk_2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    u32 unk_2F8;
    s16 type;
    u8 pad2FE[0x304 - 0x2FE];
    s16 unk_304;
    u8 pad306[2];
    f32 health;
    u8 pad30C[0x31C - 0x30C];
    s32 driver_grant_timer;
    s32 gunner_grant_timer;
    u8 pad324[0x340 - 0x324];
} MpVehicle;
typedef struct {
    u8 pad0[0x19E4];
    u8 state;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x1A14 - 0x19E7];
    u8 is_local;
    u8 pad1A15[0x2476 - 0x1A15];
    u8 unk_2476;
    u8 pad2477[0x24C9 - 0x2477];
    u8 local_player;
    u8 pad24CA[0x2530 - 0x24CA];
    VehicleHandleEventHeroCamera *own_camera;
    u8 pad2534[0x254C - 0x2534];
    s32 seat_state;
    u8 pad2550[8];
    HeroNetRecord *net_data;
} VehicleEventHero;

extern VehicleHandleEventVehicleTypeCallbacks vehicle_type_callbacks_us[];
extern u8 hero_value_decode_table_us[];
extern s32 D_001DAAF4_sda_00665290;
__asm__(".extern D_001DAAF4_sda_00665290, 4");
__asm__(".extern D_L39_00246378, 4");
extern s32 net_time_us[];
extern s32 net_host_client_index_us[];
extern void guber_event_read(void *, void *, s32);
extern struct MpHero *guber_find_player(u32);
extern MpVehicle *vehicle_find(s32);
extern void vehicle_remove_gunner_us(void *, void *, s32);
extern void vehicle_set_driver(void *, void *);
extern void vehicle_remove_driver_us(void *, void *, s32);
extern void vehicle_set_gunner(void *, void *);
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);


static __inline__ u32 decU_00667B68(u8 *q) {
    HeroValueBuf buf;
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

static __inline__ f32 decF_00667B68(u8 *q) {
    HeroValueBuf buf;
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
static __inline__ u8 isDead_00667B68(VehicleEventHero *g) {
    return decU_00667B68(&g->unk_19E6) == 0x14;
}

/* Returns 1 when the hero's encrypted float, probably health, is above zero. */
static __inline__ u8 isAlive_00667B68(VehicleEventHero *g) {
    f32 z = 0.0f; if (decF_00667B68(&g->unk_2476) > z) {
    } else {
        return 0;
    } return 1;
}

/* Handles a vehicle guber event, by type: seat requests, grants and cancellations (0, 1, 10-13),
   entering and leaving the driver and gunner seats (2-5), destruction (6, 7, 14), setting the UID
   (9) and lowering health (15). */
void vehicle_handle_event_us(s32 a0, VehicleGuberEvent *a1) {
    u32 v;
    struct MpHero *g;
    s32 id;
    MpVehicle *o;
    VehicleHandleEventHeroCamera *q;
    u8 host;

    id = a1->uid;
    guber_event_read(a1, &v, 4);
    g = guber_find_player(v);
    switch (a1->unk_00 & 0xF) {
    case 9: {
        MpVehicle *p;
        s32 j;
        for (j = 0; j < mp_vehicle_count_us; j++) {
            p = &((MpVehicle *)mp_vehicles_us)[j];
            if (p->unk_304 == v) {
                p->id = id;
                return;
            }
        }
        break;
    }
    case 15: {
        f32 f;
        o = vehicle_find(id);
        f = (f32)v;
        if (f < o->health) {
            if (vehicle_type_callbacks_us[o->type].fn18 != 0) {
                (vehicle_type_callbacks_us + o->type)->fn18(o->moby);
            }
            o->health = f;
        }
        break;
    }
    case 14:
        o = vehicle_find(id);
        if (o->moby->unk_BC == 0) {
            o->moby->unk_BC = 11;
            o->unk_2E8 = 180;
        }
        break;
    case 6: {
        s32 s = net_time_us[0] + D_001DAAF4_sda_00665290;
        o = vehicle_find(id);
        if (o->moby->unk_BC == 0) {
            vehicle_guber_event_new(o, s, 7, -1);
        }
        break;
    }
    case 7:
        o = vehicle_find(id);
        if (o->moby->unk_BC == 0) {
            o->moby->unk_BC = 9;
            o->unk_2E8 = v;
        }
        break;
    case 13:
        vehicle_cancel_seat_requests(2, id);
        o = vehicle_find(id);
        o->gunner_grant_timer = 0;
        break;
    case 12:
        vehicle_cancel_seat_requests(1, id);
        o = vehicle_find(id);
        o->driver_grant_timer = 0;
        break;
    case 0:
        if (g != 0) {
            o = vehicle_find(id);
            if (o->driver_grant_timer <= 0 && o->driver == 0) {
                o->driver_grant_timer = 300;
                vehicle_guber_event_new(o, v, 10, ((HeroNetRecord *)g->net_data)->target);
            }
        }
        break;
    case 10:
        o = vehicle_find(id);
        if (!isDead_00667B68(g) && isAlive_00667B68(g) && !(host = (q = g->own_camera) != 0 ? (q->unk_27B != 0 && (decU_00667B68(&g->state) ^ 0x31) == 0) : 0)
            && (g->vehicle_mode == 1 || g->vehicle_mode == 4) && o->driver == 0) {
            vehicle_guber_event_new(o, v, 2, -1);
        } else {
            vehicle_guber_event_new(o, v, 12, net_host_client_index_us[0]);
        }
        break;
    case 1:
        if (g != 0) {
            o = vehicle_find(id);
            if (o->gunner_grant_timer <= 0 && o->gunner == 0) {
                o->gunner_grant_timer = 300;
                vehicle_guber_event_new(o, v, 11, ((HeroNetRecord *)g->net_data)->target);
            }
        }
        break;
    case 11:
        if (g != 0) {
            o = vehicle_find(id);
            if (!isDead_00667B68(g) && isAlive_00667B68(g)
                && (g->vehicle_mode == 2 || g->vehicle_mode == 3) && !(host = (q = g->own_camera) != 0 ? (q->unk_27B != 0 && (decU_00667B68(&g->state) ^ 0x31) == 0) : 0) && o->gunner == 0) {
                vehicle_guber_event_new(o, v, 3, -1);
            } else {
                vehicle_guber_event_new(o, v, 13, net_host_client_index_us[0]);
            }
        }
        break;
    case 2:
        if (g != 0) {
            vehicle_cancel_seat_requests(1, id);
            o = vehicle_find(id);
            o->driver_grant_timer = 0;
            if (o != 0 && o->driver == 0) {
                if ((u8 *)g == o->gunner) {
                    vehicle_remove_gunner_us(o, g, 0);
                }
                vehicle_set_driver(o, g);
            }
        }
        break;
    case 3:
        if (g != 0) {
            vehicle_cancel_seat_requests(2, id);
            o = vehicle_find(id);
            o->gunner_grant_timer = 0;
            if (o != 0 && o->gunner == 0) {
                if (o->driver == (u8 *)g) {
                    if (g->is_local != 0) {
                        camera_fov_set_us(g->local_player, 30, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
                        o->unk_2F8 |= 2;
                    }
                    vehicle_remove_driver_us(o, g, 0);
                }
                vehicle_set_gunner(o, g);
            }
        }
        break;
    case 4:
        o = vehicle_find(id);
        if (o != 0) {
            vehicle_remove_driver_us(o, g, 0);
        }
        break;
    case 5:
        o = vehicle_find(id);
        if (o != 0) {
            vehicle_remove_gunner_us(o, g, 0);
        }
        break;
    }
}
/* localdecomp:end func_L39_00665290 */
