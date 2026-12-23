#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/ball_bot_spawner_handle_messages.h"

/* declared by functions of L40_003D88A8.c, which this file was cut from */
extern s32 ranger_debris_pieces;
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 net_msg_header(s32, void *, s32, void *, void *);
extern s32 *net_msg_alloc(void);
extern void ball_bot_spawner_net_update(u8 *);
extern void ball_bot_spawner_net_think(u8 *);

/* localdecomp:start func_L40_003D8FB0 */
typedef struct N_003D8FB0 N_003D8FB0;
extern u8 mp_network_state[];
extern s32 ranger_debris_pieces;
__asm__(".extern D_L40_00242930, 16");
extern void moby_set_state(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern void moby_guber_destroy(void *);
extern s32 target_registry_remove(s32 id);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 *net_msg_recv_free(s32 *n, s32 **head);

/* ball_bot_spawner_handle_messages: Handles the network messages that have arrived for a Ball Bot spawner.
 * It walks the guber's message list (+0x38) and skips messages that are not due yet (the frame in word 2 is later than the frame counter).
 * Message type 1 sets the moby to state 2 (unless word 3 is set). Type 2 destroys the spawner: debris, a sound, moby_guber_destroy,
 * removal from the target registry and state 0x25. Each handled message is freed.
 * @param uid the spawner guber's UID, as given to the target registry.
 * @param moby the spawner moby.
 */
void ball_bot_spawner_handle_messages(s32 uid, u8 *moby) {
    u8 *guber;
    s32 *msg;
    s32 *body;

    guber = *(u8 **)(moby + 0x90);
    msg = *(s32 **)(guber + 0x38);
    while (msg != 0) {
        u8 *g = mp_network_state;
        body = msg + 2;
        if (*(s32 *)(g + 0x128) < body[2]) {
            msg = (s32 *)msg[0x21];
            continue;
        }
        switch (body[0]) {
        case 1:
            if (body[3] != 0) {
                continue;
            }
            moby_set_state(moby, 2, -1);
            break;
        case 2:
            func_L01_00451FE0(moby, 0xF, (u8 *)&ranger_debris_pieces, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            moby_play_sound_mp(2, 0, moby);
            moby_guber_destroy(moby);
            target_registry_remove(uid);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 0x25, -1);
            return;
        }
        msg = net_msg_recv_free(msg, (s32 **)(guber + 0x38));
    }
}
/* localdecomp:end func_L40_003D8FB0 */

/* localdecomp:start func_L40_003D9160 */
typedef struct { u8 pad[0x88]; s32 a[1]; } TeamCodeTable;
extern void *team_code_table[];
extern u8 mp_network_state[];
extern s32 func_L40_0053E1A8(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *guber_find(s32);
extern void moby_point_position(void *, s32, void *);
extern s32 ball_bot_net_send_create(void *, s32, s32, s32);
extern s32 *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);
extern s32 guber_find_unit(s32);

/* Think callback of the Ball Bot spawner (class 0x19F6). State 1 looks for a target
   (target_find, skipping players in the vehicle class 0x107E) and, when it has one, asks for a
   Ball Bot (`ball_bot_net_send_create`) and sends a type-1 message; state 2 counts the frames until the
   next try (5/6 of the delay in pvar +0x1CC). */
void ball_bot_spawner_net_think(u8 *moby) {
    u8 *pvar;
    s32 guber_uid;
    s32 target_id;
    u8 *bot;
    u8 *target_hero;
    u8 *vehicle;
    s32 *msg;
    s32 bot_uid;
    f32 buf[4] __attribute__((aligned(16)));

    pvar = *(u8 **)(moby + 0x68);
    guber_uid = **(s32 **)(moby + 0x90);
    switch (*(s32 *)(pvar + 0x1B4)) {
    case 0:
        *(s32 *)(pvar + 0x1B4) = 1;
        break;
    case 1:
        bot = *(u8 **)(pvar + 0x1A8);
        target_id = -1;
        if (bot == 0 || bot[0x31] == 0 || *(s16 *)(*(u8 **)(bot + 0x1C) + 0xAA) != 0x109A) {
            target_id = -1;
            if (++*(s32 *)(pvar + 0x1D4) >= 9) {
                target_id = func_L40_0053E1A8(moby, ((TeamCodeTable *)team_code_table[0])->a[*(s32 *)(pvar + 0x1A0)], 0,
                                       *(f32 *)(pvar + 0x1C8), -1.0f, 10.0f, 0);
                if (target_id == -1) {
                    return;
                }
                target_hero = guber_find(target_id);
                if (target_hero != 0 && (target_hero[3] & 0xF) == 0 && (vehicle = *(u8 **)(target_hero + 0x2528)) != 0 &&
                    *(s16 *)(*(u8 **)(vehicle + 0x2D0) + 0xAA) == 0x107E) {
                    target_id = -1;
                }
                if (target_id == -1) {
                    return;
                }
                *(s32 *)(pvar + 0x1D4) = 0;
            }
        }
        if (target_id != -1) {
            moby_point_position(moby, 0, buf);
            bot_uid = ball_bot_net_send_create(buf, *(s32 *)(pvar + 0x1A0), *(s32 *)(pvar + 0x1D0), -1);
            *(s32 *)(pvar + 0x1B8) = 0;
            *(s32 *)(pvar + 0x1B4) = 2;
            *(s32 *)(pvar + 0x1AC) = bot_uid;
            msg = net_msg_alloc();
            if (msg != 0) {
                *msg = net_msg_header(1, (void *)guber_uid, *(s32 *)(mp_network_state + 0x128) + 500, 0, msg);
            }
        }
        break;
    case 2:
        if ((*(s32 *)(pvar + 0x1CC) * 5 + 2) / 6 < ++*(s32 *)(pvar + 0x1B8)) {
            *(s32 *)(pvar + 0x1B4) = 1;
            *(s32 *)(pvar + 0x1A8) = guber_find_unit(*(s32 *)(pvar + 0x1AC));
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9160 */

/* localdecomp:start func_L40_003D9370 */
typedef int u128_003D9370 __attribute__((mode(TI)));
typedef struct { u8 pad[0x88]; s32 a[1]; } S_003D9370;
typedef union {
    u128_003D9370 q;
    f32 f[4];
} BallBotSpawnerPosVec;
extern void *team_code_table[];
extern u8 mp_game_cameras[];
extern s32 target_registry_add(s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 unit_take_hit_mp(void *, void *, s32);
extern s32 moby_guber_kind(void *);
extern void net_msg_send_destroy(s32);
extern void ball_bot_spawner_handle_messages(s32 a0, u8 *a1);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* One frame of a Ball Bot spawner, called by ball_bot_spawner_net_update. In state 0 it adds the
   spawner to the target registry (with the team of its slot), fills its target variables (health
   from pvar +0x1C4) and starts state 1. Then it takes hits (`unit_take_hit_mp`); when it died
   (result 4 or health at 0) and still has its guber, it sends the destroy message. It then
   handles queued messages. */
void ball_bot_spawner_tick(u8 *moby, u8 *pvar, s32 uid) {
    BallBotSpawnerPosVec pos;
    s32 hit_result;

    if (moby[0x20] == 0) {
        target_registry_add(uid, ((S_003D9370 *)team_code_table[0])->a[*(s32 *)(pvar + 0x1A0)]);
        *(u16 *)(pvar + 0x118) &= 0xFFFC;
        pvar[0xF0] = 3;
        pvar[0xF1] = 3;
        pvar[0x128] = 0xFF;
        pvar[0xF2] = 3;
        *(f32 *)(pvar + 0x13C) = 0.0005f;
        *(f32 *)(pvar + 0x138) = 0.0001f;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x1C4);
        pvar[0x3E] = 1;
        *(s32 *)(pvar + 0x1A8) = 0;
        pos.q = *(u128_003D9370 *)(moby + 0x10);
        pos.f[2] += 1.0f;
        *(f32 *)(moby + 0x18) = raycast_down_height_front(&pos, 0, 0, 0.5f);
        moby_set_state(moby, 1, -1);
    }
    hit_result = unit_take_hit_mp(moby, pvar + 0xE0, 0);
    if (((hit_result == 4 || *(f32 *)(pvar + 0x30) <= 0.0f) && moby_guber_kind(moby) != 0) || *(f32 *)(pvar + 0x30) < 0.0f) {
        net_msg_send_destroy(uid);
    }
    ball_bot_spawner_handle_messages(uid, moby);
    if (moby[0x31] != 0 && vec_distance_squared(mp_game_cameras, moby + 0x10) < 256.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 0xF;
    }
}
/* localdecomp:end func_L40_003D9370 */

/* localdecomp:start func_L40_003D9530 */
typedef struct { u8 pad[0x88]; s32 a[1]; } S_003D9530;
extern void *team_code_table[];
extern void ball_bot_spawner_tick(u8 *, u8 *, s32);
extern void moby_guber_destroy(void *);
extern void net_msg_send_destroy(s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);

/* Guber update of the Ball Bot spawner: copies the team, runs ball_bot_spawner_tick, shuts the
   spawner down when its target state is 2 (dead), and plays the animation of its moby state (1
   idle, 2 spawn, 3 hit). */
void ball_bot_spawner_net_update(u8 *moby) {
    u8 *pvar;
    u8 *guber;
    s32 guber_uid;

    pvar = *(u8 **)(moby + 0x68);
    guber = *(u8 **)(moby + 0x90);
    guber_uid = *(s32 *)guber;
    *(s32 *)(guber + 0x18) = ((S_003D9530 *)team_code_table[0])->a[*(s32 *)(pvar + 0x1A0)];
    ball_bot_spawner_tick(moby, pvar, guber_uid);
    if (pvar[0x3E] == 2) {
        moby_guber_destroy(moby);
        net_msg_send_destroy(guber_uid);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        moby_set_state(moby, 0x25, -1);
    }
    switch (moby[0x20]) {
    case 2:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (enemy_knockback_update(moby, pvar + 0xE0) & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9530 */
