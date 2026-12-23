#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L40_003EEE80 (src/levels/shared/L40_003EEC40.c): the core globals at
 * their NTSC-U addresses and 10 in place of 8 for `moby_anim_blend_if_changed`'s last argument (60 Hz) */
/* localdecomp:start func_L40_003EE9D8 */
typedef struct {
    u8 b[16];
} B_003EE9D8;
typedef struct {
    u8 pad0[8];
    s32 id;
    u8 pad0C[0x11C];
    s32 time;
} MpNetworkState;
typedef union {
    u8 b[8];
    u32 w[2];
} HeroValueDecodeBuffer;



extern MpNetworkState mp_network_state_us;
extern s32 net_time_us[];
__asm__(".extern D_L40_00246F10, 4");
extern f32 squad_bot_hop_interval_us;
__asm__(".extern D_L40_00246F14_003EE9D8, 4");
extern f32 D_L40_00246F14_003EE9D8;
__asm__(".extern D_L40_00246F84, 4");
extern s32 D_L40_00246F84;
extern s32 frame_counter_l40_us;
extern s32 squad_bot_claimed_uids_us[2];
extern u8 *coll_hit_moby_l40_us[];
extern u8 scramble_table_us[];

extern u8 *net_msg_recv_free(u8 *, void *);
extern void squad_table_add_member(u8 *, s32);
extern u8 *guber_find_player(s32);
extern s32 target_registry_add(s32, s32);
extern void squad_bot_set_team_colour(u8 *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_if_changed(u8 *, s32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void squad_leader_release_followers(u8 *);
extern f32 func_003887C8(void *, void *);
extern s32 moby_guber_kind(u8 *);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, u8 *);
extern void moby_guber_give_away(u8 *, s32, s32);
extern void moby_guber_take_ownership(u8 *, s32);
extern s32 guber_find_unit(s32);
extern void squad_bot_plan_hop(u8 *, s32, s32);
extern void vec4_copy_discard(void *);
extern void squad_leader_number_followers(u8 *);
extern void squad_bot_die_effects(u8 *);
extern void net_msg_send_destroy_us(s32);
extern void moby_guber_destroy_us(u8 *);
extern u8 *func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void squad_leader_send_release(u8 *, s32);
extern u8 *func_L40_0053BEB0(s32, void *, s32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);


static inline u32 dec_003EE9D8(u8 *q) {
    u32 b;
    u32 n;

    if (*q == 0) {
        b = 0;
    } else {
        HeroValueDecodeBuffer buf;
        u8 *dp;
        u32 a;
        s32 k;
        s32 m;
        s32 j;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        dp = buf.b;
        for (j = 0; j < 40; j += 5) {
            *dp++ = scramble_table_us[m + ((k + j) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
    }
    return b;
}

static inline s32 hit31_003EE9D8(u8 *pl) {
    u8 *e = *(u8 **)(pl + 0x2530);
    u16 hit;

    if (e != 0 && e[0x27B] != 0) {
        hit = 0;
        if ((dec_003EE9D8(pl + 0x19E4) ^ 0x31) == 0) {
            hit++;
        }
    } else {
        hit = 0;
    }
    return hit;
}

static inline s32 alive_003EE9D8(u8 *pl) {
    u8 *q = pl + 0x2476;
    f32 f;
    f32 zero;

    zero = 0.0f;
    if (*q == 0) {
        f = zero;
    } else {
        HeroValueDecodeBuffer buf;
        u8 *dp;
        u32 a;
        u32 n;
        s32 k;
        s32 m;
        s32 j;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        dp = buf.b;
        for (j = 0; j < 40; j += 5) {
            *dp++ = scramble_table_us[m + ((k + j) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        buf.w[0] = a;
        buf.w[1] = buf.w[1] ^ a;
        f = *(f32 *)&buf.w[1];
    }
    {
        s32 ok = f > zero;
        return ok;
    }
}

void squad_bot_handle_messages(s32 uid, u8 *m) {
    u8 *q = *(u8 **)(m + 0x90);
    u8 *v = *(u8 **)(m + 0x68);
    u8 *msg;
    u8 *pl;

    if (*(u8 *)(m + 0x20) == 0x1C) {
        msg = *(u8 **)(q + 0x38);
        while (msg != 0) {
            msg = net_msg_recv_free(msg, q + 0x38);
        }
        return;
    }
    msg = *(u8 **)(q + 0x38);
    while (msg != 0) {
        u8 *hdr = msg + 8;
        if (mp_network_state_us.time < *(s32 *)(hdr + 8)) {
            msg = *(u8 **)(msg + 0x84);
            continue;
        }
        switch (*(s32 *)(msg + 8)) {
        case 1: {
            u8 *data = msg + 0x18;
            switch (*(s32 *)(hdr + 0xC)) {
            case 0: {
                *(s32 *)(v + 0x304) = *(s32 *)(data);
                *(s32 *)(v + 0x29C) = *(s32 *)(data);
                *(s32 *)(v + 0x2B4) = mp_network_state_us.time;
                squad_table_add_member(m, *(s32 *)(v + 0x304));
                pl = guber_find_player(*(s32 *)(v + 0x29C));
                if (pl != 0 && *(u8 **)(pl + 0x2558) != 0 && *(s32 *)(v + 0x2C0) == -1) {
                    target_registry_add(uid, *(s32 *)((*(u8 **)((*(u8 **)(pl + 0x2558)) + 4)) + 0x40));
                    *(s32 *)(v + 0x2C0) = *(s32 *)((*(u8 **)((*(u8 **)(pl + 0x2558)) + 4)) + 0x40);
                }
                {
                    s32 t = -1;
                    if (pl != 0 && *(u8 **)(pl + 0x2558) != 0) {
                        t = *(s32 *)((*(u8 **)((*(u8 **)(pl + 0x2558)) + 4)) + 0x40);
                    }
                    squad_bot_set_team_colour(m, t);
                }
                moby_set_state(m, 0x17, -1);
                break;
            }
            case 1: {
                s32 x;
                x = *(s32 *)(data);
                *(s32 *)(v + 0x308) = x;
                if (x == -1) {
                    if (*(s32 *)(v + 0x29C) != 0) {
                        moby_set_state(m, 0x17, -1);
                    } else {
                        moby_set_state(m, 1, -1);
                    }
                } else {
                    if (*(u8 *)(m + 0x20) == 0x1B) {
                        break;
                    }
                    moby_set_state(m, 0xC, -1);
                }
                break;
            }
            case 2: {
                B_003EE9D8 tmp;
                vu0_q a[1];
                vu0_q b[1];
                vu0_v4 d;
                {
                    tmp = *(B_003EE9D8 *)data;
                    vec_sub_ab(&d, v + 0x2D0, &tmp);
                    data += 0x10;
                    b[0] = *(vu0_q *)&d;
                    a[0] = *(vu0_q *)&d;
                    *(vu0_q *)(v + 0x2D0) = *(vu0_q *)&tmp;
                    *(B_003EE9D8 *)(v + 0x370) = *(B_003EE9D8 *)data;
                    data += 0x10;
                    *(B_003EE9D8 *)(v + 0x380) = *(B_003EE9D8 *)data;
                    ((struct { u8 _p[0x2B4]; s32 v; } *)v)->v = *(s32 *)(data + 0x10);
                    if (!(squad_bot_hop_interval_us < (f32)(mp_network_state_us.time - *(s32 *)(v + 0x2B4)))) {
                        *(u8 *)(m + 0x20) = 0x18;
                    }
                }
                break;
            }
            case 3:
                *(s32 *)(v + 0x280) = *(s32 *)(data);
                break;
            case 4:
                moby_set_state(m, 0x1B, -1);
                moby_anim_blend_if_changed(m, 0, 0, 10);
                *(s32 *)(m + 0x98) = 0;
                *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & ~0x1000;
                moby_sounds_stop_mp(m, 1);
                break;
            case 5: {
                u8 *t;
                moby_set_state(m, 0x17, -1);
                t = *(u8 **)(m + 0x24);
                *(u16 *)(m + 0x34) &= ~0x41;
                *(u16 *)(m + 0x34) |= *(u16 *)(t + 0x44) & 0x1000;
                *(s32 *)(m + 0x98) = *(s32 *)(t + 0x10);
                *(f32 *)(m + 0x10) = *(f32 *)(data);
                data += 4;
                *(f32 *)(m + 0x14) = *(f32 *)(data);
                *(f32 *)(m + 0x18) = *(f32 *)(data + 4) + 1.3f;
                *(f32 *)(m + 0x18) = func_003BE7F0(m + 0x10, 0, 0, 0.5f);
                *(s32 *)(v + 0x2B4) = mp_network_state_us.time;
                break;
            }
            case 6:
                squad_leader_release_followers(m);
                break;
            case 7: {
                B_003EE9D8 tmp;
                {
                    tmp = *(B_003EE9D8 *)data;
                    func_003887C8(v + 0x390, &tmp);
                    func_003887C8(v + 0x390, m + 0x10);
                    *(vu0_q *)(v + 0x390) = *(vu0_q *)&tmp;
                    if (*(u8 *)(m + 0x20) == 1) {
                        moby_set_state(m, 3, -1);
                    }
                }
                break;
            }
            }
            msg = net_msg_recv_free(msg, q + 0x38);
            break;
        }
        case 2:
            moby_set_state(m, 0x1C, -1);
            net_msg_recv_free(msg, q + 0x38);
            return;
        case 4:
            if (moby_guber_kind(m) != 0 && *(u8 *)(v + 0x33C) == 0) {
                u8 *p;
                u8 *w;
                *(u8 *)(v + 0x33C) = 1;
                *(s32 *)(v + 0x26C) = *(s32 *)(msg + 0x18);
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                w = p + net_msg_header_us(5, uid, mp_network_state_us.time + 0x1F4, *(s32 *)(hdr + 0xC), p);
                *(s32 *)w = *(s32 *)(v + 0x26C);
                w += 4;
                *(s32 *)p = w - p;
            }
            msg = net_msg_recv_free(msg, q + 0x38);
            break;
        case 5: {
            u8 *data;
            *(u8 *)(v + 0x33C) = 1;
            data = msg + 0x18;
            if (*(s32 *)(hdr + 0xC) != mp_network_state_us.id) {
                moby_guber_give_away(m, *(s32 *)(hdr + 0xC), *(s32 *)(hdr + 8));
            } else {
                moby_guber_take_ownership(m, *(s32 *)(hdr + 8));
                *(s32 *)(v + 0x300) = 2;
                *(u8 *)(v + 0x33D) = 0;
                if (guber_find_unit(squad_bot_claimed_uids_us[0]) == 0) {
                    squad_bot_claimed_uids_us[0] = uid;
                } else {
                    squad_bot_claimed_uids_us[1] = uid;
                }
            }
            *(s32 *)(v + 0x26C) = *(s32 *)(data);
            msg = net_msg_recv_free(msg, q + 0x38);
            break;
        }
        default:
            msg = net_msg_recv_free(msg, q + 0x38);
            break;
        }
    }
    if (*(u8 *)(m + 0x20) == 0x18 && D_L40_00246F14_003EE9D8 < (f32)(net_time_us[0] - *(s32 *)(v + 0x2B4))) {
        if (*(s16 *)(v + 0x254) != 0) {
            *(u8 *)(m + 0x20) = 0x19;
        } else {
            *(u8 *)(m + 0x20) = 0x17;
        }
        {
            f32 z = *(f32 *)(m + 0x18);
            *(vu0_q *)(m + 0x10) = *(vu0_q *)(v + 0x2D0);
            *(f32 *)(m + 0x18) = z;
        }
        *(vu0_q *)(m + 0xF0) = *(vu0_q *)(v + 0x370);
        *(vu0_q *)(v + 0x110) = *(vu0_q *)(v + 0x380);
        if (D_L40_00246F84 == 1) {
            {
                vu0_v4 tmp;
                {
                    *(vu0_q *)&tmp = *(vu0_q *)(v + 0x2D0);
                    vec4_copy_discard(&tmp);
                }
            }
            {
                vu0_v4 tmp;
                {
                    *(vu0_q *)&tmp = *(vu0_q *)(v + 0x370);
                    vec4_copy_discard(&tmp);
                }
            }
        }
        *(s32 *)(v + 0x12C) = frame_counter_l40_us - 1;
    }
    if (*(s32 *)(v + 0x304) != 0) {
        if (*(u8 *)(m + 0x20) == 0x17 || *(u8 *)(m + 0x20) == 0x19) {
            s32 now = net_time_us[0];
            if (squad_bot_hop_interval_us < (f32)(now - *(s32 *)(v + 0x2B4))) {
                *(s32 *)(v + 0x2B4) = now;
                *(u8 *)(m + 0x20) = 0x18;
                squad_bot_plan_hop(m, uid, moby_guber_kind(m));
                return;
            }
        }
        pl = guber_find_player(*(s32 *)(v + 0x29C));
        if (pl != 0 && (dec_003EE9D8(pl + 0x19E6) ^ 0x14) != 0 && (u8)hit31_003EE9D8(pl) == 0 && (u8)alive_003EE9D8(pl)) {
            *(vu0_q *)(v + 0x340) = *(vu0_q *)(*(u8 **)(pl + 0x2524) + 0x10);
            *(f32 *)(v + 0x240) = *(f32 *)((*(u8 **)(pl + 0x2524)) + 0xF8);
            if (*(s16 *)(v + 0x254) == 1) {
                if (*(u8 *)(m + 0x20) == 0x17) {
                    moby_set_state(m, 0x19, -1);
                }
            } else if (*(u8 *)(m + 0x20) == 0x19) {
                moby_set_state(m, 0x17, -1);
            }
            if (*(s32 *)(v + 0x264) == 0x539) {
                squad_leader_number_followers(m);
            }
        } else if (pl != 0 && ((dec_003EE9D8(pl + 0x19E6) ^ 0x14) == 0 || (u8)hit31_003EE9D8(pl) != 0) && *(u8 *)(m + 0x20) != 0x1C) {
            u8 *o;
            squad_bot_die_effects(m);
            net_msg_send_destroy_us(uid);
            moby_guber_destroy_us(m);
            o = func_L01_0032FE90(m + 0x10, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x1010000, 0,
                                  0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (o != 0) {
                *(u8 **)(o + 0xB8) = m;
            }
            moby_set_state(m, 0x25, -1);
            *(s32 *)(m + 0x98) = 0;
            *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop_mp(m, 1);
            return;
        }
        squad_leader_send_release(m, uid);
    }
    if (*(u8 *)(m + 0x20) != 0xC || *(s32 *)(v + 0x308) == 0) {
        return;
    }
    if (((u32)*(s32 *)(v + 0x29C) >> 28) == mp_network_state_us.id) {
        guber_find_player(*(s32 *)(v + 0x29C));
    }
    if (*(s32 *)(v + 0x308) == -1) {
        if (*(s32 *)(v + 0x304) != 0) {
            moby_set_state(m, 0x17, -1);
        } else {
            moby_set_state(m, 1, -1);
        }
    }
    *(u8 **)(v + 0x230) = func_L40_0053BEB0(*(s32 *)(v + 0x308), v + 0x220, -1, 1);
    if (*(u8 **)(v + 0x230) == 0) {
        *(s16 *)(v + 0x234) = 0;
        return;
    }
    {
        vu0_v4 b;
        vu0_v4 a;
        {
            vu0_v4 *pb;
            b = *(vu0_v4 *)(v + 0x220);
            a = *(vu0_v4 *)(m + 0x10);
            b.z += 0.1f;
            a.z += 0.5f;
            pb = &b;
            if (*(s16 *)(v + 0x234) == 1) {
                vu0_v4 *pa;
                if ((frame_counter_l40_us & 0x1F) != (((s32)m >> 8) & 0x1F)) {
                    return;
                }
                pa = &a;
                if (func_003887C8(pa, pb) < 50.0f) {
                    if (func_003CE740(pa, pb, 0, m, 0) == 0 ||
                        (coll_hit_moby_l40_us[0] != 0 && coll_hit_moby_l40_us[0] == *(u8 **)(v + 0x230))) {
                        *(s16 *)(v + 0x234) = 1;
                    } else {
                        *(s16 *)(v + 0x234) = 0;
                    }
                } else {
                    *(s16 *)(v + 0x234) = 0;
                }
            } else {
                vu0_v4 *pa;
                if ((frame_counter_l40_us & 7) != (((s32)m >> 8) & 7)) {
                    return;
                }
                pa = &a;
                if (func_003887C8(pa, pb) < 50.0f) {
                    if (func_003CE740(pa, pb, 0, m, 0) == 0 ||
                        (coll_hit_moby_l40_us[0] != 0 && coll_hit_moby_l40_us[0] == *(u8 **)(v + 0x230))) {
                        *(s16 *)(v + 0x234) = 1;
                    } else {
                        *(s16 *)(v + 0x234) = 0;
                    }
                } else {
                    *(s16 *)(v + 0x234) = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L40_003EE9D8 */
