#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_collision.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_network_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/guber.h"


typedef struct {
    u8 pad00[0x30];
    f32 health;
    u8 pad34[0x114];
    s32 unk_148;
    u8 pad14C[0x14];
    u8 hit_block[0xC0];
    vu0_v4 target_position;
    u8 *target_moby;
    s16 has_target;
    u8 pad236[0x1A];
    s32 unk_250;
    u8 pad254[2];
    u8 unk_256[2];
    s32 unk_258;
    u8 pad25C[4];
    vu0_v4 waypoint;
    vu0_v4 goal;
    vu0_v4 unk_280;
    u8 pad290[0x14];
    s32 unk_2A4;
    u8 pad2A8[4];
    s32 team_code;
    u8 pad2B0[8];
    s32 team_index;
    f32 bob_phase;
    vu0_v4 home_pos;
    f32 bob_height;
    f32 grow_step;
    f32 full_scale;
    s32 chase_frames;
} BallBotVars;

/* localdecomp:start func_L40_003EBB98 */
typedef struct {
    s32 unk_00;
    u8 pad4[24];
    s32 f28;
    u8 pad32[17];
    u8 f49;
    u8 pad50[18];
} GuberUnit;
extern GuberUnit unit_table[];
/*
 * Searches the 50-entry unit table (`unit_table`, struct GuberUnit) for an active entry (+0x31 is
 * 1) attached to the moby.
 * @param moby a moby address
 * @return the unit's UID, or -1.
 */
s32 guber_unit_uid_of_moby(s32 moby) {
    s32 i;
    for (i = 0; i < 50; i++) {
        if (unit_table[i].f49 == 1 && unit_table[i].f28 == moby) {
            return unit_table[i].unk_00;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_003EBB98 */

/* localdecomp:start func_L40_003EBBE0 */
typedef struct {
    f32 x, y, z, w;
    s32 team;
    s32 team_code;
    s32 index;
} BallBotCreateMsg;
extern u8 *moby_array[] __attribute__((section(".sdata")));
extern s32 net_time[];
extern s32 guber_unit_uid_of_moby(s32 id);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, struct MsgRecord *msg);
extern s32 net_next_object_id(s32 n);

/*
 * Asks every console to create a Ball Bot (class 0x109A): returns the existing UID when the moby
 * slot index already has a unit, else builds a create message (UID from net_next_object_id(2), 500
 * ticks ahead) with the position, two team words and the slot index. The class's create callback
 * reads them back.
 * @param position where it appears
 * @param team the team word (pVar +0x2B8)
 * @param index moby slot
 * @param team_code the second team word (pVar +0x2AC)
 * @return the UID, -2 when no message buffer is free.
 */
s32 ball_bot_net_send_create(vu0_v4 *position, s32 team, s32 index, s32 team_code) {
    vu0_v4 position_copy = *position;
    s32 existing_uid;
    struct MsgRecord *msg;
    s32 uid;
    s32 header_size;
    BallBotCreateMsg *body;

    existing_uid = guber_unit_uid_of_moby((s32)(moby_array[0] + (index << 8)));
    if (existing_uid != -1) {
        return existing_uid;
    }
    msg = net_msg_alloc();
    if (msg == 0) {
        return -2;
    }
    uid = net_next_object_id(2);
    header_size = net_msg_header(0, uid, net_time[0] + 500, 0x109A, msg);
    body = (BallBotCreateMsg *)((u8 *)msg + header_size);
    body->x = position_copy.x;
    body->y = position_copy.y;
    body->z = position_copy.z;
    body->w = position_copy.w;
    body->team = team;
    body->team_code = team_code;
    body->index = index;
    msg->msg = header_size + 0x1C;
    return uid;
}
/* localdecomp:end func_L40_003EBBE0 */

/* localdecomp:start func_L40_003EBCD8 */
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;

extern struct TeamCodeTable *team_code_table[];
extern s32 net_msg_from_console(struct BallBotNetCreateMsg *msg);
extern struct Moby *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void fill_words(void *, s32, s32);
extern void moby_update_bounds(struct Moby *m);
extern void unit_spawn_hit_linked_player(struct Moby *m, s32 cls);
extern void unit_hit_linked_moby(struct Moby *m, s32 cls);

/*
 * The Ball Bot class's (0x109A) network create callback: attaches the moby (moby_guber_attach,
 * slot index from the message), clears its pVar (0x2E0 bytes), takes the position, team and the
 * second team word from the message, points the pVar's table entries at their blocks, sets health
 * 1 and range 35, colours it by team (the +0xBE bits) and calls the shared set-up
 * (`unit_spawn_hit_linked_player`, unit_hit_linked_moby).
 * @return the moby, or 0.
 */
struct Moby *ball_bot_net_create(s32 unused0, s32 unused1, struct BallBotNetCreateMsg *create_msg) {
    s32 *header = (s32 *)create_msg->header;
    f32 *msg_pos = &create_msg->position_x;
    struct Moby *moby;
    struct BallBotNetVars *pvars;
    s32 team;
    s32 *local_player_count;

    moby = moby_guber_attach(0x109A, header[1], create_msg->unk_04, net_msg_from_console(create_msg), create_msg->moby);
    if (moby != 0) {
        struct MobyClass *moby_class = moby->pclass;
        moby->mode_flags |= 0x20;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
        fill_words(moby->pvar, 0, 0x2E0);
        moby->update_dist = 0x7F;
        moby->draw_dist = 0x7F;
        pvars = moby->pvar;
        moby->position.x = create_msg->position_x;
        moby->position.y = msg_pos[1];
        moby->position.z = msg_pos[2];
        moby->position.w = msg_pos[3];
        team = create_msg->team;
        pvars->team_2B8 = team;
        pvars->team_2AC = create_msg->team_2AC;
        pvars->unk_1C = &pvars->unk_3F[49];
        pvars->unk_0C = &pvars->unk_220;
        pvars->unk_00 = &pvars->unk_20[16];
        pvars->unk_10 = &pvars->unk_AC[180];
        pvars->unk_244 = 35.0f;
        pvars->unk_24C = 32.0f;
        pvars->unk_A8 |= 0x100;
        pvars->unk_3E = 1;
        pvars->unk_240 = -1;
        pvars->unk_248 = -1;
        if (team != -1) {
            pvars->team_2AC = team_code_table[0]->tbl[team];
        }
        local_player_count = mp_local_player_count;
        if (*local_player_count >= 2) {
            moby->lod_dist = 1;
        }
        if (pvars->team_2AC == 0) {
            moby->pending_flags = (moby->pending_flags | 0x10) & 0xF7;
        } else if (pvars->team_2AC == 1) {
            moby->pending_flags = (moby->pending_flags | 0x8) & 0xEF;
        } else {
            moby->pending_flags &= 0xE7;
        }
        unit_spawn_hit_linked_player(moby, 0x109A);
        unit_hit_linked_moby(moby, 0x109A);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003EBCD8 */

/* localdecomp:start func_L40_003EBEA0 */
extern s32 target_resolve(s32 uid, void *pos, s32 a2, s32 a3);
extern f32 vec_distance_xy(void *, void *);
extern s32 target_find(struct Moby *obj, s32 a1, s32 a2, s32 a3, f32 a4, f32 a5, f32 a6);
extern u8 *guber_find(s32 id);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ u8 *unk_2D0;
} BallBotNetThinkTargetPlayerUnk2528;


/*
 * The Ball Bot's network think (one console in eight each frame, by the moby's slot): keeps its
 * current target (pVar +0x2B0) while it is within 3.5 x its range and, in state 1 after 250
 * frames, drops it; otherwise finds a new one (target_find), ignores a player riding a class
 * 0x107E vehicle, and when the target changed queues a type-1 message with the UID.
 * @param moby the Ball Bot.
 */
void ball_bot_net_think(struct Moby *moby) {
    u8 *guber_unused;
    struct BallBotNetVars *pvars;
    s32 uid;
    s32 target_uid;
    s32 keep_target;
    f32 r;
    s32 a1;
    struct BallBotNetThinkTargetPlayer *target_player;
    struct MsgRecord *msg;
    vu0_v4 target_pos;

    if (moby == 0) {
        return;
    }
    uid = *(s32 *)moby->guber;
    pvars = moby->pvar;
    if ((*(s32 *)0x24112C & 8) != (((s32)moby >> 8) & 8)) {
        return;
    }
    target_uid = -1;
    keep_target = 0;
    if (pvars->target_uid != -1) {
        if (target_resolve(pvars->target_uid, &target_pos, -1, 0) != 0) {
            if (vec_distance_xy(&moby->position, &target_pos) < pvars->unk_244 * 3.5f) {
                target_uid = pvars->target_uid;
                keep_target = 1;
            }
            if (moby->state == 1 && moby->state_time >= 0xFB) {
                keep_target = 0;
            }
        }
        if (keep_target != 0) {
            goto have;
        }
    }
    target_uid = target_find(moby, pvars->team_2AC, 0, 0, pvars->unk_244 * 3.0f, -1.0f, 3.0f);
have:
    if (target_uid == -1) {
        return;
    }
    target_player = guber_find(target_uid);
    if (target_player != 0 && (target_player->unk_03 & 0xF) == 0 && target_player->unk_2528 != 0) {
        if (((struct Moby *)((BallBotNetThinkTargetPlayerUnk2528 *)target_player->unk_2528)->unk_2D0)->oclass == 0x107E) {
            target_uid = -1;
        }
    }
    if (target_uid == -1) {
        return;
    }
    if (pvars->target_uid == target_uid) {
        return;
    }
    msg = net_msg_alloc();
    if (msg != 0) {
        s32 n = net_msg_header(1, uid, net_time[0] + 500, target_uid, msg);
        pvars->target_uid = target_uid;
        msg->msg = n;
    }
}
/* localdecomp:end func_L40_003EBEA0 */

/* localdecomp:start func_L40_003EC050 */
extern struct MpNetworkState mp_network_state;
extern void net_msg_send_destroy(void *);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern s32 moby_guber_kind(void *);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ball_bot_explode_effects(void *);
extern void moby_guber_destroy(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern u8 *net_msg_recv_free(u8 *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ u8 *msg;
} GuberUnitUidOfMobyGuber;


/*
 * Processes the Ball Bot's queued network messages (due when the shared time reaches their time):
 * type 1 sets a new target (target_resolve, pVar +0x2B4 and +0x230), type 2 blows it up (effects,
 * destroy, hidden). Also destroys it at once when its target state (pVar +0x3E) is 2.
 * @param unit the unit's guber
 * @param moby the Ball Bot.
 */
void ball_bot_net_messages(void *unit, void *moby) {
    struct Moby *bot = moby;
    struct BallBotNetVars *pvars = bot->pvar;
    u8 *guber = bot->guber;
    struct MsgRecord2 *msg;
    struct BallBotNetHeader *header;
    s32 target_moby;
    s32 resolved;
    vu0_v4 target_pos;

    if (pvars->unk_3E == 2) {
        net_msg_send_destroy(unit);
        moby_guber_destroy(bot);
        moby_set_state(bot, 0x25, -1);
        bot->collision = 0;
        bot->mode_flags = (bot->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop_mp(bot, 1);
        return;
    }
    for (msg = ((GuberUnitUidOfMobyGuber *)guber)->msg; msg != 0; ) {
        header = (struct BallBotNetHeader *)&msg->state;
        if (mp_network_state.time < header->unk_08) {
            msg = msg->msg;
            continue;
        }
        switch (header->state) {
        case 1:
            target_moby = target_resolve(header->uid, &target_pos, -1, 0);
            if (target_moby != 0) {
                class_sound_play_mp(3, 0, bot, 0x109A);
                pvars->target_moby = target_moby;
                pvars->uid = header->uid;
            }
            break;
        case 2:
            if (moby_guber_kind(bot) == 0) {
                explosion_spawn(&bot->position, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                  0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            ball_bot_explode_effects(bot);
        moby_guber_destroy(bot);
        moby_set_state(bot, 0x25, -1);
        bot->collision = 0;
        bot->mode_flags = (bot->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop_mp(bot, 1);
            return;
        }
        msg = net_msg_recv_free(msg, guber + 0x38);
    }
    if (pvars->uid != 0) {
        pvars->unk_234 = 0;
        resolved = target_resolve(pvars->uid, &pvars->unk_220, pvars->team_2AC, 0);
        pvars->target_moby = resolved;
        if (resolved != 0 && vec_distance_xy(&bot->position, &pvars->unk_220) <= pvars->unk_244 + 5.0f &&
            vec_distance_xy(&bot->position, &pvars->unk_2C0) < pvars->unk_244 * 3.0f) {
            pvars->unk_234 = 1;
        }
    }
}
/* localdecomp:end func_L40_003EC050 */

/* localdecomp:start func_L40_003EC320 */
extern u8 ranger_debris_pieces;
__asm__(".extern D_L40_00242930, 16");
extern f32 ball_bot_vehicle_hit_dist_sq;
__asm__(".extern D_L40_00246D30, 4");
extern s32 ball_bot_chase_time_limit;
__asm__(".extern D_L40_00246D34, 4");

extern s32 ball_bot_update_prelude(void *, struct Moby *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void crate_debris_spawn(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void ball_bot_pick_waypoint(void *);
extern void ball_bot_check_goal_line(void *);
extern s32 walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern void ball_bot_tick_timers();
extern void autoaim_table_remove(void *);
extern void timer_tick_short(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ s32 moby;
} GuberUnitUidOfMobyExplosion;


#define SPAWN_3303B8(p) ((u8 *(*)(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, \
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))func_L01_003303B8)( \
    p, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f, \
    0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0)

/*
 * The Ball Bot's guber update (the class's update callback): takes its team colour, runs
 * ball_bot_update_prelude, then its AI state (moby +0x95): 4 rises, 0 waits (goes to chase on a
 * target in range), 1 and 2 walk and hit, 3 chases the target with waypoints
 * (ball_bot_pick_waypoint) and explodes when it is close, has run for its time limit or has hit a
 * vehicle (classes 0x107C / 0x107E); a dead one explodes. It also destroys itself outside the
 * 2..1021 map box and calls ball_bot_tick_timers every frame.
 * @param moby the Ball Bot.
 */
void ball_bot_net_update(struct Moby *moby) {
    struct BallBotVars *pvars;
    s32 *guber;
    s32 bot_uid;
    s32 knockback;
    u8 *target_point;
    s32 state;
    s32 team;
    GuberUnitUidOfMobyExplosion *explosion;
    f32 f;
    vu0_v4 target_pos;
    vu0_v4 bot_pos;

    if (moby == 0) {
        return;
    }
    pvars = moby->pvar;
    guber = moby->guber;
    bot_uid = *guber;
    if (pvars->team_index != -1) {
        pvars->team_code = team_code_table[0]->tbl[pvars->team_index];
        guber[6] = pvars->team_code;
    }
    team = pvars->team_code;
    if ((u32)team >= 2) {
        team = 0;
    }
    moby->armor_tint = ((moby->armor_tint | 0x80) & 0x8F) | (team << 4);
    if (ball_bot_update_prelude((void *)bot_uid, moby) != 0) {
        goto range;
    }
    if ((u8)(moby->state + 3) < 2) {
        goto range;
    }
    switch (moby->behavior) {
    case 4:
        moby->scale = moby->scale + pvars->grow_step;
        if (pvars->full_scale <= moby->scale) {
            moby_set_state(moby, 1, 0);
            *(vu0_v4 *)&pvars->home_pos = moby->position;
        }
        moby->position.z = moby->position.z + 0.030000001f;
        break;
    case 0:
        if (pvars->has_target == 1) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 3, 2);
            goto sw2;
        }
        if (pvars->unk_258 != 0 && ((s32 (*)(void *))timer_tick_short)(&pvars->unk_254[2]) != 0) {
            moby_set_state(moby, 2, 1);
            pvars->unk_258 = 0;
            if (pvars->unk_250 < 250) {
                pvars->unk_250 = (rand_int_mp(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->has_target == 1) {
            moby_set_state(moby, 3, 2);
            goto sw2;
        }
        if (pvars->unk_250 == 0) {
            moby_set_state(moby, 1, 0);
        }
        goto sw2;
    case 2:
        break;
    case 3:
        knockback = enemy_knockback_update(moby, pvars->hit_block);
        if (pvars->health <= 0.0f && moby_guber_kind(moby) != 0) {
            ball_bot_explode_effects(moby);
            /* BUG: both branches do the same. */
            if (moby_guber_kind(moby) != 0) {
                explosion = SPAWN_3303B8(&moby->position);
            } else {
                explosion = SPAWN_3303B8(&moby->position);
            }
            if (explosion != 0) {
                explosion->moby = (s32)moby;
            }
            moby_guber_destroy(moby);
            moby_set_state(moby, 0x25, -1);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            return;
        }
        if ((knockback & 2) != 0) {
            if (pvars->has_target == 1) {
                moby_set_state(moby, 3, 2);
                goto sw2;
            }
            moby_set_state(moby, 2, 1);
            pvars->unk_250 = (rand_int_mp(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    }
sw2:
    state = moby->state;
    switch (state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            f = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
            pvars->bob_height = moby->position.z - f - 0.5f;
        }
        pvars->bob_phase = angle_add(pvars->bob_phase, 0.008726646f);
        moby->position.z = pvars->home_pos.z + pvars->bob_height * fast_sin(pvars->bob_phase);
        goto post;
    case 2:
        goto post;
    case 3:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.018000001f, 0.38000003f, 0.010053097f, 0.25132743f);
            *(vu0_v4 *)&pvars->goal = *(vu0_v4 *)&pvars->target_position;
            *(vu0_v4 *)&pvars->waypoint = *(vu0_v4 *)&pvars->target_position;
            *(vu0_v4 *)&pvars->goal2 = *(vu0_v4 *)&pvars->target_position;
            ball_bot_pick_waypoint(moby);
        }
        ball_bot_check_goal_line(moby);
        target_point = (u8 *)&pvars->target_position;
        target_pos = *(vu0_v4 *)target_point;
        if (vec_distance_xy(&pvars->goal2, &target_pos) > 1.0f) {
            *(vu0_v4 *)&pvars->waypoint = *(vu0_v4 *)&pvars->target_position;
            *(vu0_v4 *)&pvars->goal2 = *(vu0_v4 *)&pvars->target_position;
            ball_bot_pick_waypoint(moby);
            pvars->unk_2A4 = 0;
        }
        *(vu0_v4 *)&pvars->goal = *(vu0_v4 *)&pvars->target_position;
        if (pvars->unk_2A4 >= 5) {
            *(vu0_v4 *)&pvars->waypoint = *(vu0_v4 *)&pvars->target_position;
            *(vu0_v4 *)&pvars->goal2 = *(vu0_v4 *)&pvars->target_position;
            ball_bot_pick_waypoint(moby);
            pvars->unk_2A4 = 0;
        }
        walker_step_facing_point(moby, &pvars->waypoint);
        pvars->chase_frames = pvars->chase_frames + 1;
        if (moby_guber_kind(moby) != 0) {
            f = vec_distance_xy(&moby->position, target_point);
            if (f <= 1.4f || pvars->home_pos.z + 6.0f <= moby->position.z || (ball_bot_chase_time_limit * 5 + 2) / 6 < pvars->chase_frames || pvars->unk_148 == 0) {
                explosion = SPAWN_3303B8(&moby->position);
                if (explosion != 0) {
                    explosion->moby = (s32)moby;
                }
                class_sound_play_mp(4, 0, moby, 0x109A);
                crate_debris_spawn(moby, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                moby_guber_destroy(moby);
                moby_set_state(moby, 0x25, -1);
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(moby, 1);
                return;
            } else {
                bot_pos = moby->position;
                bot_pos.z = bot_pos.z + 0.5f;
                if ((u8 *)&pvars->target_moby->bsphere == 0) {
                    goto post;
                }
                if (pvars->target_moby->oclass != 0x107C && pvars->target_moby->oclass != 0x107E) {
                    goto post;
                }
                if (!(dist2_xy(&moby->position, &pvars->target_moby->position) < ball_bot_vehicle_hit_dist_sq)) {
                    goto post;
                }
                explosion = SPAWN_3303B8(&moby->position);
                if (explosion != 0) {
                    explosion->moby = (s32)moby;
                }
                class_sound_play_mp(4, 0, moby, 0x109A);
                crate_debris_spawn(moby, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                autoaim_table_remove(moby);
                moby_guber_destroy(moby);
                moby_set_state(moby, 0x25, -1);
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(moby, 1);
                return;
            }
        } else {
            f = vec_distance_xy(&moby->position, target_point);
            if (f <= 1.1f || pvars->home_pos.z + 6.0f <= moby->position.z || ((f32)ball_bot_chase_time_limit * 1.5f * 5.0f + 2.0f) / 6.0f < (f32)pvars->chase_frames) {
                explosion = SPAWN_3303B8(&moby->position);
                if (explosion != 0) {
                    explosion->moby = (s32)moby;
                }
                class_sound_play_mp(4, 0, moby, 0x109A);
                crate_debris_spawn(moby, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                moby_guber_destroy(moby);
                net_msg_send_destroy((void *)bot_uid);
                moby_set_state(moby, 0x25, -1);
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(moby, 1);
                return;
            }
        }
        goto post;
    }
post:
    ball_bot_tick_timers(moby);
range:
    if (moby->position.x < 2.0f || 1021.0f < moby->position.x || moby->position.y < 2.0f || 1021.0f < moby->position.y ||
        moby->position.z < 2.0f || 1021.0f < moby->position.z) {
        moby_guber_destroy(moby);
        net_msg_send_destroy((void *)bot_uid);
        moby_set_state(moby, 0x25, -1);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
    }
    return;
}
/* localdecomp:end func_L40_003EC320 */

/* localdecomp:start func_L40_003ECFA0 */
extern u8 mp_game_cameras[];
extern s32 ball_bot_init_state(void *obj);
extern f32 vec_distance_squared(void *a, void *b);
extern void moby_ground_probe(void *obj);
extern u8 *damage_queue_get(void *obj, s32 a, s32 b);
extern u8 *moby_owner_guber(void *a);
extern void moby_take_hit_classify(void *obj, void *p, s32 a, s32 b, s32 c);
extern void ball_bot_net_messages(void *a, void *b);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 *unk_14;
} GuberUnitUidOfMobyAttacker;


/*
 * The Ball Bot update's common first half: state 0 sets it up (ball_bot_init_state), a near player
 * makes it probe the ground, damage is applied unless the hit comes from the same team, then the
 * network messages run.
 * @return 1 when the update must stop this frame.
 */
s32 ball_bot_update_prelude(void *unit, struct Moby *moby) {
    struct BallBotVars *pvars = moby->pvar;
    struct MobyHit *hit;
    GuberUnitUidOfMobyAttacker *attacker;
    s32 take_damage;
    if (moby->state == 0) {
        if (ball_bot_init_state(moby) != 0) {
            return 1;
        }
        pvars->home_pos = moby->position;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(mp_game_cameras, &moby->position) < 256.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0xF;
        }
    }
    take_damage = 1;
    hit = damage_queue_get(moby, 0x10000, 1);
    if (hit != 0 && hit->attacker != 0) {
        attacker = moby_owner_guber(hit->attacker);
        if (attacker != 0) {
            if ((((struct GuberVtable *) attacker->unk_14)->same_team)(attacker, pvars->team_code) != 0) {
                take_damage = 0;
                moby->hit = 0xFF;
            }
        }
    }
    if (take_damage != 0) {
        moby_take_hit_classify(moby, pvars->hit_block, 0, 0, 0);
    }
    ball_bot_net_messages(unit, moby);
    return 0;
}
/* localdecomp:end func_L40_003ECFA0 */

/* localdecomp:start func_L40_003ED0C8 */

/*
 * Sets a new Ball Bot's walker parameters (acceleration, speeds, turn rates), health (1), step
 * timers and starts state 5/4.
 * @return 0.
 */
s32 ball_bot_init_state(void * moby_arg) {
    struct Moby *moby = moby_arg;

    struct BallBot2Vars *pvars = moby->pvar;

    pvars->unk_7C = 1.0f;
    pvars->unk_190 = 0.5f;
    pvars->unk_194 = 0.5f;
    pvars->unk_1DC = -1;
    pvars->unk_74 = 0.5f;
    pvars->unk_170 = 4;
    pvars->unk_1A8 = 3;
    pvars->unk_19C = 0.15f;
    pvars->unk_1D7 = 1;
    pvars->unk_70 = 0.7f;
    pvars->unk_78 = 0.5f;
    pvars->unk_80 = 1.4835298f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.01192f;
    pvars->unk_AC = -1;
    walker_set_params(moby, 0.018000001f, 0.38000003f, 0.010053097f, 0.25132743f);
    if (pvars->unk_34 == 0) {
        pvars->unk_30 = 1.0f;
        pvars->unk_34 = 1;
    }
    pvars->unk_40 = 0.2f;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    moby_set_state(moby, 5, 4);
    pvars->unk_2D4 = moby->pclass->scale / 60.0f;
    pvars->scale = moby->pclass->scale;
    moby->scale = moby->pclass->scale / 60.0f;
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L40_003ED0C8 */

/* localdecomp:start func_L40_003ED268 */
__asm__(".extern D_L40_00242930, 16");

/*
 * Plays the Ball Bot's destruction sound (class sound 4) and throws its debris
 * (crate_debris_spawn).
 */
void ball_bot_explode_effects(void *obj) {
    class_sound_play_mp(4, 0, obj, 0x109A);
    crate_debris_spawn(obj, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
}
/* localdecomp:end func_L40_003ED268 */

/* localdecomp:start func_L40_003ED308 */

extern void timer_tick(void *);

/*
 * Counts down the two timers at pVar +0x250/+0x254 and increments the 16-bit frame counter at moby
 * +0x96 until it saturates.
 */
void ball_bot_tick_timers(struct Moby *obj) {
    u8 *vars = obj->pvar;
    timer_tick(vars + 592);
    timer_tick_short(vars + 596);
    if (obj->state_time < 0xFFFF) {
        obj->state_time++;
    }
}
/* localdecomp:end func_L40_003ED308 */
