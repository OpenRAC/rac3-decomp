#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* declared by functions of L40_003ED980.c, which this file was cut from */
extern s32 net_time[];
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);

/* localdecomp:start func_L40_003EE130 */


extern struct NetPlayerSlots net_player_slots[];
extern u8 *coll_hit_moby[];
extern s32 frame_counter;
extern s32 *map_path_table[];
extern u8 scramble_table[];

extern struct RangerBotNetPlayer *guber_find_player(u32);
extern f32 dist2_xy(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 target_find(void *, s32, s32, s32, f32, f32, f32);
extern u8 *target_resolve(s32, void *, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern int segment_clear_of_walls_mp(void *, void *, void *);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern void squad_bot_pick_aim_point(struct Moby *);
extern void vec4_copy_discard(vu0_v4 *);


typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} RangerBotNetThinkPlayerGuber;


/*
 * The think step of a computer-controlled unit (class 0x109D family): a small state machine in
 * pVar +0x300 that decides, then sends type-1 messages (kind in the header word). Bot mode (+0x33D
 * set): 1 picks the nearest player (kind 0) within 400, 2 follows a given UID, 0x17 scans for an
 * enemy with target_find (range 43) and sends kind 1 (set target) and goes to 0xC, 0xC re-checks
 * the target every 26 frames and keeps line of sight, 0x1B (kind 5) is a random walk spot near the
 * player, 7 and 0x18 return to 0x17. Non-bot mode: 1 looks for a target (kind 1) or random wander
 * (kind 7); 0xC follows the path table `map_path_table` towards the target and sends kind 3 with
 * the path index. Several fields are scrambled values read through the same decode as the pickups.
 * @param moby the unit moby.
 */
void ranger_bot_net_think(struct Moby *moby) {
    struct SquadBotVars *pvars;
    s32 uid;
    f32 best_distance;
    s32 best_index;
    s32 target_uid;
    s32 has_sight;
    s32 i;
    vu0_v4 scratch_pos;
    vu0_v4 eye_pos;

    if (moby == 0) {
        return;
    }
    pvars = moby->pvar;
    uid = *(s32 *)moby->guber;
    if (pvars->unk_33D == 0) {
        best_distance = 99999.0f;
        best_index = -1;
        if (pvars->state == 0) {
            pvars->unk_304 = -1;
            pvars->state = 1;
            pvars->unk_308 = -1;
        }
        switch (pvars->state) {
        case 1: {
            struct NetPlayerSlots *entry;
            struct MsgRecord *msg;
            u8 *cursor;
            for (i = 0; i < 8; i++) {
                RangerBotNetThinkPlayerGuber *player_guber = net_player_slots[i].ent;
                struct RangerBotNetPlayer *player;
                u8 *m;
                f32 distance;
                if (player_guber == 0) {
                    continue;
                }
                player = guber_find_player(player_guber->unk_38);
                if (player == 0) {
                    continue;
                }
                m = player->unk_2558;
                if (m != 0) {
                    scratch_pos = ((RangerBotNetThinkDataView *)m)->scratch_pos;
                } else {
                    scratch_pos = ((struct Moby *)player->ratchet_moby)->position;
                }
                distance = dist2_xy(&moby->position, &scratch_pos);
                if (distance <= best_distance) {
                    if (pvars->team == -1 ||
                        ((struct RangerBotNetThinkEnt *)net_player_slots[i].ent)->unk_40 == pvars->team) {
                        best_distance = distance;
                        best_index = i;
                    }
                }
            }
            if (!(best_distance < 400.0f)) {
                return;
            }
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, 0, msg);
            entry = &net_player_slots[best_index];
            *(s32 *)cursor = ((struct RangerBotNetThinkEnt *)entry->ent)->unk_38;
            cursor += 4;
            pvars->unk_304 = ((struct RangerBotNetThinkEnt *)entry->ent)->unk_38;
            msg->msg = cursor - (u8 *)msg;
            pvars->state = 0x17;
            break;
        }
        case 2: {
            struct MsgRecord *msg;
            u8 *cursor;
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, 0, msg);
            *(s32 *)cursor = pvars->unk_26C;
            cursor += 4;
            pvars->unk_304 = pvars->unk_26C;
            msg->msg = cursor - (u8 *)msg;
            pvars->state = 0x17;
            break;
        }
        case 23: {
            struct RangerBotNetPlayer *player;
            u8 *m;
            struct MsgRecord *msg;
            u8 *cursor;
            if (moby->state == 0x18) {
                pvars->state = 0x18;
            }
            target_uid = -1;
            player = guber_find_player(pvars->unk_304);
            if (player != 0 && player->unk_2558 != 0) {
                target_uid = target_find(moby, ((RangerBotNetPlayerUnk2558Unk04 *)((RangerBotNetPlayerUnk2558 *)player->unk_2558)->unk_04)->team, 1, 0,
                                           43.0f, -1.0f, 30.0f);
            }
            if (++pvars->counter2 >= 61) {
                pvars->counter2 = 0;
            }
            has_sight = 0;
            if (target_uid != -1) {
                m = target_resolve(target_uid, &scratch_pos, -1, 1);
                if (m != 0) {
                    eye_pos = *(vu0_v4 *)&moby->position;
                    eye_pos.z += 0.5f;
                    scratch_pos.z += 0.1f;
                    if (coll_line(&eye_pos, &scratch_pos, 0x10, moby, 0) == 0 ||
                        (coll_hit_moby[0] != 0 && coll_hit_moby[0] == m)) {
                        has_sight = 1;
                    } else {
                        target_uid = -1;
                    }
                }
            }
            if (target_uid != -1 && has_sight) {
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = target_uid;
                cursor += 4;
                msg->msg = cursor - (u8 *)msg;
                pvars->unk_2A4 = target_uid;
                pvars->state = 0xC;
                return;
            }
            player = guber_find_player(pvars->unk_304);
            if (player == 0) {
                return;
            }
            {
                u8 *ride = player->ride;
                if (ride == 0) {
                    return;
                }
                if (((RangerBotNetThinkRide *)ride)->unk_2FC == 2) {
                    return;
                }
            }
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            msg->msg = net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)4, msg);
            pvars->state = 0x1B;
            break;
        }
        case 12: {
            struct RangerBotNetPlayer *player;
            u8 *m;
            struct MsgRecord *msg;
            u8 *cursor;
            if (++pvars->counter >= 26) {
                pvars->counter = 0;
                target_uid = -1;
                player = guber_find_player(pvars->unk_304);
                if (player != 0 && player->unk_2558 != 0) {
                    target_uid = target_find(moby, ((RangerBotNetPlayerUnk2558Unk04 *)((RangerBotNetPlayerUnk2558 *)player->unk_2558)->unk_04)->team, 1, 0,
                                               48.0f, -1.0f, 30.0f);
                }
                if (++pvars->counter2 >= 61) {
                    pvars->counter2 = 0;
                }
                if (pvars->unk_2A4 != target_uid) {
                    has_sight = 0;
                    if (target_uid != -1) {
                        m = target_resolve(target_uid, &scratch_pos, -1, 1);
                        if (m != 0) {
                            eye_pos = *(vu0_v4 *)&moby->position;
                            eye_pos.z += 0.5f;
                            scratch_pos.z += 0.1f;
                            if (coll_line(&eye_pos, &scratch_pos, 0x10, moby, 0) == 0 ||
                                (coll_hit_moby[0] != 0 && coll_hit_moby[0] == m)) {
                                has_sight = 1;
                            } else {
                                target_uid = -1;
                            }
                        }
                    }
                    if (has_sight || target_uid == -1) {
                        msg = net_msg_alloc();
                        if (msg == 0) {
                            return;
                        }
                        cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                        *(s32 *)cursor = target_uid;
                        cursor += 4;
                        msg->msg = cursor - (u8 *)msg;
                        pvars->state = 0xC;
                        pvars->unk_2A4 = target_uid;
                    }
                } else {
                    if ((frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F) &&
                        target_resolve(target_uid, &scratch_pos, -1, 1) != 0 &&
                        segment_clear_of_walls_mp(&moby->position, &scratch_pos, 0) == 0) {
                        target_uid = -1;
                        msg = net_msg_alloc();
                        if (msg == 0) {
                            return;
                        }
                        cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                        *(s32 *)cursor = target_uid;
                        cursor += 4;
                        msg->msg = cursor - (u8 *)msg;
                        pvars->state = 0xC;
                        pvars->unk_2A4 = target_uid;
                    }
                }
                if (target_uid == -1) {
                    pvars->state = 0x17;
                }
            }
            player = guber_find_player(pvars->unk_304);
            if (player == 0) {
                return;
            }
            {
                u8 *ride = player->ride;
                if (ride == 0) {
                    return;
                }
                if (((RangerBotNetThinkRide *)ride)->unk_2FC == 2) {
                    return;
                }
            }
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            msg->msg = net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)4, msg);
            pvars->state = 0x1B;
            break;
        }
        case 27: {
            struct RangerBotNetPlayer *player;
            struct MsgRecord *msg;
            u8 *cursor;
            s32 decoded;
            f32 health;
            f32 zero;
            s32 alive;
            s32 offset_y;
            f32 offset_x;
            struct Moby *ratchet_moby;

            player = guber_find_player(pvars->unk_304);
            if (player == 0) {
                return;
            }
            if (player->ride != 0) {
                return;
            }
            {
                u8 *b;
                /* The game keeps this player byte scrambled; this is the inline decode through
                   the table `scramble_table`. */
                u8 *scrambled = &player->unk_00[6628];
                long t;
                decoded = 0;
                t = *scrambled;
                if (t != 0) {
                    s32 mm, k, j;
                    s32 n = *scrambled;
                    mm = n + 1;
                    k = ((s32)scrambled - n) & 7;
                    b = (u8 *)&scratch_pos;
                    for (j = 0; j < 40; j += 5) {
                        *b++ = scramble_table[mm + ((k + j) & 7) * 255];
                    }
                    ((u32 *)&scratch_pos)[0] ^= (u32)scrambled;
                    ((u32 *)&scratch_pos)[1] ^= ((u32 *)&scratch_pos)[0];
                    decoded = ((u32 *)&scratch_pos)[1];
                }
            }
            if ((decoded ^ 0x39) == 0) {
                return;
            }
            {
                u8 *b;
                u8 *scrambled = &player->unk_00[9334];
                long t;
                t = *scrambled;
                zero = 0.0f;
                if (t == 0) {
                    health = zero;
                } else {
                    s32 mm, k, j;
                    s32 n = *scrambled;
                    mm = n + 1;
                    k = ((s32)scrambled - n) & 7;
                    b = (u8 *)&scratch_pos;
                    for (j = 0; j < 40; j += 5) {
                        *b++ = scramble_table[mm + ((k + j) & 7) * 255];
                    }
                    ((u32 *)&scratch_pos)[0] ^= (u32)scrambled;
                    ((u32 *)&scratch_pos)[1] ^= ((u32 *)&scratch_pos)[0];
                    health = scratch_pos.y;
                }
            }
            alive = health > zero;
            if (!(u8)alive) {
                return;
            }
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)5, msg);
            offset_x = rand_int_mp(3, 7);
            offset_y = rand_int_mp(3, 7);
            ratchet_moby = player->ratchet_moby;
            {
                f32 px = offset_x + ratchet_moby->position.x;
                f32 py = (f32)offset_y + ratchet_moby->position.y;
                f32 pz = ratchet_moby->position.z;
                *(f32 *)cursor = px;
                cursor += 4;
                *(f32 *)cursor = py;
                cursor += 4;
                *(f32 *)cursor = pz;
                cursor += 4;
            }
            msg->msg = cursor - (u8 *)msg;
            pvars->state = 7;
            break;
        }
        case 24:
            if (moby->state == 0x18) {
                return;
            }
            /* fallthrough */
        case 7:
            pvars->state = 0x17;
            break;
        }
    } else {
        s32 step;
        if (pvars->state == 0) {
            pvars->state = 1;
        }
        step = pvars->state;
        switch (step) {
        case 1:
            if (pvars->team != -1) {
                struct MsgRecord *msg;
                u8 *cursor;
                target_uid = target_find(moby, pvars->team, 1, 0, 35.0f, -1.0f, 30.0f);
                if (target_uid == -1) {
                    return;
                }
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = target_uid;
                cursor += 4;
                msg->msg = cursor - (u8 *)msg;
                pvars->unk_2A4 = target_uid;
                pvars->state = 0xC;
            } else {
                struct MsgRecord *msg;
                u8 *cursor;
                if (rand_below_mp(2500000 - 1) == 0) {
                    squad_bot_pick_aim_point(moby);
                }
                if (pvars->unk_2B0 == 0) {
                    return;
                }
                pvars->unk_2B0 = 0;
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)7, msg);
                *(UnalignedBlock16 *)cursor = *(UnalignedBlock16 *)&pvars->scratch_pos;
                cursor += 0x10;
                msg->msg = cursor - (u8 *)msg;
                scratch_pos = *(vu0_v4 *)&pvars->scratch_pos;
                vec4_copy_discard(&scratch_pos);
            }
            break;
        case 12: {
            s32 *path;
            struct MsgRecord *msg;
            u8 *cursor;
            s32 new_target;
            path = 0;
            if (pvars->map_path_index != -1) {
                path = map_path_table[pvars->map_path_index];
            }
            new_target = target_find(moby, pvars->team, 1, 0, 42.0f, -1.0f, 30.0f);
            if (pvars->unk_2A4 != new_target) {
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = new_target;
                cursor += 4;
                msg->msg = cursor - (u8 *)msg;
                pvars->state = step;
                pvars->unk_2A4 = new_target;
            }
            if (new_target == -1) {
                pvars->state = 1;
                return;
            }
            best_index = pvars->best_index;
            if (pvars->map_path_index == -1) {
                return;
            }
            if (vec_distance_xy(&moby->position, (u8 *)path + (best_index * 16 + 16)) < 0.5f) {
                s32 j;
                best_distance = 99999.0f;
                if (target_resolve(pvars->unk_2A4, &scratch_pos, -1, 1) == 0) {
                    return;
                }
                for (j = 0; j < path[0]; j++) {
                    f32 distance = vec_distance_xy(&scratch_pos, (u8 *)path + j * 16 + 16);
                    if (distance < best_distance) {
                        best_distance = distance;
                        best_index = j;
                    }
                }
            }
            if (pvars->map_path_index == -1) {
                return;
            }
            if (best_index == pvars->best_index) {
                return;
            }
            pvars->best_index = best_index;
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = (u8 *)msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)3, msg);
            *(s32 *)cursor = best_index;
            cursor += 4;
            msg->msg = cursor - (u8 *)msg;
            break;
        }
        }
    }
}
/* localdecomp:end func_L40_003EE130 */
