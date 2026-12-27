#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mp_core_records.h"
#include "structs/globals_network.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `squad_bot_handle_messages` in
 * src/levels/shared/gameplay/navigation/squad_bot_steer_to.c: the core globals at their NTSC-U
 * addresses and 10 in place of 8 for `moby_anim_blend_if_changed`'s last argument (60 Hz).
 */
/* localdecomp:start func_L40_003EE9D8 */
typedef struct {
    u8 b[16];
} B_003EE9D8;


extern struct MpNetworkState mp_network_state_us;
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
extern void squad_table_add_member(struct Moby *, s32);
extern u8 *guber_find_player(s32);
extern s32 target_registry_add(s32, s32);
extern void squad_bot_set_team_colour(struct Moby *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_if_changed(struct Moby *, s32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void squad_leader_release_followers(struct Moby *);
extern f32 vec_distance_us(void *, void *);
extern s32 moby_guber_kind(struct Moby *);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, u8 *);
extern void moby_guber_give_away(struct Moby *, s32, s32);
extern void moby_guber_take_ownership_us(struct Moby *, s32);
extern s32 guber_find_unit(s32);
extern void squad_bot_plan_hop_us(struct Moby *, s32, s32);
extern void vec4_copy_discard(void *);
extern void squad_leader_number_followers(struct Moby *);
extern void squad_bot_die_effects(struct Moby *);
extern void net_msg_send_destroy_us(s32);
extern void moby_guber_destroy_us(struct Moby *);
extern u8 *explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void squad_leader_send_release_us(struct Moby *, s32);
extern u8 *target_resolve(s32, void *, s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ u8 *msg;
} SquadBotHandleMessagesDataView;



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

static inline s32 hit31_003EE9D8(struct MpHero *pl) {
    u8 *e = pl->own_camera;
    u16 hit;

    if (e != 0 && e[0x27B] != 0) {
        hit = 0;
        if ((dec_003EE9D8(&pl->state) ^ 0x31) == 0) {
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

/*
 * Handles the network messages and follow logic of one squad bot. Type 1 updates by argument: 0
 * follow this player (pVar +0x304 and +0x29C), 1 set the target (+0x308, -1 for none), 2 a hop
 * (destination +0x2D0, direction +0x370, velocity +0x380), 3 path node, 4 killed (state 0x1B), 5
 * respawn at a position, 6 release the squad, 7 aim point. Type 2 destroys the bot (state 0x1C);
 * types 4 and 5 are the ownership claim and hand-over. It then starts the hop when due, follows
 * the player's hero (or blows the bot up when the player is dead) and, in state 0xC, tests sight
 * to the target every 8th or 32nd frame, by moby address. uid is the bot's guber UID.
 */
void squad_bot_handle_messages_us(s32 uid, struct Moby *m) {
    u8 *q = m->guber;
    struct SquadVars *v = m->pvar;
    struct MsgRecord2 *msg;
    struct MpHero *pl;

    if (m->state == 0x1C) {
        msg = ((SquadBotHandleMessagesDataView *)q)->msg;
        while (msg != 0) {
            msg = net_msg_recv_free(msg, q + 0x38);
        }
        return;
    }
    msg = ((SquadBotHandleMessagesDataView *)q)->msg;
    while (msg != 0) {
        struct SquadBotHandleMessagesHdr *hdr = &msg->state;
        if (mp_network_state_us.time < hdr->unk_08) {
            msg = msg->msg;
            continue;
        }
        switch (msg->state) {
        case 1: {
            struct SquadBotHandleMessagesData *data = (struct SquadBotHandleMessagesData *)&msg->unk_18;
            switch (hdr->state) {
            case 0: {
                v->unk_304 = *(s32 *)(data);
                v->unk_29C = *(s32 *)(data);
                v->now = mp_network_state_us.time;
                squad_table_add_member(m, v->unk_304);
                pl = guber_find_player(v->unk_29C);
                if (pl != 0 && pl->net_data != 0 && v->team == -1) {
                    target_registry_add(uid, ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)pl->net_data)->unk_04)->team);
                    v->team = ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)pl->net_data)->unk_04)->team;
                }
                {
                    s32 t = -1;
                    if (pl != 0 && pl->net_data != 0) {
                        t = ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)pl->net_data)->unk_04)->team;
                    }
                    squad_bot_set_team_colour(m, t);
                }
                moby_set_state(m, 0x17, -1);
                break;
            }
            case 1: {
                s32 x;
                x = *(s32 *)(data);
                v->new_target = x;
                if (x == -1) {
                    if (v->unk_29C != 0) {
                        moby_set_state(m, 0x17, -1);
                    } else {
                        moby_set_state(m, 1, -1);
                    }
                } else {
                    if (m->state == 0x1B) {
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
                    vec_sub_ab(&d, &v->position, &tmp);
                    data = (struct SquadBotHandleMessagesData *)&data->unk_10;
                    b[0] = *(vu0_q *)&d;
                    a[0] = *(vu0_q *)&d;
                    *(vu0_q *)&v->position = *(vu0_q *)&tmp;
                    *(B_003EE9D8 *)&v->rotation = *(B_003EE9D8 *)data;
                    data = (struct SquadBotHandleMessagesData *)&data->unk_10;
                    *(B_003EE9D8 *)&v->unk_380 = *(B_003EE9D8 *)data;
                    v->now = data->unk_10;
                    if (!(squad_bot_hop_interval_us < (f32)(mp_network_state_us.time - v->now))) {
                        m->state = 0x18;
                    }
                }
                break;
            }
            case 3:
                v->unk_280 = *(s32 *)(data);
                break;
            case 4:
                moby_set_state(m, 0x1B, -1);
                moby_anim_blend_if_changed(m, 0, 0, 10);
                m->collision = 0;
                m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(m, 1);
                break;
            case 5: {
                struct MobyClass *t;
                moby_set_state(m, 0x17, -1);
                t = (u8 *)m->pclass;
                m->mode_flags &= ~0x41;
                m->mode_flags |= t->mode_flags & 0x1000;
                m->collision = t->collision;
                m->position.x = *(f32 *)(data);
                data = (struct SquadBotHandleMessagesData *)&data->unk_04;
                m->position.y = *(f32 *)(data);
                m->position.z = data->unk_04 + 1.3f;
                m->position.z = raycast_down_height_us(&m->position, 0, 0, 0.5f);
                v->now = mp_network_state_us.time;
                break;
            }
            case 6:
                squad_leader_release_followers(m);
                break;
            case 7: {
                B_003EE9D8 tmp;
                {
                    tmp = *(B_003EE9D8 *)data;
                    vec_distance_us(&v->goal, &tmp);
                    vec_distance_us(&v->goal, &m->position);
                    *(vu0_q *)&v->goal = *(vu0_q *)&tmp;
                    if (m->state == 1) {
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
            if (moby_guber_kind(m) != 0 && v->unk_33C == 0) {
                u8 *p;
                u8 *w;
                v->unk_33C = 1;
                v->unk_26C = msg->unk_18;
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                w = p + net_msg_header_us(5, uid, mp_network_state_us.time + 0x1F4, hdr->state, p);
                *(s32 *)w = v->unk_26C;
                w += 4;
                *(s32 *)p = w - p;
            }
            msg = net_msg_recv_free(msg, q + 0x38);
            break;
        case 5: {
            u8 *data;
            v->unk_33C = 1;
            data = &msg->unk_18;
            if (hdr->state != mp_network_state_us.client) {
                moby_guber_give_away(m, hdr->state, hdr->unk_08);
            } else {
                moby_guber_take_ownership_us(m, hdr->unk_08);
                v->unk_300 = 2;
                v->unk_33D = 0;
                if (guber_find_unit(squad_bot_claimed_uids_us[0]) == 0) {
                    squad_bot_claimed_uids_us[0] = uid;
                } else {
                    squad_bot_claimed_uids_us[1] = uid;
                }
            }
            v->unk_26C = *(s32 *)(data);
            msg = net_msg_recv_free(msg, q + 0x38);
            break;
        }
        default:
            msg = net_msg_recv_free(msg, q + 0x38);
            break;
        }
    }
    if (m->state == 0x18 && D_L40_00246F14_003EE9D8 < (f32)(net_time_us[0] - v->now)) {
        if (v->unk_254 != 0) {
            m->state = 0x19;
        } else {
            m->state = 0x17;
        }
        {
            f32 z = m->position.z;
            m->position = v->position;
            m->position.z = z;
        }
        m->rotation = v->rotation;
        *(vu0_q *)&v->unk_110 = *(vu0_q *)&v->unk_380;
        if (D_L40_00246F84 == 1) {
            {
                vu0_v4 tmp;
                {
                    tmp = v->position;
                    vec4_copy_discard(&tmp);
                }
            }
            {
                vu0_v4 tmp;
                {
                    tmp = v->rotation;
                    vec4_copy_discard(&tmp);
                }
            }
        }
        v->unk_12C = frame_counter_l40_us - 1;
    }
    if (v->unk_304 != 0) {
        if (m->state == 0x17 || m->state == 0x19) {
            s32 now = net_time_us[0];
            if (squad_bot_hop_interval_us < (f32)(now - v->now)) {
                v->now = now;
                m->state = 0x18;
                squad_bot_plan_hop_us(m, uid, moby_guber_kind(m));
                return;
            }
        }
        pl = guber_find_player(v->unk_29C);
        if (pl != 0 && (dec_003EE9D8(&pl->state_type[0]) ^ 0x14) != 0 && (u8)hit31_003EE9D8(pl) == 0 && (u8)alive_003EE9D8(pl)) {
            v->position2 = pl->body_moby->position;
            v->rotation_z = pl->body_moby->rotation.z;
            if (v->unk_254 == 1) {
                if (m->state == 0x17) {
                    moby_set_state(m, 0x19, -1);
                }
            } else if (m->state == 0x19) {
                moby_set_state(m, 0x17, -1);
            }
            if (v->unk_264 == 0x539) {
                squad_leader_number_followers(m);
            }
        } else if (pl != 0 && ((dec_003EE9D8(&pl->state_type[0]) ^ 0x14) == 0 || (u8)hit31_003EE9D8(pl) != 0) && m->state != 0x1C) {
            struct Moby *o;
            squad_bot_die_effects(m);
            net_msg_send_destroy_us(uid);
            moby_guber_destroy_us(m);
            o = explosion_spawn_us(&m->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x1010000, 0,
                                  0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (o != 0) {
                o->parent = m;
            }
            moby_set_state(m, 0x25, -1);
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_mp(m, 1);
            return;
        }
        squad_leader_send_release_us(m, uid);
    }
    if (m->state != 0xC || v->new_target == 0) {
        return;
    }
    if (((u32)v->unk_29C >> 28) == mp_network_state_us.client) {
        guber_find_player(v->unk_29C);
    }
    if (v->new_target == -1) {
        if (v->unk_304 != 0) {
            moby_set_state(m, 0x17, -1);
        } else {
            moby_set_state(m, 1, -1);
        }
    }
    v->moby = target_resolve(v->new_target, &v->unk_220, -1, 1);
    if ((u8 *)(void *)v->moby == 0) {
        v->target_valid = 0;
        return;
    }
    {
        vu0_v4 b;
        vu0_v4 a;
        {
            vu0_v4 *pb;
            b = v->unk_220;
            a = m->position;
            b.z += 0.1f;
            a.z += 0.5f;
            pb = &b;
            if (v->target_valid == 1) {
                vu0_v4 *pa;
                if ((frame_counter_l40_us & 0x1F) != (((s32)m >> 8) & 0x1F)) {
                    return;
                }
                pa = &a;
                if (vec_distance_us(pa, pb) < 50.0f) {
                    if (coll_line_us(pa, pb, 0, m, 0) == 0 ||
                        (coll_hit_moby_l40_us[0] != 0 && coll_hit_moby_l40_us[0] == (u8 *)(void *)v->moby)) {
                        v->target_valid = 1;
                    } else {
                        v->target_valid = 0;
                    }
                } else {
                    v->target_valid = 0;
                }
            } else {
                vu0_v4 *pa;
                if ((frame_counter_l40_us & 7) != (((s32)m >> 8) & 7)) {
                    return;
                }
                pa = &a;
                if (vec_distance_us(pa, pb) < 50.0f) {
                    if (coll_line_us(pa, pb, 0, m, 0) == 0 ||
                        (coll_hit_moby_l40_us[0] != 0 && coll_hit_moby_l40_us[0] == (u8 *)(void *)v->moby)) {
                        v->target_valid = 1;
                    } else {
                        v->target_valid = 0;
                    }
                } else {
                    v->target_valid = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L40_003EE9D8 */
