#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct { f32 x, y, z, w; } V4_003EBCD8;
typedef struct { u8 pad[0x88]; s32 arr[1]; } BallBotTeamCodes;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003EBEA0;

typedef struct {
    u8 pad00[0x30];
    f32 health;
    u8 pad34[0x114];
    s32 w148;
    u8 pad14C[0x14];
    u8 hit_block[0xC0];
    V_003EBEA0 target_position;
    u8 *target_moby;
    s16 has_target;
    u8 pad236[0x1A];
    s32 w250;
    u8 pad254[2];
    u8 b256[2];
    s32 w258;
    u8 pad25C[4];
    V_003EBEA0 waypoint;
    V_003EBEA0 goal;
    V_003EBEA0 v280;
    u8 pad290[0x14];
    s32 w2A4;
    u8 pad2A8[4];
    s32 team_code;
    u8 pad2B0[8];
    s32 team_index;
    f32 bob_phase;
    V_003EBEA0 home_pos;
    f32 bob_height;
    f32 grow_step;
    f32 full_scale;
    s32 chase_frames;
} BallBotVars;

/* localdecomp:start func_L40_003EBB98 */
typedef struct {
    s32 f0;
    u8 pad4[24];
    s32 f28;
    u8 pad32[17];
    u8 f49;
    u8 pad50[18];
} GuberUnit;
extern GuberUnit unit_table[];
/* guber_unit_uid_of_moby: searches the 50-entry unit table (`unit_table`, struct GuberUnit) for an active entry (+0x31 is 1) attached to the moby (+0x1C).
 * @param moby a moby address
 * @return the unit's UID, or -1 */
s32 guber_unit_uid_of_moby(s32 moby) {
    s32 i;
    for (i = 0; i < 50; i++) {
        if (unit_table[i].f49 == 1 && unit_table[i].f28 == moby) {
            return unit_table[i].f0;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_003EBB98 */

/* localdecomp:start func_L40_003EBBE0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003EBBE0;
typedef struct {
    f32 x, y, z, w;
    s32 team;
    s32 team_code;
    s32 index;
} BallBotCreateMsg;
extern u8 *moby_array[] __attribute__((section(".sdata")));
extern s32 net_time[];
extern s32 guber_unit_uid_of_moby(s32 id);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 net_next_object_id(s32 n);

/* ball_bot_net_send_create: asks every console to create a Ball Bot (class 0x109A): returns the existing UID when the moby slot index already has a unit, else builds a create message
 * (UID from net_next_object_id(2), 500 ticks ahead) with the position, two team words and the slot index. The class's create callback reads them back.
 * @param position where it appears
 * @param team the team word (pVar +0x2B8)
 * @param index moby slot
 * @param team_code the second team word (pVar +0x2AC)
 * @return the UID, -2 when no message buffer is free */
s32 ball_bot_net_send_create(V_003EBBE0 *position, s32 team, s32 index, s32 team_code) {
    V_003EBBE0 position_copy = *position;
    s32 existing_uid;
    u8 *msg;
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
    body = (BallBotCreateMsg *)(msg + header_size);
    body->x = position_copy.x;
    body->y = position_copy.y;
    body->z = position_copy.z;
    body->w = position_copy.w;
    body->team = team;
    body->team_code = team_code;
    body->index = index;
    *(s32 *)msg = header_size + 0x1C;
    return uid;
}
/* localdecomp:end func_L40_003EBBE0 */

/* localdecomp:start func_L40_003EBCD8 */
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;

extern BallBotTeamCodes *team_code_table[];
extern s32 net_msg_from_console(u8 *msg);
extern u8 *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void fill_words(void *, s32, s32);
extern void moby_update_bounds(u8 *m);
extern void unit_spawn_hit_linked_player(u8 *m, s32 cls);
extern void unit_hit_linked_moby(u8 *m, s32 cls);

/* ball_bot_net_create: the Ball Bot class's (0x109A) network create callback: attaches the moby (moby_guber_attach, slot index from the message), clears its pVar (0x2E0 bytes), takes the position (+0x18), team (+0x28) and the second team word (+0x2C) from the message,
 * points the pVar's table entries at their blocks, sets health 1 and range 35, colours it by team (the +0xBE bits) and calls the shared set-up (`unit_spawn_hit_linked_player`, unit_hit_linked_moby).
 * @return the moby, or 0 */
u8 *ball_bot_net_create(s32 unused0, s32 unused1, u8 *create_msg) {
    s32 *header = (s32 *)(create_msg + 8);
    f32 *msg_pos = (f32 *)(create_msg + 0x18);
    u8 *moby;
    u8 *pvars;
    s32 team;
    s32 *local_player_count;

    moby = moby_guber_attach(0x109A, header[1], *(s32 *)(create_msg + 4), net_msg_from_console(create_msg), *(s32 *)(create_msg + 0x30));
    if (moby != 0) {
        u8 *moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) |= 0x20;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        fill_words(*(u8 **)(moby + 0x68), 0, 0x2E0);
        *(u8 *)(moby + 0x30) = 0x7F;
        *(u16 *)(moby + 0x32) = 0x7F;
        pvars = *(u8 **)(moby + 0x68);
        *(f32 *)(moby + 0x10) = *(f32 *)(create_msg + 0x18);
        *(f32 *)(moby + 0x14) = msg_pos[1];
        *(f32 *)(moby + 0x18) = msg_pos[2];
        *(f32 *)(moby + 0x1C) = msg_pos[3];
        team = *(s32 *)(create_msg + 0x28);
        *(s32 *)(pvars + 0x2B8) = team;
        *(s32 *)(pvars + 0x2AC) = *(s32 *)(create_msg + 0x2C);
        *(u8 **)(pvars + 0x1C) = pvars + 0x70;
        *(u8 **)(pvars + 0xC) = pvars + 0x220;
        *(u8 **)(pvars + 0x0) = pvars + 0x30;
        *(u8 **)(pvars + 0x10) = pvars + 0x160;
        *(f32 *)(pvars + 0x244) = 35.0f;
        *(f32 *)(pvars + 0x24C) = 32.0f;
        *(s32 *)(pvars + 0xA8) |= 0x100;
        *(u8 *)(pvars + 0x3E) = 1;
        *(s32 *)(pvars + 0x240) = -1;
        *(s32 *)(pvars + 0x248) = -1;
        if (team != -1) {
            *(s32 *)(pvars + 0x2AC) = team_code_table[0]->arr[team];
        }
        local_player_count = mp_local_player_count;
        if (*local_player_count >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        if (*(s32 *)(pvars + 0x2AC) == 0) {
            *(u8 *)(moby + 0xBE) = (*(u8 *)(moby + 0xBE) | 0x10) & 0xF7;
        } else if (*(s32 *)(pvars + 0x2AC) == 1) {
            *(u8 *)(moby + 0xBE) = (*(u8 *)(moby + 0xBE) | 0x8) & 0xEF;
        } else {
            *(u8 *)(moby + 0xBE) &= 0xE7;
        }
        unit_spawn_hit_linked_player(moby, 0x109A);
        unit_hit_linked_moby(moby, 0x109A);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003EBCD8 */

/* localdecomp:start func_L40_003EBEA0 */
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 net_time[];
extern s32 func_L40_0053E760(s32 uid, void *pos, s32 a2, s32 a3);
extern f32 vec_distance_xy(void *, void *);
extern s32 func_L40_0053E1A8(u8 *obj, s32 a1, s32 a2, s32 a3, f32 a4, f32 a5, f32 a6);
extern u8 *guber_find(s32 id);


/* ball_bot_net_think: the Ball Bot's network think (one console in eight each frame, by the moby's slot): keeps its current target (pVar +0x2B0) while it is within 3.5 x its range (+0x244) and, in state 1 after 250 frames, drops it;
 * otherwise finds a new one (target_find), ignores a player riding a class 0x107E vehicle, and when the target changed queues a type-1 message with the UID.
 * @param moby the Ball Bot */
void ball_bot_net_think(u8 *moby) {
    u8 *guber_unused;
    u8 *pvars;
    s32 uid;
    s32 target_uid;
    s32 keep_target;
    f32 r;
    s32 a1;
    u8 *target_player;
    u8 *msg;
    V_003EBEA0 target_pos;

    if (moby == 0) {
        return;
    }
    uid = **(s32 **)(moby + 0x90);
    pvars = *(u8 **)(moby + 0x68);
    if ((*(s32 *)0x24112C & 8) != (((s32)moby >> 8) & 8)) {
        return;
    }
    target_uid = -1;
    keep_target = 0;
    if (*(s32 *)(pvars + 0x2B0) != -1) {
        if (func_L40_0053E760(*(s32 *)(pvars + 0x2B0), &target_pos, -1, 0) != 0) {
            if (vec_distance_xy(moby + 0x10, &target_pos) < *(f32 *)(pvars + 0x244) * 3.5f) {
                target_uid = *(s32 *)(pvars + 0x2B0);
                keep_target = 1;
            }
            if (moby[0x20] == 1 && *(u16 *)(moby + 0x96) >= 0xFB) {
                keep_target = 0;
            }
        }
        if (keep_target != 0) {
            goto have;
        }
    }
    target_uid = func_L40_0053E1A8(moby, *(s32 *)(pvars + 0x2AC), 0, 0, *(f32 *)(pvars + 0x244) * 3.0f, -1.0f, 3.0f);
have:
    if (target_uid == -1) {
        return;
    }
    target_player = guber_find(target_uid);
    if (target_player != 0 && (target_player[3] & 0xF) == 0 && *(u8 **)(target_player + 0x2528) != 0) {
        if (*(s16 *)(*(u8 **)(*(u8 **)(target_player + 0x2528) + 0x2D0) + 0xAA) == 0x107E) {
            target_uid = -1;
        }
    }
    if (target_uid == -1) {
        return;
    }
    if (*(s32 *)(pvars + 0x2B0) == target_uid) {
        return;
    }
    msg = net_msg_alloc();
    if (msg != 0) {
        s32 n = net_msg_header(1, uid, net_time[0] + 500, target_uid, msg);
        *(s32 *)(pvars + 0x2B0) = target_uid;
        *(s32 *)msg = n;
    }
}
/* localdecomp:end func_L40_003EBEA0 */

/* localdecomp:start func_L40_003EC050 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003EC050;
typedef struct { u8 pad[0x128]; s32 time; } BallBotNetClock;
extern BallBotNetClock mp_network_state;
extern void net_msg_send_destroy(void *);
extern s32 func_L40_0053E760(s32 uid, void *pos, s32 a2, s32 a3);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern s32 moby_guber_kind(void *);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ball_bot_explode_effects(void *);
extern void moby_guber_destroy(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern u8 *net_msg_recv_free(u8 *, void *);
extern f32 vec_distance_xy(void *, void *);

/* ball_bot_net_messages: processes the Ball Bot's queued network messages (due when the shared time reaches their time): type 1 sets a new target (target_resolve, pVar +0x2B4 and +0x230),
 * type 2 blows it up (effects, destroy, hidden). Also destroys it at once when its target state (pVar +0x3E) is 2.
 * @param unit the unit's guber
 * @param moby the Ball Bot */
void ball_bot_net_messages(void *unit, void *moby) {
    u8 *bot = moby;
    u8 *pvars = *(u8 **)(bot + 0x68);
    u8 *guber = *(u8 **)(bot + 0x90);
    u8 *msg;
    s32 *header;
    s32 target_moby;
    s32 resolved;
    V_003EC050 target_pos;

    if (pvars[0x3E] == 2) {
        net_msg_send_destroy(unit);
        moby_guber_destroy(bot);
        moby_set_state(bot, 0x25, -1);
        *(s32 *)(bot + 0x98) = 0;
        *(u16 *)(bot + 0x34) = (*(u16 *)(bot + 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop_mp(bot, 1);
        return;
    }
    for (msg = *(u8 **)(guber + 0x38); msg != 0; ) {
        header = (s32 *)(msg + 8);
        if (mp_network_state.time < header[2]) {
            msg = *(u8 **)(msg + 0x84);
            continue;
        }
        switch (header[0]) {
        case 1:
            target_moby = func_L40_0053E760(header[3], &target_pos, -1, 0);
            if (target_moby != 0) {
                class_sound_play_mp(3, 0, bot, 0x109A);
                *(s32 *)(pvars + 0x230) = target_moby;
                *(s32 *)(pvars + 0x2B4) = header[3];
            }
            break;
        case 2:
            if (moby_guber_kind(bot) == 0) {
                explosion_spawn(bot + 0x10, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                  0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            ball_bot_explode_effects(bot);
        moby_guber_destroy(bot);
        moby_set_state(bot, 0x25, -1);
        *(s32 *)(bot + 0x98) = 0;
        *(u16 *)(bot + 0x34) = (*(u16 *)(bot + 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop_mp(bot, 1);
            return;
        }
        msg = net_msg_recv_free(msg, guber + 0x38);
    }
    if (*(s32 *)(pvars + 0x2B4) != 0) {
        *(s16 *)(pvars + 0x234) = 0;
        resolved = func_L40_0053E760(*(s32 *)(pvars + 0x2B4), pvars + 0x220, *(s32 *)(pvars + 0x2AC), 0);
        *(s32 *)(pvars + 0x230) = resolved;
        if (resolved != 0 && vec_distance_xy(bot + 0x10, pvars + 0x220) <= *(f32 *)(pvars + 0x244) + 5.0f &&
            vec_distance_xy(bot + 0x10, pvars + 0x2C0) < *(f32 *)(pvars + 0x244) * 3.0f) {
            *(s16 *)(pvars + 0x234) = 1;
        }
    }
}
/* localdecomp:end func_L40_003EC050 */

/* localdecomp:start func_L40_003EC320 */
/* PAL port of the NTSC-U match src/us/levels/func_L40_003EBEC8.c; PAL scales its frame counts by (n * 5 + 2) / 6 */


extern u8 ranger_debris_pieces;
__asm__(".extern D_L40_00242930, 16");
extern f32 ball_bot_vehicle_hit_dist_sq;
__asm__(".extern D_L40_00246D30, 4");
extern s32 ball_bot_chase_time_limit;
__asm__(".extern D_L40_00246D34, 4");

extern s32 ball_bot_update_prelude(void *, u8 *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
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

#define SPAWN_3303B8(p) ((u8 *(*)(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, \
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))func_L01_003303B8)( \
    p, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f, \
    0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0)

/* ball_bot_net_update: the Ball Bot's guber update (the class's update callback): takes its team colour, runs ball_bot_update_prelude, then its AI state (moby +0x95): 4 rises, 0 waits (goes to chase on a target in range),
 * 1 and 2 walk and hit, 3 chases the target with waypoints (ball_bot_pick_waypoint) and explodes when it is close, has run for its time limit or has hit a vehicle (classes 0x107C / 0x107E); a dead one explodes.
 * It also destroys itself outside the 2..1021 map box and calls ball_bot_tick_timers every frame.
 * @param moby the Ball Bot */
void ball_bot_net_update(u8 *moby) {
    BallBotVars *pvars;
    s32 *guber;
    s32 bot_uid;
    s32 knockback;
    u8 *target_point;
    s32 state;
    s32 team;
    u8 *explosion;
    f32 f;
    V_003EBEA0 target_pos;
    V_003EBEA0 bot_pos;

    if (moby == 0) {
        return;
    }
    pvars = *(BallBotVars **)(moby + 0x68);
    guber = *(s32 **)(moby + 0x90);
    bot_uid = *guber;
    if (pvars->team_index != -1) {
        pvars->team_code = team_code_table[0]->arr[pvars->team_index];
        guber[6] = pvars->team_code;
    }
    team = pvars->team_code;
    if ((u32)team >= 2) {
        team = 0;
    }
    moby[0x7E] = ((moby[0x7E] | 0x80) & 0x8F) | (team << 4);
    if (ball_bot_update_prelude((void *)bot_uid, moby) != 0) {
        goto range;
    }
    if ((u8)(moby[0x20] + 3) < 2) {
        goto range;
    }
    switch (moby[0x95]) {
    case 4:
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) + pvars->grow_step;
        if (pvars->full_scale <= *(f32 *)(moby + 0x2C)) {
            moby_set_state(moby, 1, 0);
            *(V_003EBEA0 *)&pvars->home_pos = *(V_003EBEA0 *)(moby + 0x10);
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.030000001f;
        break;
    case 0:
        if (pvars->has_target == 1) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 3, 2);
            goto sw2;
        }
        if (pvars->w258 != 0 && ((s32 (*)(void *))timer_tick_short)(pvars->b256) != 0) {
            moby_set_state(moby, 2, 1);
            pvars->w258 = 0;
            if (pvars->w250 < 250) {
                pvars->w250 = (rand_int_mp(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->has_target == 1) {
            moby_set_state(moby, 3, 2);
            goto sw2;
        }
        if (pvars->w250 == 0) {
            moby_set_state(moby, 1, 0);
        }
        goto sw2;
    case 2:
        break;
    case 3:
        knockback = enemy_knockback_update(moby, pvars->hit_block);
        if (pvars->health <= 0.0f && moby_guber_kind(moby) != 0) {
            ball_bot_explode_effects(moby);
            if (moby_guber_kind(moby) != 0) {
                explosion = SPAWN_3303B8(moby + 0x10);
            } else {
                explosion = SPAWN_3303B8(moby + 0x10);
            }
            if (explosion != 0) {
                *(s32 *)(explosion + 0xB8) = (s32)moby;
            }
            moby_guber_destroy(moby);
            moby_set_state(moby, 0x25, -1);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            return;
        }
        if ((knockback & 2) != 0) {
            if (pvars->has_target == 1) {
                moby_set_state(moby, 3, 2);
                goto sw2;
            }
            moby_set_state(moby, 2, 1);
            pvars->w250 = (rand_int_mp(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    }
sw2:
    state = moby[0x20];
    switch (state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            f = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
            pvars->bob_height = *(f32 *)(moby + 0x18) - f - 0.5f;
        }
        pvars->bob_phase = angle_add(pvars->bob_phase, 0.008726646f);
        *(f32 *)(moby + 0x18) = pvars->home_pos.z + pvars->bob_height * fast_sin(pvars->bob_phase);
        goto post;
    case 2:
        goto post;
    case 3:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.018000001f, 0.38000003f, 0.010053097f, 0.25132743f);
            pvars->goal = pvars->target_position;
            pvars->waypoint = pvars->target_position;
            pvars->v280 = pvars->target_position;
            ball_bot_pick_waypoint(moby);
        }
        ball_bot_check_goal_line(moby);
        target_point = (u8 *)&pvars->target_position;
        target_pos = *(V_003EBEA0 *)target_point;
        if (vec_distance_xy(&pvars->v280, &target_pos) > 1.0f) {
            pvars->waypoint = pvars->target_position;
            pvars->v280 = pvars->target_position;
            ball_bot_pick_waypoint(moby);
            pvars->w2A4 = 0;
        }
        pvars->goal = pvars->target_position;
        if (pvars->w2A4 >= 5) {
            pvars->waypoint = pvars->target_position;
            pvars->v280 = pvars->target_position;
            ball_bot_pick_waypoint(moby);
            pvars->w2A4 = 0;
        }
        walker_step_facing_point(moby, &pvars->waypoint);
        pvars->chase_frames = pvars->chase_frames + 1;
        if (moby_guber_kind(moby) != 0) {
            f = vec_distance_xy(moby + 0x10, target_point);
            if (f <= 1.4f || pvars->home_pos.z + 6.0f <= *(f32 *)(moby + 0x18) || (ball_bot_chase_time_limit * 5 + 2) / 6 < pvars->chase_frames || pvars->w148 == 0) {
                explosion = SPAWN_3303B8(moby + 0x10);
                if (explosion != 0) {
                    *(s32 *)(explosion + 0xB8) = (s32)moby;
                }
                class_sound_play_mp(4, 0, moby, 0x109A);
                func_L01_00451FE0(moby, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                moby_guber_destroy(moby);
                moby_set_state(moby, 0x25, -1);
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(moby, 1);
                return;
            } else {
                bot_pos = *(V_003EBEA0 *)(moby + 0x10);
                bot_pos.z = bot_pos.z + 0.5f;
                if (pvars->target_moby == 0) {
                    goto post;
                }
                if (*(s16 *)(pvars->target_moby + 0xAA) != 0x107C && *(s16 *)(pvars->target_moby + 0xAA) != 0x107E) {
                    goto post;
                }
                if (!(dist2_xy(moby + 0x10, pvars->target_moby + 0x10) < ball_bot_vehicle_hit_dist_sq)) {
                    goto post;
                }
                explosion = SPAWN_3303B8(moby + 0x10);
                if (explosion != 0) {
                    *(s32 *)(explosion + 0xB8) = (s32)moby;
                }
                class_sound_play_mp(4, 0, moby, 0x109A);
                func_L01_00451FE0(moby, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                autoaim_table_remove(moby);
                moby_guber_destroy(moby);
                moby_set_state(moby, 0x25, -1);
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(moby, 1);
                return;
            }
        } else {
            f = vec_distance_xy(moby + 0x10, target_point);
            if (f <= 1.1f || pvars->home_pos.z + 6.0f <= *(f32 *)(moby + 0x18) || ((f32)ball_bot_chase_time_limit * 1.5f * 5.0f + 2.0f) / 6.0f < (f32)pvars->chase_frames) {
                explosion = SPAWN_3303B8(moby + 0x10);
                if (explosion != 0) {
                    *(s32 *)(explosion + 0xB8) = (s32)moby;
                }
                class_sound_play_mp(4, 0, moby, 0x109A);
                func_L01_00451FE0(moby, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                moby_guber_destroy(moby);
                net_msg_send_destroy((void *)bot_uid);
                moby_set_state(moby, 0x25, -1);
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(moby, 1);
                return;
            }
        }
        goto post;
    }
post:
    ball_bot_tick_timers(moby);
range:
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10) || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14) ||
        *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        moby_guber_destroy(moby);
        net_msg_send_destroy((void *)bot_uid);
        moby_set_state(moby, 0x25, -1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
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

/* ball_bot_update_prelude: the Ball Bot update's common first half: state 0 sets it up (ball_bot_init_state), a near player makes it probe the ground, damage is applied unless the
 * hit comes from the same team, then the network messages run.
 * @return 1 when the update must stop this frame */
s32 ball_bot_update_prelude(void *unit, u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;
    s32 take_damage;
    if (moby[0x20] == 0) {
        if (ball_bot_init_state(moby) != 0) {
            return 1;
        }
        *(u128_t *)(pvars + 0x2C0) = *(u128_t *)(moby + 0x10);
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(mp_game_cameras, moby + 0x10) < 256.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0xF;
        }
    }
    take_damage = 1;
    hit = damage_queue_get(moby, 0x10000, 1);
    if (hit != 0 && *(s32 *)(hit + 0x20) != 0) {
        attacker = moby_owner_guber(*(void **)(hit + 0x20));
        if (attacker != 0) {
            if ((*(s32 (**)(void *, s32))(*(u8 **)(attacker + 0x14) + 0x1C))(attacker, *(s32 *)(pvars + 0x2AC)) != 0) {
                take_damage = 0;
                moby[0xA8] = 0xFF;
            }
        }
    }
    if (take_damage != 0) {
        moby_take_hit_classify(moby, pvars + 0x160, 0, 0, 0);
    }
    ball_bot_net_messages(unit, moby);
    return 0;
}
/* localdecomp:end func_L40_003ECFA0 */

/* localdecomp:start func_L40_003ED0C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L40_003ECC28.c */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* ball_bot_init_state: sets a new Ball Bot's walker parameters (acceleration, speeds, turn rates), health (1), step timers and starts state 5/4.
 * @return 0 */
s32 ball_bot_init_state(void * moby_arg) {
    u8 * moby = moby_arg;

    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(s32 *)(pvars + 0x1DC) = -1;
    *(f32 *)(pvars + 0x74) = 0.5f;
    pvars[0x170] = 4;
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x80) = 1.4835298f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.01192f;
    *(s32 *)(pvars + 0xAC) = -1;
    walker_set_params(moby, 0.018000001f, 0.38000003f, 0.010053097f, 0.25132743f);
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(s16 *)(pvars + 0x34) = 1;
    }
    *(f32 *)(pvars + 0x40) = 0.2f;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0xFF;
    moby_set_state(moby, 5, 4);
    *(f32 *)(pvars + 0x2D4) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) / 60.0f;
    *(f32 *)(pvars + 0x2D8) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) / 60.0f;
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L40_003ED0C8 */

/* localdecomp:start func_L40_003ED268 */
extern u8 ranger_debris_pieces;
__asm__(".extern D_L40_00242930, 16");
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);

/* ball_bot_explode_effects: plays the Ball Bot's destruction sound (class sound 4) and throws its debris (crate_debris_spawn). */
void ball_bot_explode_effects(void *obj) {
    class_sound_play_mp(4, 0, obj, 0x109A);
    func_L01_00451FE0(obj, 0x3F, &ranger_debris_pieces, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
}
/* localdecomp:end func_L40_003ED268 */

/* localdecomp:start func_L40_003ED308 */
typedef struct {
    u8 pad0[104];
    u8 *vars;
    u8 pad6C[42];
    u16 timer;
} BallBotTimerMoby;

extern void timer_tick(void *);
extern void timer_tick_short(void *);

/* ball_bot_tick_timers: counts down the two timers at pVar +0x250/+0x254 and increments the 16-bit frame counter at moby +0x96 until it saturates. */
void ball_bot_tick_timers(BallBotTimerMoby *obj) {
    u8 *vars = obj->vars;
    timer_tick(vars + 592);
    timer_tick_short(vars + 596);
    if (obj->timer < 0xFFFF) {
        obj->timer++;
    }
}
/* localdecomp:end func_L40_003ED308 */
