#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mp_core_records.h"
#include "structs/globals_network.h"
#include "structs/hero_types.h"


typedef struct {
    u8 b[16];
} B_003EEE80;

/* localdecomp:start func_L40_003EEC40 */
#include "vu0.h"


__asm__(".extern D_L40_00246DFC, 4");
__asm__(".extern D_L40_00246D38, 4");
extern f32 squad_bot_arrive_distance;
extern f32 squad_bot_far_player_distance;
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 moby_move_and_collide(void *, void *, s32, f32, f32, f32);

/*
 * Moves a squad bot one frame towards its destination at pVar +0x2E0. The velocity is pulled
 * towards the destination, damped, and pushed away from the followed player when closer than 1.1.
 * When the move is blocked for 0x12 frames in a row (counter) the bot snaps to the destination. A
 * squad leader (pVar +0x264 = 0x539) just takes the position in leader_pos.
 */
void squad_bot_steer_to(struct Moby *moby, u8 *leader_pos) {
    struct SquadBotSteerVars *pvars = moby->pvar;
    vu0_v4 delta;
    f32 len;
    f32 player_distance;
    f32 arrive_scale;
    vu0_v4 *delta_ptr;

    if (pvars->unk_264 == 0x539) {
        *(vu0_q *)&moby->position = *(vu0_q *)leader_pos;
        return;
    }
    delta_ptr = &delta;
    player_distance = vec_distance_xy(&moby->position, &pvars->unk_340);
    vec_sub_ab(delta_ptr, &pvars->position, &moby->position);
    len = vec_length(delta_ptr);
    arrive_scale = 0.020000001f;
    if (len < squad_bot_arrive_distance * arrive_scale) {
        return;
    }
    vec_scale(&delta, &delta, 0.048f);
    vec_sub_ab(&delta, &delta, &pvars->movement);
    if (squad_bot_far_player_distance < player_distance) {
        vec_scale(&delta, &delta, 0.1872f);
    } else {
        vec_scale(&delta, &delta, 0.36f);
    }
    delta.z = delta.z * 0.88f;
    vec_add_ab(&pvars->movement, &pvars->movement, &delta);
    if (moby_move_and_collide(moby, &pvars->movement, 0, 0.7f, 0.4f, 0.0f) != 0) {
        if (10.0f < len) {
            pvars->counter += 1;
            if (pvars->counter >= 0x12) {
                moby->position = pvars->position;
                pvars->counter = 0;
            }
        }
    } else {
        pvars->counter = 0;
    }
    len = 1.1f;
    if (player_distance < len) {
        f32 delta = len - player_distance;
        f32 away_angle = fast_atan2(pvars->unk_340.x - moby->position.x,
                              pvars->unk_340.y - moby->position.y);
        pvars->movement.x -= delta * fast_cos(away_angle) * 0.14400001f;
        delta *= fast_sin(away_angle);
        delta *= 0.14400001f;
        pvars->movement.y -= delta;
    }
}
/* localdecomp:end func_L40_003EEC40 */

/* localdecomp:start func_L40_003EEE80 */
#include "vu0.h"


extern struct MpNetworkState mp_network_state;
extern s32 net_time[];
__asm__(".extern D_L40_00246D90, 4");
extern f32 squad_bot_hop_interval;
__asm__(".extern D_L40_00246D94, 4");
extern f32 squad_bot_hop_duration;
__asm__(".extern D_L40_00246E04, 4");
extern s32 D_L40_00246E04;
extern s32 frame_counter;
extern s32 squad_bot_claimed_uids[2];
extern u8 *coll_hit_moby[];
extern u8 scramble_table[];

extern u8 *net_msg_recv_free(u8 *, void *);
extern void squad_table_add_member(struct Moby *, s32);
extern u8 *guber_find_player(s32);
extern s32 target_registry_add(s32, s32);
extern void squad_bot_set_team_colour(struct Moby *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_if_changed(struct Moby *, s32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void squad_leader_release_followers(struct Moby *);
extern f32 vec_distance(void *, void *);
extern s32 moby_guber_kind(struct Moby *);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, u8 *);
extern void moby_guber_give_away(struct Moby *, s32, s32);
extern void moby_guber_take_ownership(struct Moby *, s32);
extern s32 guber_find_unit(s32);
extern void squad_bot_plan_hop(struct Moby *, s32, s32);
extern void vec4_copy_discard(void *);
extern void squad_leader_number_followers(struct Moby *);
extern void squad_bot_die_effects(struct Moby *);
extern void net_msg_send_destroy(s32);
extern void moby_guber_destroy(struct Moby *);
extern u8 *explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void squad_leader_send_release(struct Moby *, s32);
extern u8 *target_resolve(s32, void *, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ u8 *msg;
} SquadBotSteerToGuber;

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ u8 *moby;
} SquadBotSteerToExplosion;


/* Decodes a value the game keeps scrambled in the player struct: the byte at q selects 8 bytes
   of the table `scramble_table`, which are XORed with the address to give the second word. Returns
   0 when the byte is 0. */
static inline u32 dec_3EEE80(u8 *scrambled) {
    u32 value;
    u32 key;

    if (*scrambled == 0) {
        value = 0;
    } else {
        HeroValueDecodeBuffer buf;
        u8 *out;
        u32 first_word;
        s32 shift;
        s32 table_base;
        s32 j;

        key = *scrambled;
        shift = ((u32)scrambled - key) & 7;
        table_base = key + 1;
        out = buf.b;
        for (j = 0; j < 40; j += 5) {
            *out++ = scramble_table[table_base + ((shift + j) & 7) * 255];
        }
        first_word = buf.w[0] ^ (u32)scrambled;
        value = buf.w[1] ^ first_word;
        buf.w[0] = first_word;
        buf.w[1] = value;
    }
    return value;
}

/*
 * Returns 1 when the block at player +0x2530 has its +0x27B flag set and the scrambled byte
 * decodes to 0x31, else 0.
 */
static inline s32 hit31_3EEE80(struct MpHero *player) {
    u8 *block = player->own_camera;
    u16 hit;

    if (block != 0 && block[0x27B] != 0) {
        hit = 0;
        if ((dec_3EEE80(&player->state) ^ 0x31) == 0) {
            hit++;
        }
    } else {
        hit = 0;
    }
    return hit;
}

/* Decodes the scrambled float at player +0x2476 and returns whether it is above zero, probably
   whether the player still has health. */
static inline s32 alive_3EEE80(u8 *player) {
    u8 *scrambled = player + 0x2476;
    f32 health;
    f32 zero;

    zero = 0.0f;
    if (*scrambled == 0) {
        health = zero;
    } else {
        HeroValueDecodeBuffer buf;
        u8 *out;
        u32 first_word;
        u32 key;
        s32 shift;
        s32 table_base;
        s32 j;

        key = *scrambled;
        shift = ((u32)scrambled - key) & 7;
        table_base = key + 1;
        out = buf.b;
        for (j = 0; j < 40; j += 5) {
            *out++ = scramble_table[table_base + ((shift + j) & 7) * 255];
        }
        first_word = buf.w[0] ^ (u32)scrambled;
        buf.w[0] = first_word;
        buf.w[1] = buf.w[1] ^ first_word;
        health = *(f32 *)&buf.w[1];
    }
    {
        s32 ok = health > zero;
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
void squad_bot_handle_messages(s32 uid, struct Moby *moby) {
    u8 *guber = moby->guber;
    struct SquadVars *pvars = moby->pvar;
    struct MsgRecord2 *msg;
    struct MpHero *player;

    if (moby->state == 0x1C) {
        msg = ((SquadBotSteerToGuber *)guber)->msg;
        while (msg != 0) {
            msg = net_msg_recv_free(msg, guber + 0x38);
        }
        return;
    }
    msg = ((SquadBotSteerToGuber *)guber)->msg;
    while (msg != 0) {
        struct SquadBotHandleMessagesHdr *hdr = &msg->state;
        if (mp_network_state.time < hdr->unk_08) {
            msg = msg->msg;
            continue;
        }
        switch (msg->state) {
        case 1: {
            struct SquadBotHandleMessagesData *data = (struct SquadBotHandleMessagesData *)&msg->unk_18;
            switch (hdr->state) {
            case 0: {
                pvars->unk_304 = data->target;
                pvars->unk_29C = data->target;
                pvars->now = mp_network_state.time;
                squad_table_add_member(moby, pvars->unk_304);
                player = guber_find_player(pvars->unk_29C);
                if (player != 0 && player->net_data != 0 && pvars->team == -1) {
                    target_registry_add(uid, ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)player->net_data)->unk_04)->team);
                    pvars->team = ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)player->net_data)->unk_04)->team;
                }
                {
                    s32 t = -1;
                    if (player != 0 && player->net_data != 0) {
                        t = ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)player->net_data)->unk_04)->team;
                    }
                    squad_bot_set_team_colour(moby, t);
                }
                moby_set_state(moby, 0x17, -1);
                break;
            }
            case 1: {
                s32 new_target;
                new_target = data->target;
                pvars->new_target = new_target;
                if (new_target == -1) {
                    if (pvars->unk_29C != 0) {
                        moby_set_state(moby, 0x17, -1);
                    } else {
                        moby_set_state(moby, 1, -1);
                    }
                } else {
                    if (moby->state == 0x1B) {
                        break;
                    }
                    moby_set_state(moby, 0xC, -1);
                }
                break;
            }
            case 2: {
                B_003EEE80 tmp;
                vu0_q a[1];
                vu0_q b[1];
                vu0_v4 d;
                {
                    tmp = *(B_003EEE80 *)data;
                    vec_sub_ab(&d, &pvars->position, &tmp);
                    data = (struct SquadBotHandleMessagesData *)&data->unk_10;
                    b[0] = *(vu0_q *)&d;
                    a[0] = *(vu0_q *)&d;
                    *(vu0_q *)&pvars->position = *(vu0_q *)&tmp;
                    *(B_003EEE80 *)&pvars->rotation = *(B_003EEE80 *)data;
                    data = (struct SquadBotHandleMessagesData *)&data->unk_10;
                    *(B_003EEE80 *)&pvars->unk_380 = *(B_003EEE80 *)data;
                    pvars->now = data->unk_10;
                    if (!(squad_bot_hop_interval < (f32)(mp_network_state.time - pvars->now))) {
                        moby->state = 0x18;
                    }
                }
                break;
            }
            case 3:
                pvars->unk_280 = data->target;
                break;
            case 4:
                moby_set_state(moby, 0x1B, -1);
                moby_anim_blend_if_changed(moby, 0, 0, 8);
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop_mp(moby, 1);
                break;
            case 5: {
                struct MobyClass *t;
                moby_set_state(moby, 0x17, -1);
                t = moby->pclass;
                moby->mode_flags &= ~0x41;
                moby->mode_flags |= t->mode_flags & 0x1000;
                moby->collision = t->collision;
                moby->position.x = *(f32 *)&data->target;
                data = (struct SquadBotHandleMessagesData *)&data->unk_04;
                moby->position.y = *(f32 *)&data->target;
                moby->position.z = data->unk_04 + 1.3f;
                moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
                pvars->now = mp_network_state.time;
                break;
            }
            case 6:
                squad_leader_release_followers(moby);
                break;
            case 7: {
                B_003EEE80 tmp;
                {
                    tmp = *(B_003EEE80 *)data;
                    vec_distance(&pvars->goal, &tmp);
                    vec_distance(&pvars->goal, &moby->position);
                    *(vu0_q *)&pvars->goal = *(vu0_q *)&tmp;
                    if (moby->state == 1) {
                        moby_set_state(moby, 3, -1);
                    }
                }
                break;
            }
            }
            msg = net_msg_recv_free(msg, guber + 0x38);
            break;
        }
        case 2:
            moby_set_state(moby, 0x1C, -1);
            net_msg_recv_free(msg, guber + 0x38);
            return;
        case 4:
            if (moby_guber_kind(moby) != 0 && pvars->unk_33C == 0) {
                u8 *reply;
                u8 *reply_cursor;
                pvars->unk_33C = 1;
                pvars->unk_26C = msg->unk_18;
                reply = net_msg_alloc();
                if (reply == 0) {
                    return;
                }
                reply_cursor = reply + net_msg_header(5, uid, mp_network_state.time + 0x1F4, hdr->state, reply);
                *(s32 *)reply_cursor = pvars->unk_26C;
                reply_cursor += 4;
                *(s32 *)reply = reply_cursor - reply;
            }
            msg = net_msg_recv_free(msg, guber + 0x38);
            break;
        case 5: {
            struct SquadBotHandleMessagesData *data;
            pvars->unk_33C = 1;
            data = (struct SquadBotHandleMessagesData *)&msg->unk_18;
            if (hdr->state != mp_network_state.client) {
                moby_guber_give_away(moby, hdr->state, hdr->unk_08);
            } else {
                moby_guber_take_ownership(moby, hdr->unk_08);
                pvars->unk_300 = 2;
                pvars->unk_33D = 0;
                if (guber_find_unit(squad_bot_claimed_uids[0]) == 0) {
                    squad_bot_claimed_uids[0] = uid;
                } else {
                    squad_bot_claimed_uids[1] = uid;
                }
            }
            pvars->unk_26C = data->target;
            msg = net_msg_recv_free(msg, guber + 0x38);
            break;
        }
        default:
            msg = net_msg_recv_free(msg, guber + 0x38);
            break;
        }
    }
    if (moby->state == 0x18 && squad_bot_hop_duration < (f32)(net_time[0] - pvars->now)) {
        if (pvars->unk_254 != 0) {
            moby->state = 0x19;
        } else {
            moby->state = 0x17;
        }
        {
            f32 z = moby->position.z;
            moby->position = pvars->position;
            moby->position.z = z;
        }
        moby->rotation = pvars->rotation;
        *(vu0_q *)&pvars->unk_110 = *(vu0_q *)&pvars->unk_380;
        if (D_L40_00246E04 == 1) {
            {
                vu0_v4 tmp;
                {
                    tmp = pvars->position;
                    vec4_copy_discard(&tmp);
                }
            }
            {
                vu0_v4 tmp;
                {
                    tmp = pvars->rotation;
                    vec4_copy_discard(&tmp);
                }
            }
        }
        pvars->unk_12C = frame_counter - 1;
    }
    if (pvars->unk_304 != 0) {
        if (moby->state == 0x17 || moby->state == 0x19) {
            s32 now = net_time[0];
            if (squad_bot_hop_interval < (f32)(now - pvars->now)) {
                pvars->now = now;
                moby->state = 0x18;
                squad_bot_plan_hop(moby, uid, moby_guber_kind(moby));
                return;
            }
        }
        player = guber_find_player(pvars->unk_29C);
        if (player != 0 && (dec_3EEE80(&player->state_type[0]) ^ 0x14) != 0 && (u8)hit31_3EEE80(player) == 0 && (u8)alive_3EEE80(player)) {
            pvars->position2 = player->body_moby->position;
            pvars->rotation_z = player->body_moby->rotation.z;
            if (pvars->unk_254 == 1) {
                if (moby->state == 0x17) {
                    moby_set_state(moby, 0x19, -1);
                }
            } else if (moby->state == 0x19) {
                moby_set_state(moby, 0x17, -1);
            }
            if (pvars->unk_264 == 0x539) {
                squad_leader_number_followers(moby);
            }
        } else if (player != 0 && ((dec_3EEE80(&player->state_type[0]) ^ 0x14) == 0 || (u8)hit31_3EEE80(player) != 0) && moby->state != 0x1C) {
            SquadBotSteerToExplosion *explosion;
            squad_bot_die_effects(moby);
            net_msg_send_destroy(uid);
            moby_guber_destroy(moby);
            explosion = explosion_spawn(&moby->position, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x1010000, 0,
                                  0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (explosion != 0) {
                explosion->moby = moby;
            }
            moby_set_state(moby, 0x25, -1);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_mp(moby, 1);
            return;
        }
        squad_leader_send_release(moby, uid);
    }
    if (moby->state != 0xC || pvars->new_target == 0) {
        return;
    }
    if (((u32)pvars->unk_29C >> 28) == mp_network_state.client) {
        guber_find_player(pvars->unk_29C);
    }
    if (pvars->new_target == -1) {
        if (pvars->unk_304 != 0) {
            moby_set_state(moby, 0x17, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
    }
    pvars->moby = target_resolve(pvars->new_target, &pvars->unk_220, -1, 1);
    if (pvars->moby == 0) {
        pvars->unk_234 = 0;
        return;
    }
    {
        vu0_v4 b;
        vu0_v4 a;
        {
            vu0_v4 *target_ptr;
            b = pvars->unk_220;
            a = moby->position;
            b.z += 0.1f;
            a.z += 0.5f;
            target_ptr = &b;
            if (pvars->unk_234 == 1) {
                vu0_v4 *eye_ptr;
                if ((frame_counter & 0x1F) != (((s32)moby >> 8) & 0x1F)) {
                    return;
                }
                eye_ptr = &a;
                if (vec_distance(eye_ptr, target_ptr) < 50.0f) {
                    if (coll_line(eye_ptr, target_ptr, 0, moby, 0) == 0 ||
                        (coll_hit_moby[0] != 0 && coll_hit_moby[0] == pvars->moby)) {
                        pvars->unk_234 = 1;
                    } else {
                        pvars->unk_234 = 0;
                    }
                } else {
                    pvars->unk_234 = 0;
                }
            } else {
                vu0_v4 *eye_ptr;
                if ((frame_counter & 7) != (((s32)moby >> 8) & 7)) {
                    return;
                }
                eye_ptr = &a;
                if (vec_distance(eye_ptr, target_ptr) < 50.0f) {
                    if (coll_line(eye_ptr, target_ptr, 0, moby, 0) == 0 ||
                        (coll_hit_moby[0] != 0 && coll_hit_moby[0] == pvars->moby)) {
                        pvars->unk_234 = 1;
                    } else {
                        pvars->unk_234 = 0;
                    }
                } else {
                    pvars->unk_234 = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L40_003EEE80 */

/* localdecomp:start func_L40_003EFC00 */
#include "vu0.h"
__asm__(".extern D_L40_00246D94, 4");
extern void vec_scale(void *d, void *s, f32 k);
extern void walker_follow_goal(struct Moby *m, void *p, f32 yaw);

/* Sets a hopping squad bot's per-frame velocity to the flat vector to its destination divided by
   the frames left in the hop (timed from pVar +0x2B4), and turns it towards the destination. */
void squad_bot_hop_velocity(struct Moby *moby) {
    struct SquadBotHopVelocityVars *pvars = moby->pvar;
    vu0_v4 to_dest;
    s32 frames_left;
    f32 speed;
    f32 yaw;
    f32 step;

    vec_sub_ba(&to_dest, &pvars->goal, &moby->position);
    frames_left = pvars->unk_2B4 + (s32)squad_bot_hop_duration - net_time[0];
    frames_left = (s32)(frames_left * 0.06f);
    to_dest.z = 0.0f;
    if (frames_left <= 0) {
        frames_left = 0;
    }
    frames_left += 1;
    step = 1.0f / frames_left;
    vec_scale(&pvars->unk_110, &to_dest, step);
    speed = vec_length(&pvars->unk_110);
    if (speed == 0.0f) {
        pvars->timer -= 1;
    } else {
        yaw = fast_atan2(pvars->goal.x - moby->position.x, pvars->goal.y - moby->position.y);
        /* BUG: both branches do the same. */
        if (frames_left != 1) {
            walker_follow_goal(moby, &pvars->goal, yaw);
        } else {
            walker_follow_goal(moby, &pvars->goal, yaw);
        }
        pvars->timer -= 1;
    }
}
/* localdecomp:end func_L40_003EFC00 */
