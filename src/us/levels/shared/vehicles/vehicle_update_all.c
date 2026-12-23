#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066AFA0 (src/levels/shared/L39_0066AFA0.c) */
typedef struct { s32 id; u8 p4[0x2CC]; s32 w2D0; u8 p2D4[0x340 - 0x2D4]; } MpVehicleListEntry;
extern s32 mp_vehicle_count_us;
extern MpVehicleListEntry mp_vehicles_us[];
extern s32 mp_vehicle_count_us;
extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_00668698 */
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
    VehicleUpdateMoby *o2D0;
    u8 pad2D4[4];
    VehicleUpdateRider *p2D8;
    VehicleUpdateRider *p2DC;
    u8 pad2E0[0x2EC - 0x2E0];
    s32 w2EC;
    s32 w2F0;
    s32 w2F4;
    s32 w2F8;
    s16 h2FC;
    u8 pad2FE[0x308 - 0x2FE];
    f32 f308;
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

extern VehicleUpdateNetState mp_network_state_us;
extern VehicleClassCallbacks vehicle_type_callbacks_us[];
extern VehicleUpdateMoby *coll_query_moby_list_us __attribute__((section(".data")));
extern s32 *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern s32 func_00388398(void *);
extern f32 func_00388730(void *, void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 func_003CF790(void *, s32, s32, s32, f32);
extern void vehicle_set_team_color(void *, s32);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern void net_smooth_reset(void *, void *, s32);
extern void vehicle_update_damage(void *);
extern void vehicle_update_motion(void *, s32);
extern void vehicle_update_seats(void *, u8 *);
extern void vehicle_remove_driver_us(void *, void *, s32);
extern void vehicle_remove_gunner_us(void *, void *, s32);
extern void hero_die_mp(void *, s32);
extern void vehicle_update_gunner_us(void *, u8);

/* reads an encrypted u32 (the same sequence as func_L39_0066ADA0's) */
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

void vehicle_update_all_us(void) {
    s32 i;
    s32 k;
    u8 flag;
    s32 t;
    VehicleUpdateRecord *e;
    VehicleUpdateRider *pl;
    VehicleUpdateMoby *o;
    u8 b;
    s32 v;

    flag = 0;
    t = mp_network_state_us.w128;
    for (i = 0; i < mp_vehicle_count_us; i++) {
        e = (VehicleUpdateRecord *)&mp_vehicles_us[i];
        if (e != 0 && e->o2D0 != 0) {
            if (++e->w330 > 100) {
                e->w330 = 100;
            }
            if (e->w330 > 60 && e->f308 <= 0.0f && e->w324 != 0) {
                b = e->o2D0->bBC;
                if (b != 9) {
                    if (b != 10) {
                        if (b != 11) {
                            if (b != 7) {
                                if (b != 8) {
                                    if (e->p2D8 != 0) {
                                        e->p2D8->h320 = 2;
                                    }
                                    if (e->p2DC != 0) {
                                        e->p2D8->h320 = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (mp_network_state_us.b168 != 0) {
                func_00388398(&e->w31C);
                func_00388398(&e->w320);
            }
            e->w32C = -1;
            if (e->p2D8 != 0) {
                u32 dec = decrypt_0066AFA0(&e->p2D8->b19E4);
                if ((dec ^ 0x31) != 0 && e->o2D0->hAA != 0x10C2) {
                    e->p2D8->vt->f34(e->p2D8, 0x31, 1, 0, 1);
                    if (!(e->w2F8 & 0x4000000)) {
                        e->p2D8->b1A0A = 1;
                    }
                }
            }
            if (e->p2DC != 0) {
                u32 dec = decrypt_0066AFA0(&e->p2DC->b19E4);
                if ((dec ^ 0x31) != 0) {
                    e->p2DC->vt->f34(e->p2DC, 0x31, 1, 0, 1);
                    if (!(e->w2F8 & 0x4000000)) {
                        e->p2DC->b1A0A = 1;
                    }
                }
            }
            if (e->p2D8 != 0) {
                v = e->p2D8->w2548;
                vehicle_set_team_color(e, v);
                e->w32C = v;
                e->w2EC = 0;
            } else if (e->p2DC != 0) {
                v = e->p2DC->w2548;
                vehicle_set_team_color(e, v);
                e->w32C = v;
                e->w2EC = 0;
            } else {
                s32 f = e->w2F8;
                if (f & 0x400) {
                    if (f & 0x100) {
                        vehicle_set_team_color(e, 0);
                        e->w32C = 0;
                    } else if (f & 0x200) {
                        vehicle_set_team_color(e, 1);
                        e->w32C = 1;
                    }
                } else if (e->h2FC == 0) {
                    e->o2D0->w78 = 0x787878;
                } else {
                    moby_set_colour(e->o2D0, 0x80, 0x80, 0x80);
                }
                if (e->o2D0->bBC == 0) {
                    vu0_v4 d;
                    vec_sub_ba(&d, &e->q290, &e->o2D0->v10);
                    if (func_00388730(&d, &d) > 10.0f) {
                        if (++e->w2EC > 7200) {
                            e->f308 = 0.0f;
                            vehicle_guber_event_new(e, 0xFFFFFFFF, 6, mp_network_state_us.w16C);
                        }
                    }
                }
            }
            o = e->o2D0;
            if (o->bBC == 7) {
                o->w98 = 0;
                e->o2D0->h34 |= 0x41;
                func_00388398(&e->w2F0);
                if (e->w2F0 <= 0) {
                    s32 r = func_003CF790(&e->q290, 1, 0, 0, e->f314 * 1.75f);
                    if (r == 0 || (r == 1 && coll_query_moby_list_us->hAA == 0x1981)) {
                        Fn_0066AFA0 fn;
                        e->o2D0->v10 = e->q290;
                        e->o2D0->qF0 = e->q2A0;
                        e->q1F0 = e->q290;
                        e->q200 = e->q2A0;
                        fn = vehicle_type_callbacks_us[e->h2FC].f0;
                        if (fn != 0) {
                            fn(e->o2D0);
                        }
                        net_smooth_reset(e->v20, &e->o2D0->v10, mp_network_state_us.w128);
                        e->w324 = 0;
                        e->o2D0->bA8 = 0xFF;
                        e->w2F8 |= 8;
                        if (e->w2F8 & 0x300) {
                            e->w2F8 |= 0x400;
                        }
                        e->o2D0->w98 = e->o2D0->p24->w10;
                        e->o2D0->h34 &= 0xFFBE;
                        e->o2D0->bBC = 0;
                    }
                }
            } else if (o->bBC == 8) {
                o->w98 = 0;
                e->o2D0->h34 |= 0x41;
            } else if (o->bBC != 10) {
                vehicle_update_damage(e);
                vehicle_update_motion(e, t);
                vehicle_update_seats(e, &flag);
                if (vehicle_type_callbacks_us[e->h2FC].f10 != 0) {
                    (vehicle_type_callbacks_us + e->h2FC)->f10(e->o2D0);
                }
            } else if (o->h96 > 180) {
                o->bBC = 7;
                e->w2F0 = e->w2F4;
                e->o2D0->h96 = 0;
                if (e->p2D8 != 0) {
                    pl = e->p2D8;
                    if (!(e->w2F8 & 0x4000000)) {
                        pl->vt->f34(e->p2D8, 0x76, 0, 0, 0);
                        pl->b1A0A = 1;
                    }
                    vehicle_remove_driver_us(e, pl, 0);
                    if (!(e->w2F8 & 0x4000000)) {
                        hero_die_mp(pl, 0);
                        pl->b1A0A = 1;
                    }
                }
                if (e->p2DC != 0) {
                    pl = e->p2DC;
                    if (!(e->w2F8 & 0x4000000)) {
                        pl->vt->f34(e->p2DC, 0x76, 0, 0, 0);
                        pl->b1A0A = 1;
                    }
                    vehicle_remove_gunner_us(e, pl, 0);
                    if (!(e->w2F8 & 0x4000000)) {
                        hero_die_mp(pl, 0);
                        pl->b1A0A = 1;
                    }
                }
            }
            e->o2D0->h96++;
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
