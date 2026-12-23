#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_0040B1D0 (src/levels/shared/L40_0040A4D0.c): 17 -> 20; 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.0100531 -> 0.00698132; 0.502655 -> 0.418879; 0.0036 -> 0.0025; 0.12 -> 0.1; 0.0139626 -> 0.00969627; 0.698132 -> 0.581776 */
#include "vu0.h"
extern s32 net_time_us[];
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, u8*msg);
extern u8*net_msg_alloc(void);
extern f32 func_003BE7F0(void *pos, s32 a1, s32 a2, f32 f);
extern s32 mp_map_id_us[] __attribute__((section(".sdata")));
extern s32 *D_L40_0028FF00[];
extern s32 net_time_us[];
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_L40_0053BEB0(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
extern f32 ranger_hop_duration_us;
extern s32 net_time_us[];
extern void ranger_anim_blend_both(u8 *a0, s32 a1, s32 a2, s32 a3);

/* localdecomp:start func_L40_0040AB18 */
#include "vu0.h"

extern s32 *D_L40_0028FF00[];
extern s32 mp_map_id_us[] __attribute__((section(".sdata")));
extern s32 net_time_us[];
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_L40_0053BEB0(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
__asm__(".extern D_L40_002473CC, 4");
__asm__(".extern D_L40_002473D0, 4");
__asm__(".extern D_L40_002473D4, 4");
__asm__(".extern D_L40_002473D8, 4");
extern f32 ranger_hop_late_limit_us;
extern f32 ranger_hop_duration_us;
extern f32 ranger_walk_speed_us;
extern f32 ranger_walk_acceleration_us;
typedef struct {
    f32 x, y, z, w;
} UnalignedVec4; /* 4-aligned: copied with ldl/ldr */

extern s32 frame_counter_l40_us[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0x2C4]; s32 f2C4; } RangerHopVars; /* the guber's pVar (a struct store: the f32 global load may pass it) */
typedef struct { u8 pad0[8]; s32 client; u8 padC[0x128 - 0xC]; s32 time; } MpNetworkState; /* the net state: this console's client, the network time */
extern MpNetworkState mp_network_state_us;
extern u8 *local_hero_moby_us; /* the local hero's moby; no early .extern: ps2as expands lw into lui/lw on one register */
extern u8 *coll_hit_moby_l40_us[];
extern void ranger_die_effects(u8 *m);
extern void ranger_anim_blend_both(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void moby_guber_destroy_us();
extern void net_msg_send_destroy_us(s32 uid);
extern void walker_set_params(u8 *m, f32 a, f32 b, f32 c, f32 d);
extern void moby_set_state(u8 *m, s32 state, s32 a2);
extern f32 func_003BE7F0(void *pos, s32 a1, s32 a2, f32 f);
extern u8 *func_L01_0032FE90_0040AB18(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *guber_find_player(u32);
extern s32 moby_guber_kind(u8 *m);
extern void moby_guber_take_ownership(u8 *m, s32 a1);
extern void moby_guber_give_away(u8 *m, s32 a1, s32 a2);
extern u8 *net_msg_recv_free(u8 *msg, void *list);
extern f32 vec_distance_squared(void *a, void *b);
extern void func_00388830(void *d, void *s, f32 k);
extern s32 func_003CE740(void *a, void *b, s32 a2, u8 *m, s32 a4);

/* whether a message type belongs to an ownership hand-over (4 asks the owner, 5 names the new one) */
static __inline__ u8 handover_0040B1D0(s32 type) {
    return type == 4 || type == 5;
}

/* The guber's messages from the network: path, target and state (1), killed (2), and the
   ownership hand-over (4, 5); then the return of a Ranger that left the map (state 5), and in
   states 2 and 3 whether its target is in sight. */
void func_L40_0040AB18(s32 uid, u8 *m) {
    u8 *v = *(u8 **)(m + 0x68);
    u8 *g = *(u8 **)(m + 0x90);
    u8 *msg;
    s32 *h;
    s32 type;
    vu0_v4 a;
    vu0_v4 tg;
    vu0_v4 vel;
    vu0_v4 d;

    if (*(u8 *)(v + 0x3E) == 2) {
        ranger_die_effects(m);
        net_msg_send_destroy_us(uid);
        moby_guber_destroy_us(m);
        return;
    }
    msg = *(u8 **)(g + 0x38);
    while (msg != 0) {
        h = (s32 *)(msg + 8);
        if (mp_network_state_us.time < h[2]) {
            msg = *(u8 **)(msg + 0x84);
            continue;
        }
        type = *(s32 *)(msg + 8);
        switch (type) {
        case 1:
            switch (h[3]) {
            case 3:
                *(s32 *)(v + 0x340) = *(s32 *)(msg + 0x18);
                *(s32 *)(v + 0x290) = *(s32 *)(msg + 0x18);
                ranger_anim_blend_both(m, 9, 0, 0x14);
                walker_set_params(m, ranger_walk_acceleration_us * 0.000277777785f, ranger_walk_speed_us * 0.0166666675f, 0.00698131742f, 0.418879062f);
                if (*(s32 *)(m + 0x28) == 0 && m != local_hero_moby_us && *(s32 *)(msg + 0x1C) != -1 && *(s32 *)(v + 0x2C8) != -1) {
                    f32 z = *(f32 *)(m + 0x18);
                    f32 dz = 1.0f;

                    *(vu0_v4 *)(m + 0x10) = *(vu0_v4 *)((u8 *)D_L40_0028FF00[*(s32 *)(v + 0x2C8)] + 0x10 + *(s32 *)(msg + 0x1C) * 16);
                    if (mp_map_id_us[0] == 0x2C || mp_map_id_us[0] == 0x36 || mp_map_id_us[0] == 0x28 || mp_map_id_us[0] == 0x32) {
                        dz = 8.0f;
                    }
                    *(f32 *)(m + 0x18) = z + dz;
                    *(f32 *)(m + 0x18) = func_003BE7F0(m + 0x10, 0, 0, 0.5f);
                }
                break;
            case 0:
                walker_set_params(m, 0.00249999994f, 0.100000009f, 0.00969627406f, 0.58177644f);
                *(s32 *)(v + 0x368) = *(s32 *)(msg + 0x18);
                moby_set_state(m, 2, -1);
                if (*(s32 *)(v + 0x368) == -1) {
                    walker_set_params(m, ranger_walk_acceleration_us * 0.000277777785f, ranger_walk_speed_us * 0.0166666675f, 0.00969627406f, 0.58177644f);
                    moby_set_state(m, 1, -1);
                }
                break;
            case 1: {
                s32 t;

                *(UnalignedVec4 *)&a = *(UnalignedVec4 *)(msg + 0x18);
                vec_sub_ab(&d, v + 0x300, &a);
                vel = d;
                tg = d;
                *(vu0_v4 *)(v + 0x300) = a;
                *(UnalignedVec4 *)(v + 0x390) = *(UnalignedVec4 *)(msg + 0x28);
                *(UnalignedVec4 *)(v + 0x380) = *(UnalignedVec4 *)(msg + 0x38);
                t = *(s32 *)(msg + 0x48);
                ((RangerHopVars *)v)->f2C4 = t;
                if (!(ranger_hop_late_limit_us < (f32)(mp_network_state_us.time - t))) {
                    *(u8 *)(m + 0x20) = 5;
                }
                break;
            }
            case 2:
                *(s32 *)(v + 0x290) = *(s32 *)(msg + 0x18);
                *(s32 *)(v + 0x340) = *(s32 *)(msg + 0x18);
                break;
            }
            msg = net_msg_recv_free(msg, g + 0x38);
            continue;
        case 2: {
            u8 *fx;
            u8 *q;

            ranger_die_effects(m);
            moby_guber_destroy_us(m);
            fx = func_L01_0032FE90_0040AB18(m + 0x10, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                   0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (fx != 0) {
                *(u8 **)(fx + 0xB8) = m;
            }
            if ((u32)*(s32 *)(v + 0x2AC) >> 28 == mp_network_state_us.client) {
                q = guber_find_player(*(s32 *)(v + 0x2AC));
                if (q != 0) {
                    *(u8 *)(q + 0x1A11) = 0;
                }
            }
            return;
        }
        case 4:
            if (moby_guber_kind(m) && *(u8 *)(v + 0x2D0) == 0) {
                u8 *out;
                u8 *p;

                *(u8 *)(v + 0x2D0) = handover_0040B1D0(type);
                *(s32 *)(v + 0x378) = *(s32 *)(msg + 0x18);
                out = net_msg_alloc();
                if (out == 0) {
                    return;
                }
                p = out + net_msg_header_us(5, uid, mp_network_state_us.time + 500, h[3], out);
                *(s32 *)p = *(s32 *)(v + 0x378);
                p += 4;
                *(s32 *)out = p - out;
            }
            msg = net_msg_recv_free(msg, g + 0x38);
            continue;
        case 5:
            *(u8 *)(v + 0x2D0) = handover_0040B1D0(type);
            if (h[3] != mp_network_state_us.client) {
                moby_guber_give_away(m, h[3], h[2]);
            } else {
                moby_guber_take_ownership(m, h[2]);
            }
            msg = net_msg_recv_free(msg, g + 0x38);
            continue;
        }
        msg = net_msg_recv_free(msg, g + 0x38);
    }
    if (*(u8 *)(m + 0x20) == 5 && (f32)(net_time_us[0] - *(s32 *)(v + 0x2C4)) > ranger_hop_duration_us) {
        moby_set_state(m, 6, -1);
        *(vu0_v4 *)(m + 0x10) = *(vu0_v4 *)(v + 0x300);
        *(vu0_v4 *)(m + 0xF0) = *(vu0_v4 *)(v + 0x390);
        *(vu0_v4 *)(v + 0x110) = *(vu0_v4 *)(v + 0x380);
        *(s32 *)(v + 0x12C) = frame_counter_l40_us[0] - 1;
    }
    if ((u32)(*(u8 *)(m + 0x20) - 2) < 2) {
        u8 *q;
        s32 ok;

        if (*(s32 *)(v + 0x368) == 0) {
            return;
        }
        if ((u32)*(s32 *)(v + 0x2AC) >> 28 == mp_network_state_us.client) {
            u8 *hero = guber_find_player(*(s32 *)(v + 0x2AC));

            if (hero != 0) {
                *(u8 *)(hero + 0x1A11) = 0;
            }
        }
        if (*(s32 *)(v + 0x368) == -1) {
            moby_set_state(m, 1, -1);
        }
        *(s16 *)(v + 0x234) = 0;
        *(s32 *)(v + 0x230) = func_L40_0053BEB0(*(s32 *)(v + 0x368), (vu0_v4 *)(v + 0x220), -1, 1);
        if (*(s32 *)(v + 0x230) == 0) {
            return;
        }
        ok = 1;
        a = *(vu0_v4 *)(m + 0x10);
        a.z += 1.0f;
        tg = *(vu0_v4 *)(v + 0x220);
        tg.z += 0.699999988f;
        q = guber_find_player(*(s32 *)(v + 0x368));
        if (q != 0 && *(s16 *)(q + 0x2D8) != 0) {
            vel = *(vu0_v4 *)(*(u8 **)(q + 0x2524) + 0xE0);
            func_00388830(&vel, &vel, 0.699999988f);
            tg.z -= 0.699999988f;
            vec_add_ab(&tg, &tg, &vel);
        }
        if (vec_distance_squared(&a, &tg) < *(f32 *)(v + 0x2C0) * 4.0f * *(f32 *)(v + 0x2C0)) {
            *(s32 *)(*(u8 **)(v + 0x270) + 0x98) = 0;
            if (func_003CE740(&a, &tg, 0x10, m, 0) != 0) {
                if (coll_hit_moby_l40_us[0] == 0 || coll_hit_moby_l40_us[0] != *(u8 **)(v + 0x230)) {
                    ok = 0;
                }
            }
            *(s32 *)(*(u8 **)(v + 0x270) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(v + 0x270) + 0x24) + 0x10);
        } else {
            ok = 0;
        }
        if (ok == 1) {
            *(s16 *)(v + 0x234) = ok;
        }
    }
}
/* localdecomp:end func_L40_0040AB18 */
