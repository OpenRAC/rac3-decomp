#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* declared by functions of L40_003ED980.c, which this file was cut from */
extern s32 net_time[];
extern void *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);

/* localdecomp:start func_L40_003EE130 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003EE130;

typedef struct {
    u8 b[16];
} UnalignedBlock16;

typedef struct {
    s32 f0;
    u8 *ent;
    u8 pad[0xC68];
} NetPlayer;

extern NetPlayer net_player_slots[];
extern u8 *coll_hit_moby[];
extern s32 frame_counter;
extern s32 *map_path_table[];
extern u8 scramble_table[];

extern u8 *guber_find_player(u32);
extern f32 dist2_xy(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 func_L40_0053E1A8(void *, s32, s32, s32, f32, f32, f32);
extern u8 *func_L40_0053E760(s32, void *, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern int segment_clear_of_walls_mp(void *, void *, void *);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern void squad_bot_pick_aim_point(u8 *);
extern void vec4_copy_discard(V_003EE130 *);

/* ranger_bot_net_think: the think step of a computer-controlled unit (class 0x109D family): a small state machine in pVar +0x300 that decides, then sends type-1 messages (kind in the header word).
 * Bot mode (+0x33D set): 1 picks the nearest player (kind 0) within 400, 2 follows a given UID, 0x17 scans for an enemy with target_find (range 43) and sends kind 1 (set target) and goes to 0xC,
 * 0xC re-checks the target every 26 frames and keeps line of sight, 0x1B (kind 5) is a random walk spot near the player, 7 and 0x18 return to 0x17. Non-bot mode: 1 looks for a target (kind 1) or random wander (kind 7);
 * 0xC follows the path table `map_path_table` towards the target and sends kind 3 with the path index. Several fields are scrambled values read through the same decode as the pickups.
 * @param moby the unit moby */
void ranger_bot_net_think(u8 *moby) {
    u8 *pvars;
    s32 uid;
    f32 best_distance;
    s32 best_index;
    s32 target_uid;
    s32 has_sight;
    s32 i;
    V_003EE130 scratch_pos;
    V_003EE130 eye_pos;

    if (moby == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    uid = **(s32 **)(moby + 0x90);
    if (pvars[0x33D] == 0) {
        best_distance = 99999.0f;
        best_index = -1;
        if (*(s32 *)(pvars + 0x300) == 0) {
            *(s32 *)(pvars + 0x304) = -1;
            *(s32 *)(pvars + 0x300) = 1;
            *(s32 *)(pvars + 0x308) = -1;
        }
        switch (*(s32 *)(pvars + 0x300)) {
        case 1: {
            NetPlayer *entry;
            u8 *msg;
            u8 *cursor;
            for (i = 0; i < 8; i++) {
                u8 *player_guber = net_player_slots[i].ent;
                u8 *player;
                u8 *m;
                f32 distance;
                if (player_guber == 0) {
                    continue;
                }
                player = guber_find_player(*(s32 *)(player_guber + 0x38));
                if (player == 0) {
                    continue;
                }
                m = *(u8 **)(player + 0x2558);
                if (m != 0) {
                    scratch_pos = *(V_003EE130 *)(m + 0x180);
                } else {
                    scratch_pos = *(V_003EE130 *)(*(u8 **)(player + 0x2524) + 0x10);
                }
                distance = dist2_xy(moby + 0x10, &scratch_pos);
                if (distance <= best_distance) {
                    if (*(s32 *)(pvars + 0x2C0) == -1 ||
                        *(s32 *)(net_player_slots[i].ent + 0x40) == *(s32 *)(pvars + 0x2C0)) {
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
            cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, 0, msg);
            entry = &net_player_slots[best_index];
            *(s32 *)cursor = *(s32 *)(entry->ent + 0x38);
            cursor += 4;
            *(s32 *)(pvars + 0x304) = *(s32 *)(entry->ent + 0x38);
            *(s32 *)msg = cursor - msg;
            *(s32 *)(pvars + 0x300) = 0x17;
            break;
        }
        case 2: {
            u8 *msg;
            u8 *cursor;
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, 0, msg);
            *(s32 *)cursor = *(s32 *)(pvars + 0x26C);
            cursor += 4;
            *(s32 *)(pvars + 0x304) = *(s32 *)(pvars + 0x26C);
            *(s32 *)msg = cursor - msg;
            *(s32 *)(pvars + 0x300) = 0x17;
            break;
        }
        case 23: {
            u8 *player;
            u8 *m;
            u8 *msg;
            u8 *cursor;
            if (moby[0x20] == 0x18) {
                *(s32 *)(pvars + 0x300) = 0x18;
            }
            target_uid = -1;
            player = guber_find_player(*(s32 *)(pvars + 0x304));
            if (player != 0 && *(u8 **)(player + 0x2558) != 0) {
                target_uid = func_L40_0053E1A8(moby, *(s32 *)(*(u8 **)(*(u8 **)(player + 0x2558) + 4) + 0x40), 1, 0,
                                           43.0f, -1.0f, 30.0f);
            }
            if (++*(s32 *)(pvars + 0x2F8) >= 61) {
                *(s32 *)(pvars + 0x2F8) = 0;
            }
            has_sight = 0;
            if (target_uid != -1) {
                m = func_L40_0053E760(target_uid, &scratch_pos, -1, 1);
                if (m != 0) {
                    eye_pos = *(V_003EE130 *)(moby + 0x10);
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
                cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = target_uid;
                cursor += 4;
                *(s32 *)msg = cursor - msg;
                *(s32 *)(pvars + 0x2A4) = target_uid;
                *(s32 *)(pvars + 0x300) = 0xC;
                return;
            }
            player = guber_find_player(*(s32 *)(pvars + 0x304));
            if (player == 0) {
                return;
            }
            {
                u8 *ride = *(u8 **)(player + 0x2528);
                if (ride == 0) {
                    return;
                }
                if (*(s16 *)(ride + 0x2FC) == 2) {
                    return;
                }
            }
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            *(s32 *)msg = net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)4, msg);
            *(s32 *)(pvars + 0x300) = 0x1B;
            break;
        }
        case 12: {
            u8 *player;
            u8 *m;
            u8 *msg;
            u8 *cursor;
            if (++*(s32 *)(pvars + 0x2F0) >= 26) {
                *(s32 *)(pvars + 0x2F0) = 0;
                target_uid = -1;
                player = guber_find_player(*(s32 *)(pvars + 0x304));
                if (player != 0 && *(u8 **)(player + 0x2558) != 0) {
                    target_uid = func_L40_0053E1A8(moby, *(s32 *)(*(u8 **)(*(u8 **)(player + 0x2558) + 4) + 0x40), 1, 0,
                                               48.0f, -1.0f, 30.0f);
                }
                if (++*(s32 *)(pvars + 0x2F8) >= 61) {
                    *(s32 *)(pvars + 0x2F8) = 0;
                }
                if (*(s32 *)(pvars + 0x2A4) != target_uid) {
                    has_sight = 0;
                    if (target_uid != -1) {
                        m = func_L40_0053E760(target_uid, &scratch_pos, -1, 1);
                        if (m != 0) {
                            eye_pos = *(V_003EE130 *)(moby + 0x10);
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
                        cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                        *(s32 *)cursor = target_uid;
                        cursor += 4;
                        *(s32 *)msg = cursor - msg;
                        *(s32 *)(pvars + 0x300) = 0xC;
                        *(s32 *)(pvars + 0x2A4) = target_uid;
                    }
                } else {
                    if ((frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F) &&
                        func_L40_0053E760(target_uid, &scratch_pos, -1, 1) != 0 &&
                        segment_clear_of_walls_mp(moby + 0x10, &scratch_pos, 0) == 0) {
                        target_uid = -1;
                        msg = net_msg_alloc();
                        if (msg == 0) {
                            return;
                        }
                        cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                        *(s32 *)cursor = target_uid;
                        cursor += 4;
                        *(s32 *)msg = cursor - msg;
                        *(s32 *)(pvars + 0x300) = 0xC;
                        *(s32 *)(pvars + 0x2A4) = target_uid;
                    }
                }
                if (target_uid == -1) {
                    *(s32 *)(pvars + 0x300) = 0x17;
                }
            }
            player = guber_find_player(*(s32 *)(pvars + 0x304));
            if (player == 0) {
                return;
            }
            {
                u8 *ride = *(u8 **)(player + 0x2528);
                if (ride == 0) {
                    return;
                }
                if (*(s16 *)(ride + 0x2FC) == 2) {
                    return;
                }
            }
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            *(s32 *)msg = net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)4, msg);
            *(s32 *)(pvars + 0x300) = 0x1B;
            break;
        }
        case 27: {
            u8 *player;
            u8 *msg;
            u8 *cursor;
            s32 decoded;
            f32 health;
            f32 zero;
            s32 alive;
            s32 offset_y;
            f32 offset_x;
            u8 *ratchet_moby;

            player = guber_find_player(*(s32 *)(pvars + 0x304));
            if (player == 0) {
                return;
            }
            if (*(u8 **)(player + 0x2528) != 0) {
                return;
            }
            {
                u8 *b;
                /* The game keeps this player byte scrambled; this is the inline decode through
                   the table `scramble_table`. */
                u8 *scrambled = player + 0x19E4;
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
                u8 *scrambled = player + 0x2476;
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
            cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)5, msg);
            offset_x = rand_int_mp(3, 7);
            offset_y = rand_int_mp(3, 7);
            ratchet_moby = *(u8 **)(player + 0x2524);
            {
                f32 px = offset_x + *(f32 *)(ratchet_moby + 0x10);
                f32 py = (f32)offset_y + *(f32 *)(ratchet_moby + 0x14);
                f32 pz = *(f32 *)(ratchet_moby + 0x18);
                *(f32 *)cursor = px;
                cursor += 4;
                *(f32 *)cursor = py;
                cursor += 4;
                *(f32 *)cursor = pz;
                cursor += 4;
            }
            *(s32 *)msg = cursor - msg;
            *(s32 *)(pvars + 0x300) = 7;
            break;
        }
        case 24:
            if (moby[0x20] == 0x18) {
                return;
            }
            /* fallthrough */
        case 7:
            *(s32 *)(pvars + 0x300) = 0x17;
            break;
        }
    } else {
        s32 step;
        if (*(s32 *)(pvars + 0x300) == 0) {
            *(s32 *)(pvars + 0x300) = 1;
        }
        step = *(s32 *)(pvars + 0x300);
        switch (step) {
        case 1:
            if (*(s32 *)(pvars + 0x2C0) != -1) {
                u8 *msg;
                u8 *cursor;
                target_uid = func_L40_0053E1A8(moby, *(s32 *)(pvars + 0x2C0), 1, 0, 35.0f, -1.0f, 30.0f);
                if (target_uid == -1) {
                    return;
                }
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = target_uid;
                cursor += 4;
                *(s32 *)msg = cursor - msg;
                *(s32 *)(pvars + 0x2A4) = target_uid;
                *(s32 *)(pvars + 0x300) = 0xC;
            } else {
                u8 *msg;
                u8 *cursor;
                if (rand_below_mp(2500000 - 1) == 0) {
                    squad_bot_pick_aim_point(moby);
                }
                if (*(s32 *)(pvars + 0x2B0) == 0) {
                    return;
                }
                *(s32 *)(pvars + 0x2B0) = 0;
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)7, msg);
                *(UnalignedBlock16 *)cursor = *(UnalignedBlock16 *)(pvars + 0x390);
                cursor += 0x10;
                *(s32 *)msg = cursor - msg;
                scratch_pos = *(V_003EE130 *)(pvars + 0x390);
                vec4_copy_discard(&scratch_pos);
            }
            break;
        case 12: {
            s32 *path;
            u8 *msg;
            u8 *cursor;
            s32 new_target;
            path = 0;
            if (*(s32 *)(pvars + 0x2B8) != -1) {
                path = map_path_table[*(s32 *)(pvars + 0x2B8)];
            }
            new_target = func_L40_0053E1A8(moby, *(s32 *)(pvars + 0x2C0), 1, 0, 42.0f, -1.0f, 30.0f);
            if (*(s32 *)(pvars + 0x2A4) != new_target) {
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = new_target;
                cursor += 4;
                *(s32 *)msg = cursor - msg;
                *(s32 *)(pvars + 0x300) = step;
                *(s32 *)(pvars + 0x2A4) = new_target;
            }
            if (new_target == -1) {
                *(s32 *)(pvars + 0x300) = 1;
                return;
            }
            best_index = *(s32 *)(pvars + 0x30C);
            if (*(s32 *)(pvars + 0x2B8) == -1) {
                return;
            }
            if (vec_distance_xy(moby + 0x10, (u8 *)path + (best_index * 16 + 16)) < 0.5f) {
                s32 j;
                best_distance = 99999.0f;
                if (func_L40_0053E760(*(s32 *)(pvars + 0x2A4), &scratch_pos, -1, 1) == 0) {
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
            if (*(s32 *)(pvars + 0x2B8) == -1) {
                return;
            }
            if (best_index == *(s32 *)(pvars + 0x30C)) {
                return;
            }
            *(s32 *)(pvars + 0x30C) = best_index;
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = msg + net_msg_header(1, (void *)uid, net_time[0] + 0x1F4, (void *)3, msg);
            *(s32 *)cursor = best_index;
            cursor += 4;
            *(s32 *)msg = cursor - msg;
            break;
        }
        }
    }
}
/* localdecomp:end func_L40_003EE130 */
