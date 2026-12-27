#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/ball_bot_spawner_handle_messages.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

/* declared by functions of L40_003D88A8.c, which this file was cut from */
extern s32 ranger_debris_pieces;
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 net_msg_header(s32, void *, s32, void *, void *);
extern struct MsgRecord *net_msg_alloc(void);
extern void ball_bot_spawner_net_update(struct Moby *);
extern void ball_bot_spawner_net_think(struct Moby *);

/* localdecomp:start func_L40_003D8FB0 */
typedef struct N_003D8FB0 N_003D8FB0;
extern struct MpNetworkState mp_network_state[];
__asm__(".extern D_L40_00242930, 16");
extern void moby_set_state(void *, s32, s32);
extern void moby_guber_destroy(void *);
extern s32 target_registry_remove(s32 id);
extern struct MsgRecord2 *net_msg_recv_free(struct MsgRecord2 *n, s32 **head);

/*
 * Handles the network messages that have arrived for a Ball Bot spawner. It walks the guber's
 * message list and skips messages that are not due yet (the frame in word 2 is later than the
 * frame counter). Message type 1 sets the moby to state 2 (unless word 3 is set). Type 2 destroys
 * the spawner: debris, a sound, moby_guber_destroy, removal from the target registry and state
 * 0x25. Each handled message is freed.
 * @param uid the spawner guber's UID, as given to the target registry.
 * @param moby the spawner moby.
 */
void ball_bot_spawner_handle_messages(s32 uid, struct Moby *moby) {
    struct GuberRecord *guber;
    struct MsgRecord2 *msg;
    struct BallBotSpawnerBody *body;

    guber = moby->guber;
    msg = guber->msg;
    while (msg != 0) {
        struct MpNetworkState *g = mp_network_state;
        body = &msg->state;
        if (g->time < body->unk_08) {
            msg = msg->msg;
            continue;
        }
        switch (body->state) {
        case 1:
            if (body->unk_0C != 0) {
                continue;
            }
            moby_set_state(moby, 2, -1);
            break;
        case 2:
            crate_debris_spawn(moby, 0xF, &ranger_debris_pieces, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, moby);
            moby_guber_destroy(moby);
            target_registry_remove(uid);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 0x25, -1);
            return;
        }
        msg = net_msg_recv_free(msg, (s32 **)&guber->msg);
    }
}
/* localdecomp:end func_L40_003D8FB0 */

/* localdecomp:start func_L40_003D9160 */
extern void *team_code_table[];
extern s32 target_find(struct Moby *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *guber_find(s32);
extern void moby_point_position(void *, s32, void *);
extern s32 ball_bot_net_send_create(void *, s32, s32, s32);
extern s32 guber_find_unit(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ u8 *unk_2D0;
} BallBotSpawnerHandleMessagesVehicle;


/* Think callback of the Ball Bot spawner (class 0x19F6). State 1 looks for a target
   (target_find, skipping players in the vehicle class 0x107E) and, when it has one, asks for a
   Ball Bot (`ball_bot_net_send_create`) and sends a type-1 message; state 2 counts the frames until the
   next try (5/6 of the delay in pvar +0x1CC). */
void ball_bot_spawner_net_think(struct Moby *moby) {
    struct BallBotSpawnerNetVars *pvar;
    s32 guber_uid;
    s32 target_id;
    struct BallBotSpawnerNetThinkBot *bot;
    struct BallBotSpawnerNetThinkTargetHero *target_hero;
    BallBotSpawnerHandleMessagesVehicle *vehicle;
    struct MsgRecord *msg;
    s32 bot_uid;
    f32 buf[4] __attribute__((aligned(16)));

    pvar = moby->pvar;
    guber_uid = *(s32 *)moby->guber;
    switch (pvar->state) {
    case 0:
        pvar->state = 1;
        break;
    case 1:
        bot = pvar->bot;
        target_id = -1;
        if (bot == 0 || bot->unk_31 == 0 || ((struct Moby *)bot->unk_1C)->oclass != 0x109A) {
            target_id = -1;
            if (++pvar->counter2 >= 9) {
                target_id = target_find(moby, ((BallBotSpawnerNetThinkTeamCodeTable *)team_code_table[0])->a[pvar->team], 0,
                                       pvar->current_target, -1.0f, 10.0f, 0);
                if (target_id == -1) {
                    return;
                }
                target_hero = guber_find(target_id);
                if (target_hero != 0 && (target_hero->unk_03 & 0xF) == 0 && (vehicle = target_hero->unk_2528) != 0 &&
                    ((struct Moby *)vehicle->unk_2D0)->oclass == 0x107E) {
                    target_id = -1;
                }
                if (target_id == -1) {
                    return;
                }
                pvar->counter2 = 0;
            }
        }
        if (target_id != -1) {
            moby_point_position(moby, 0, buf);
            bot_uid = ball_bot_net_send_create(buf, pvar->team, pvar->unk_1D0, -1);
            pvar->counter = 0;
            pvar->state = 2;
            pvar->bot_uid = bot_uid;
            msg = net_msg_alloc();
            if (msg != 0) {
                msg->msg = net_msg_header(1, (void *)guber_uid, mp_network_state->time + 500, 0, msg);
            }
        }
        break;
    case 2:
        if ((pvar->saved_spawn_delay * 5 + 2) / 6 < ++pvar->counter) {
            pvar->state = 1;
            pvar->bot = guber_find_unit(pvar->bot_uid);
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9160 */

/* localdecomp:start func_L40_003D9370 */
typedef union {
    vu0_q q;
    f32 f[4];
} BallBotSpawnerPosVec;
extern u8 mp_game_cameras[];
extern s32 target_registry_add(s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 unit_take_hit_mp(void *, void *, s32);
extern s32 moby_guber_kind(void *);
extern void net_msg_send_destroy(s32);
extern void ball_bot_spawner_handle_messages(s32 a0, struct Moby *a1);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* One frame of a Ball Bot spawner, called by ball_bot_spawner_net_update. In state 0 it adds the
   spawner to the target registry (with the team of its slot), fills its target variables (health
   from pvar +0x1C4) and starts state 1. Then it takes hits (`unit_take_hit_mp`); when it died
   (result 4 or health at 0) and still has its guber, it sends the destroy message. It then
   handles queued messages. */
void ball_bot_spawner_tick(struct Moby *moby, struct BallBotSpawnerNetVars *pvar, s32 uid) {
    BallBotSpawnerPosVec pos;
    s32 hit_result;

    if (moby->state == 0) {
        target_registry_add(uid, ((BallBotSpawnerNetThinkTeamCodeTable *)team_code_table[0])->a[pvar->team]);
        pvar->reaction.flags &= 0xFFFC;
        pvar->reaction.state = 3;
        pvar->reaction.light_hit_sequence = 3;
        pvar->reaction.behavior = 0xFF;
        pvar->reaction.heavy_hit_sequence = 3;
        pvar->reaction.heavy_hit_share = 0.0005f;
        pvar->reaction.light_hit_share = 0.0001f;
        pvar->saved_health = pvar->saved_health3;
        pvar->unk_3E = 1;
        pvar->bot = 0;
        pos.q = *(vu0_q *)&moby->position;
        pos.f[2] += 1.0f;
        moby->position.z = raycast_down_height_front(&pos, 0, 0, 0.5f);
        moby_set_state(moby, 1, -1);
    }
    hit_result = unit_take_hit_mp(moby, &pvar->reaction, 0);
    if (((hit_result == 4 || pvar->saved_health <= 0.0f) && moby_guber_kind(moby) != 0) || pvar->saved_health < 0.0f) {
        net_msg_send_destroy(uid);
    }
    ball_bot_spawner_handle_messages(uid, moby);
    if (moby->in_view != 0 && vec_distance_squared(mp_game_cameras, &moby->position) < 256.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0xF;
    }
}
/* localdecomp:end func_L40_003D9370 */

/* localdecomp:start func_L40_003D9530 */
extern void ball_bot_spawner_tick(struct Moby *, struct BallBotSpawnerNetVars *, s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);

/* Guber update of the Ball Bot spawner: copies the team, runs ball_bot_spawner_tick, shuts the
   spawner down when its target state is 2 (dead), and plays the animation of its moby state (1
   idle, 2 spawn, 3 hit). */
void ball_bot_spawner_net_update(struct Moby *moby) {
    struct BallBotSpawnerNetVars *pvar;
    struct GuberRecord *guber;
    s32 guber_uid;

    pvar = moby->pvar;
    guber = moby->guber;
    guber_uid = guber->guber_uid;
    guber->team_code = ((BallBotSpawnerNetThinkTeamCodeTable *)team_code_table[0])->a[pvar->team];
    ball_bot_spawner_tick(moby, pvar, guber_uid);
    if (pvar->unk_3E == 2) {
        moby_guber_destroy(moby);
        net_msg_send_destroy(guber_uid);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        moby_set_state(moby, 0x25, -1);
    }
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (enemy_knockback_update(moby, &pvar->reaction) & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9530 */
