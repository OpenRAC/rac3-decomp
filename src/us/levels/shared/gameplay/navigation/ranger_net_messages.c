#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `ranger_net_messages` in
 * src/levels/shared/gameplay/navigation/ranger_legs_update.c. Constants changed from PAL to
 * NTSC-U: 17 -> 20; 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.0100531 -> 0.00698132; 0.502655 ->
 * 0.418879; 0.0036 -> 0.0025; 0.12 -> 0.1; 0.0139626 -> 0.00969627; 0.698132 -> 0.581776.
 */
#include "vu0.h"
#include "structs/vector.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"
extern s32 net_time_us[];
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, u8*msg);
extern u8*net_msg_alloc(void);
extern f32 raycast_down_height_us(void *pos, s32 a1, s32 a2, f32 f);
extern s32 mp_map_id_us[] __attribute__((section(".sdata")));
extern s32 *D_L40_0028FF00[];
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 target_resolve(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
extern f32 ranger_hop_duration_us;
extern void ranger_anim_blend_both(struct Moby *a0, s32 a1, s32 a2, s32 a3);

/* localdecomp:start func_L40_0040AB18 */
#include "vu0.h"

__asm__(".extern D_L40_002473CC, 4");
__asm__(".extern D_L40_002473D0, 4");
__asm__(".extern D_L40_002473D4, 4");
__asm__(".extern D_L40_002473D8, 4");
extern f32 ranger_hop_late_limit_us;
extern f32 ranger_walk_speed_us;
extern f32 ranger_walk_acceleration_us;

extern s32 frame_counter_l40_us[] __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state_us;
extern u8 *local_hero_moby_us; /* the local hero's moby; no early .extern: ps2as expands lw into lui/lw on one register */
extern u8 *coll_hit_moby_l40_us[];
extern void ranger_die_effects(struct Moby *m);
extern void moby_guber_destroy_us();
extern void net_msg_send_destroy_us(s32 uid);
extern void walker_set_params(struct Moby *m, f32 a, f32 b, f32 c, f32 d);
extern void moby_set_state(struct Moby *m, s32 state, s32 a2);
extern u8 *func_L01_0032FE90_0040AB18(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern struct MpHero *guber_find_player(u32);
extern s32 moby_guber_kind(struct Moby *m);
extern void moby_guber_take_ownership_us(struct Moby *m, s32 a1);
extern void moby_guber_give_away(struct Moby *m, s32 a1, s32 a2);
extern u8 *net_msg_recv_free(u8 *msg, void *list);
extern f32 vec_distance_squared(void *a, void *b);
extern void vec_set_length_us(void *d, void *s, f32 k);
extern s32 coll_line_us(void *a, void *b, s32 a2, struct Moby *m, s32 a4);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ u8 *msg;
} RangerNetMessagesDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ u8 *parent;
} RangerNetMessagesData;



/* whether a message type belongs to an ownership hand-over (4 asks the owner, 5 names the new one) */
static __inline__ u8 handover_0040B1D0(s32 type) {
    return type == 4 || type == 5;
}

/* The guber's messages from the network: path, target and state (1), killed (2), and the
   ownership hand-over (4, 5); then the return of a Ranger that left the map (state 5), and in
   states 2 and 3 whether its target is in sight. */
void ranger_net_messages_us(s32 uid, struct Moby *m) {
    struct RangerVars *v = m->pvar;
    u8 *g = m->guber;
    struct RangerNetMessagesMsg *msg;
    s32 *h;
    s32 type;
    vu0_v4 a;
    vu0_v4 tg;
    vu0_v4 vel;
    vu0_v4 d;

    if (v->damage.life_state == 2) {
        ranger_die_effects(m);
        net_msg_send_destroy_us(uid);
        moby_guber_destroy_us(m);
        return;
    }
    msg = (struct RangerNetMessagesMsg *)((RangerNetMessagesDataView *)g)->msg;
    while (msg != 0) {
        h = (s32 *)&msg->type;
        if (mp_network_state_us.time < h[2]) {
            msg = msg->msg;
            continue;
        }
        type = msg->type;
        switch (type) {
        case 1:
            switch (h[3]) {
            case 3:
                v->unk_340 = msg->uid;
                v->unk_290 = msg->uid;
                ranger_anim_blend_both(m, 9, 0, 0x14);
                walker_set_params(m, ranger_walk_acceleration_us * 0.000277777785f, ranger_walk_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
                if (m->next == 0 && m != local_hero_moby_us && msg->unk_1C != -1 && v->map_path_index != -1) {
                    f32 z = m->position.z;
                    f32 dz = 1.0f;

                    m->position = ((vu0_v4 *)D_L40_0028FF00[v->map_path_index])[msg->unk_1C + 1];
                    if (mp_map_id_us[0] == 0x2C || mp_map_id_us[0] == 0x36 || mp_map_id_us[0] == 0x28 || mp_map_id_us[0] == 0x32) {
                        dz = 8.0f;
                    }
                    m->position.z = z + dz;
                    m->position.z = raycast_down_height_us(&m->position, 0, 0, 0.5f);
                }
                break;
            case 0:
                walker_set_params(m, 0.00249999994f, 0.100000009f, (DEG_TO_RAD(2000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2000.0f) * NTSC_FRAME_TIME);
                v->uid = msg->uid;
                moby_set_state(m, 2, -1);
                if (v->uid == -1) {
                    walker_set_params(m, ranger_walk_acceleration_us * 0.000277777785f, ranger_walk_speed_us * NTSC_FRAME_TIME, (DEG_TO_RAD(2000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2000.0f) * NTSC_FRAME_TIME);
                    moby_set_state(m, 1, -1);
                }
                break;
            case 1: {
                s32 t;

                *(Vec4f *)&a = *(Vec4f *)&msg->unk_0C[12];
                vec_sub_ab(&d, &v->position, &a);
                vel = d;
                tg = d;
                v->position = a;
                *(Vec4f *)&v->rotation = *(Vec4f *)&msg->unk_20[8];
                *(Vec4f *)&v->unk_380 = *(Vec4f *)&msg->unk_20[24];
                t = msg->hop_frame;
                v->hop_frame = t;
                if (ranger_hop_late_limit_us < (f32)(mp_network_state_us.time - t)) {
                } else {
                    m->state = 5;
                }
                break;
            }
            case 2:
                v->unk_290 = msg->uid;
                v->unk_340 = msg->uid;
                break;
            }
            msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, g + 0x38);
            continue;
        case 2: {
            RangerNetMessagesData *fx;
            struct MpHero *q;

            ranger_die_effects(m);
            moby_guber_destroy_us(m);
            fx = func_L01_0032FE90_0040AB18(&m->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                   0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (fx != 0) {
                fx->parent = m;
            }
            if ((u32)v->player_uid >> 28 == mp_network_state_us.client) {
                q = (struct MpHero *)guber_find_player(v->player_uid);
                if (q != 0) {
                    q->pickup_instant = 0;
                }
            }
            return;
        }
        case 4:
            if (moby_guber_kind(m) && v->unk_2D0 == 0) {
                u8 *out;
                u8 *p;

                v->unk_2D0 = handover_0040B1D0(type);
                v->unk_378 = msg->uid;
                out = net_msg_alloc();
                if (out == 0) {
                    return;
                }
                p = out + net_msg_header_us(5, uid, mp_network_state_us.time + 500, h[3], out);
                *(s32 *)p = v->unk_378;
                p += 4;
                *(s32 *)out = p - out;
            }
            msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, g + 0x38);
            continue;
        case 5:
            v->unk_2D0 = handover_0040B1D0(type);
            if (h[3] != mp_network_state_us.client) {
                moby_guber_give_away(m, h[3], h[2]);
            } else {
                moby_guber_take_ownership_us(m, h[2]);
            }
            msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, g + 0x38);
            continue;
        }
        msg = (struct RangerNetMessagesMsg *)net_msg_recv_free((u8 *)msg, g + 0x38);
    }
    if (m->state == 5 && (f32)(net_time_us[0] - v->hop_frame) > ranger_hop_duration_us) {
        moby_set_state(m, 6, -1);
        m->position = v->position;
        m->rotation = v->rotation;
        v->unk_110 = v->unk_380;
        v->unk_12C = frame_counter_l40_us[0] - 1;
    }
    if ((u32)(m->state - 2) < 2) {
        struct MpHero *q;
        s32 ok;

        if (v->uid == 0) {
            return;
        }
        if ((u32)v->player_uid >> 28 == mp_network_state_us.client) {
            struct MpHero *hero = guber_find_player(v->player_uid);

            if (hero != 0) {
                hero->pickup_instant = 0;
            }
        }
        if (v->uid == -1) {
            moby_set_state(m, 1, -1);
        }
        v->in_sight = 0;
        v->moby = target_resolve(v->uid, &v->target_pos, -1, 1);
        if (v->moby == 0) {
            return;
        }
        ok = 1;
        a = m->position;
        a.z += 1.0f;
        tg = v->target_pos;
        tg.z += 0.699999988f;
        q = (struct MpHero *)guber_find_player(v->uid);
        if (q != 0 && q->magnet_mode != 0) {
            vel = q->body_moby->matrix[2];
            vec_set_length_us(&vel, &vel, 0.699999988f);
            tg.z -= 0.699999988f;
            vec_add_ab(&tg, &tg, &vel);
        }
        if (vec_distance_squared(&a, &tg) < v->unk_2C0 * 4.0f * v->unk_2C0) {
            ((struct Moby *)v->torso)->collision = 0;
            if (coll_line_us(&a, &tg, 0x10, m, 0) != 0) {
                if (coll_hit_moby_l40_us[0] == 0 || coll_hit_moby_l40_us[0] != (u8 *)v->moby) {
                    ok = 0;
                }
            }
            ((struct Moby *)v->torso)->collision = ((struct MobyClass *)((struct Moby *)v->torso)->pclass)->collision;
        } else {
            ok = 0;
        }
        if (ok == 1) {
            v->in_sight = ok;
        }
    }
}
/* localdecomp:end func_L40_0040AB18 */
