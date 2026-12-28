#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

extern s32 mp_vehicle_count_us;
extern struct MpVehicles mp_vehicles_us[];
extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_00668698 */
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
    VehicleUpdateMoby *o2D0;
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
    /* 0x00 */ Fn_0066AFA0 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ Fn_0066AFA0 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} VehicleClassCallbacks;

extern struct MpNetworkState mp_network_state_us;
extern VehicleClassCallbacks vehicle_type_callbacks_us[];
extern VehicleUpdateMoby *coll_query_moby_list_us __attribute__((section(".data")));
extern s32 *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern s32 timer_tick_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 ball_damage_us(void *, s32, s32, s32, f32);
extern void vehicle_set_team_color(void *, s32);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern void net_smooth_reset(void *, void *, s32);
extern void vehicle_update_damage_us(void *);
extern void vehicle_update_motion(void *, s32);
extern void vehicle_update_seats_us(void *, u8 *);
extern void vehicle_remove_driver_us(void *, void *, s32);
extern void vehicle_remove_gunner_us(void *, void *, s32);
extern void hero_die_mp_us(void *, s32);
extern void vehicle_update_gunner_us(void *, u8);

/* reads an encrypted u32 (the same sequence as `mp_vehicle_view_mode_update`'s) */
static __inline__ u32 decrypt_0066AFA0(u8 *q) {
    VehicleUpdateDecodeBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 j;
    u8 *dp;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    dp = buf.b;
    for (j = 0; j < 40; j += 5) {
        *dp++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Per-frame update of all vehicles: keeps riders in the vehicle state, tints by team, sends
   unused vehicles that strayed from home back after 7200 frames, respawns wrecked ones, runs
   damage, movement and seat handling, then updates each local gunner. */
void vehicle_update_all_us(void) {
    s32 i;
    s32 k;
    u8 flag;
    s32 t;
    VehicleUpdateRecord *e;
    VehicleUpdateRider *pl;
    struct Moby *o;
    u8 b;
    s32 v;

    flag = 0;
    t = mp_network_state_us.time;
    for (i = 0; i < mp_vehicle_count_us; i++) {
        e = (VehicleUpdateRecord *)&mp_vehicles_us[i];
        if (e != 0 && e->o2D0 != 0) {
            if (++e->counter2 > 100) {
                e->counter2 = 100;
            }
            if (e->counter2 > 60 && e->health <= 0.0f && e->unk_324 != 0) {
                b = e->o2D0->class_byte;
                if (b != 9) {
                    if (b != 10) {
                        if (b != 11) {
                            if (b != 7) {
                                if (b != 8) {
                                    if (e->driver != 0) {
                                        e->driver->unk_320 = 2;
                                    }
                                    if (e->gunner != 0) {
                                        /* BUG: this writes the driver again, not the gunner.
                                           The Asian versions write the gunner. */
                                        ASIA_OR(e->gunner, e->driver)->unk_320 = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (mp_network_state_us.host != 0) {
                timer_tick_us(&e->timer);
                timer_tick_us(&e->timer2);
            }
            e->unk_32C = -1;
            if (e->driver != 0) {
                u32 dec = decrypt_0066AFA0(&e->driver->unk_19E4);
                if ((dec ^ 0x31) != 0 && e->o2D0->oclass != 0x10C2) {
                    e->driver->vt->unk_34(e->driver, 0x31, 1, 0, 1);
                    if (!(e->flags & 0x4000000)) {
                        e->driver->unk_1A0A = 1;
                    }
                }
            }
            if (e->gunner != 0) {
                u32 dec = decrypt_0066AFA0(&e->gunner->unk_19E4);
                if ((dec ^ 0x31) != 0) {
                    e->gunner->vt->unk_34(e->gunner, 0x31, 1, 0, 1);
                    if (!(e->flags & 0x4000000)) {
                        e->gunner->unk_1A0A = 1;
                    }
                }
            }
            if (e->driver != 0) {
                v = e->driver->team;
                vehicle_set_team_color(e, v);
                e->unk_32C = v;
                e->counter = 0;
            } else if (e->gunner != 0) {
                v = e->gunner->team;
                vehicle_set_team_color(e, v);
                e->unk_32C = v;
                e->counter = 0;
            } else {
                s32 f = e->flags;
                if (f & 0x400) {
                    if (f & 0x100) {
                        vehicle_set_team_color(e, 0);
                        e->unk_32C = 0;
                    } else if (f & 0x200) {
                        vehicle_set_team_color(e, 1);
                        e->unk_32C = 1;
                    }
                } else if (e->type == 0) {
                    e->o2D0->glow_color = 0x787878;
                } else {
                    moby_set_colour(e->o2D0, 0x80, 0x80, 0x80);
                }
                if (e->o2D0->class_byte == 0) {
                    vu0_v4 d;
                    vec_sub_ba(&d, &e->position, &e->o2D0->position);
                    if (vec3_dot_us(&d, &d) > 10.0f) {
                        if (++e->counter > 7200) {
                            e->health = 0.0f;
                            vehicle_guber_event_new(e, 0xFFFFFFFF, 6, mp_network_state_us.host_client);
                        }
                    }
                }
            }
            o = e->o2D0;
            if (o->class_byte == 7) {
                o->collision = 0;
                e->o2D0->mode_flags |= 0x41;
                timer_tick_us(&e->respawn_timer);
                if (e->respawn_timer <= 0) {
                    s32 r = ball_damage_us(&e->position, 1, 0, 0, e->unk_314 * 1.75f);
                    if (r == 0 || (r == 1 && coll_query_moby_list_us->oclass == 0x1981)) {
                        Fn_0066AFA0 fn;
                        e->o2D0->position = e->position;
                        e->o2D0->rotation = e->rotation;
                        e->position2 = e->position;
                        e->unk_200 = e->rotation;
                        fn = vehicle_type_callbacks_us[e->type].unk_00;
                        if (fn != 0) {
                            fn(e->o2D0);
                        }
                        net_smooth_reset(e->track, &e->o2D0->position, mp_network_state_us.time);
                        e->unk_324 = 0;
                        e->o2D0->hit = 0xFF;
                        e->flags |= 8;
                        if (e->flags & 0x300) {
                            e->flags |= 0x400;
                        }
                        e->o2D0->collision = e->o2D0->pclass->collision;
                        e->o2D0->mode_flags &= 0xFFBE;
                        e->o2D0->class_byte = 0;
                    }
                }
            } else if (o->class_byte == 8) {
                o->collision = 0;
                e->o2D0->mode_flags |= 0x41;
            } else if (o->class_byte != 10) {
                vehicle_update_damage_us(e);
                vehicle_update_motion(e, t);
                vehicle_update_seats_us(e, &flag);
                if (vehicle_type_callbacks_us[e->type].unk_10 != 0) {
                    (vehicle_type_callbacks_us + e->type)->unk_10(e->o2D0);
                }
            } else if (o->state_time > 180) {
                o->class_byte = 7;
                e->respawn_timer = e->respawn_frames;
                e->o2D0->counter = 0;
                if (e->driver != 0) {
                    pl = e->driver;
                    if (!(e->flags & 0x4000000)) {
                        pl->vt->unk_34(e->driver, 0x76, 0, 0, 0);
                        pl->unk_1A0A = 1;
                    }
                    vehicle_remove_driver_us(e, pl, 0);
                    if (!(e->flags & 0x4000000)) {
                        hero_die_mp_us(pl, 0);
                        pl->unk_1A0A = 1;
                    }
                }
                if (e->gunner != 0) {
                    pl = e->gunner;
                    if (!(e->flags & 0x4000000)) {
                        pl->vt->unk_34(e->gunner, 0x76, 0, 0, 0);
                        pl->unk_1A0A = 1;
                    }
                    vehicle_remove_gunner_us(e, pl, 0);
                    if (!(e->flags & 0x4000000)) {
                        hero_die_mp_us(pl, 0);
                        pl->unk_1A0A = 1;
                    }
                }
            }
            e->o2D0->counter++;
        }
    }
    for (k = 0; k < 8; k++) {
        pl = (VehicleUpdateRider *)mp_player_objects_us[k];
        if (pl != 0) {
            vehicle_update_gunner_us(pl, flag);
        }
    }
}
/* localdecomp:end func_L39_00668698 */
