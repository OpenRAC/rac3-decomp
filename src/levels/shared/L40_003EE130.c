#include "common.h"

/* declared by functions of L40_003ED980.c, which this file was cut from */
extern s32 D_001A5DF8[];
extern void *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, void *, s32, void *, void *);

/* localdecomp:start func_L40_003EE130 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003EE130;

typedef struct {
    u8 b[16];
} B_003EE130;

typedef struct {
    s32 f0;
    u8 *ent;
    u8 pad[0xC68];
} P_003EE130;

extern P_003EE130 D_L40_0022F3D0[];
extern u8 *D_L40_0025B998[];
extern s32 D_L40_0024112C;
extern s32 *D_L40_0028FD80[];
extern u8 D_L40_003BFE20[];

extern u8 *func_L39_0061BFB0(u32);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L40_0053E1A8(void *, s32, s32, s32, f32, f32, f32);
extern u8 *func_L40_0053E760(s32, void *, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern int func_L39_005BEAF8(void *, void *, void *);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L40_003EE008(u8 *);
extern void func_L40_003F19E0(V_003EE130 *);

/* ranger_bot_net_think: the think step of a computer-controlled unit (class 0x109D family): a small state machine in pVar +0x300 that decides, then sends type-1 messages (kind in the header word).
 * Bot mode (+0x33D set): 1 picks the nearest player (kind 0) within 400, 2 follows a given UID, 0x17 scans for an enemy with target_find (range 43) and sends kind 1 (set target) and goes to 0xC,
 * 0xC re-checks the target every 26 frames and keeps line of sight, 0x1B (kind 5) is a random walk spot near the player, 7 and 0x18 return to 0x17. Non-bot mode: 1 looks for a target (kind 1) or random wander (kind 7);
 * 0xC follows the path table D_L40_0028FD80 towards the target and sends kind 3 with the path index. Several fields are scrambled values read through the same decode as the pickups.
 * @param moby the unit moby */
void func_L40_003EE130(u8 *moby) {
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
            P_003EE130 *entry;
            u8 *msg;
            u8 *cursor;
            for (i = 0; i < 8; i++) {
                u8 *player_guber = D_L40_0022F3D0[i].ent;
                u8 *player;
                u8 *m;
                f32 distance;
                if (player_guber == 0) {
                    continue;
                }
                player = func_L39_0061BFB0(*(s32 *)(player_guber + 0x38));
                if (player == 0) {
                    continue;
                }
                m = *(u8 **)(player + 0x2558);
                if (m != 0) {
                    scratch_pos = *(V_003EE130 *)(m + 0x180);
                } else {
                    scratch_pos = *(V_003EE130 *)(*(u8 **)(player + 0x2524) + 0x10);
                }
                distance = func_L01_0040E570(moby + 0x10, &scratch_pos);
                if (distance <= best_distance) {
                    if (*(s32 *)(pvars + 0x2C0) == -1 ||
                        *(s32 *)(D_L40_0022F3D0[i].ent + 0x40) == *(s32 *)(pvars + 0x2C0)) {
                        best_distance = distance;
                        best_index = i;
                    }
                }
            }
            if (!(best_distance < 400.0f)) {
                return;
            }
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, 0, msg);
            entry = &D_L40_0022F3D0[best_index];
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
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, 0, msg);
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
            player = func_L39_0061BFB0(*(s32 *)(pvars + 0x304));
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
                    if (func_003D3CB0(&eye_pos, &scratch_pos, 0x10, moby, 0) == 0 ||
                        (D_L40_0025B998[0] != 0 && D_L40_0025B998[0] == m)) {
                        has_sight = 1;
                    } else {
                        target_uid = -1;
                    }
                }
            }
            if (target_uid != -1 && has_sight) {
                msg = func_L39_0066C2B8();
                if (msg == 0) {
                    return;
                }
                cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = target_uid;
                cursor += 4;
                *(s32 *)msg = cursor - msg;
                *(s32 *)(pvars + 0x2A4) = target_uid;
                *(s32 *)(pvars + 0x300) = 0xC;
                return;
            }
            player = func_L39_0061BFB0(*(s32 *)(pvars + 0x304));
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
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            *(s32 *)msg = func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)4, msg);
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
                player = func_L39_0061BFB0(*(s32 *)(pvars + 0x304));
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
                            if (func_003D3CB0(&eye_pos, &scratch_pos, 0x10, moby, 0) == 0 ||
                                (D_L40_0025B998[0] != 0 && D_L40_0025B998[0] == m)) {
                                has_sight = 1;
                            } else {
                                target_uid = -1;
                            }
                        }
                    }
                    if (has_sight || target_uid == -1) {
                        msg = func_L39_0066C2B8();
                        if (msg == 0) {
                            return;
                        }
                        cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)1, msg);
                        *(s32 *)cursor = target_uid;
                        cursor += 4;
                        *(s32 *)msg = cursor - msg;
                        *(s32 *)(pvars + 0x300) = 0xC;
                        *(s32 *)(pvars + 0x2A4) = target_uid;
                    }
                } else {
                    if ((D_L40_0024112C & 0x3F) == (((s32)moby >> 8) & 0x3F) &&
                        func_L40_0053E760(target_uid, &scratch_pos, -1, 1) != 0 &&
                        func_L39_005BEAF8(moby + 0x10, &scratch_pos, 0) == 0) {
                        target_uid = -1;
                        msg = func_L39_0066C2B8();
                        if (msg == 0) {
                            return;
                        }
                        cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)1, msg);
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
            player = func_L39_0061BFB0(*(s32 *)(pvars + 0x304));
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
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            *(s32 *)msg = func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)4, msg);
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
            u8 *hero_moby;

            player = func_L39_0061BFB0(*(s32 *)(pvars + 0x304));
            if (player == 0) {
                return;
            }
            if (*(u8 **)(player + 0x2528) != 0) {
                return;
            }
            {
                u8 *b;
                /* The game keeps this player byte scrambled; this is the inline decode through
                   the table D_L40_003BFE20. */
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
                        *b++ = D_L40_003BFE20[mm + ((k + j) & 7) * 255];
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
                        *b++ = D_L40_003BFE20[mm + ((k + j) & 7) * 255];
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
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)5, msg);
            offset_x = func_L39_005B43C8(3, 7);
            offset_y = func_L39_005B43C8(3, 7);
            hero_moby = *(u8 **)(player + 0x2524);
            {
                f32 px = offset_x + *(f32 *)(hero_moby + 0x10);
                f32 py = (f32)offset_y + *(f32 *)(hero_moby + 0x14);
                f32 pz = *(f32 *)(hero_moby + 0x18);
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
                msg = func_L39_0066C2B8();
                if (msg == 0) {
                    return;
                }
                cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)1, msg);
                *(s32 *)cursor = target_uid;
                cursor += 4;
                *(s32 *)msg = cursor - msg;
                *(s32 *)(pvars + 0x2A4) = target_uid;
                *(s32 *)(pvars + 0x300) = 0xC;
            } else {
                u8 *msg;
                u8 *cursor;
                if (func_L39_005B4398(2500000 - 1) == 0) {
                    func_L40_003EE008(moby);
                }
                if (*(s32 *)(pvars + 0x2B0) == 0) {
                    return;
                }
                *(s32 *)(pvars + 0x2B0) = 0;
                msg = func_L39_0066C2B8();
                if (msg == 0) {
                    return;
                }
                cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)7, msg);
                *(B_003EE130 *)cursor = *(B_003EE130 *)(pvars + 0x390);
                cursor += 0x10;
                *(s32 *)msg = cursor - msg;
                scratch_pos = *(V_003EE130 *)(pvars + 0x390);
                func_L40_003F19E0(&scratch_pos);
            }
            break;
        case 12: {
            s32 *path;
            u8 *msg;
            u8 *cursor;
            s32 new_target;
            path = 0;
            if (*(s32 *)(pvars + 0x2B8) != -1) {
                path = D_L40_0028FD80[*(s32 *)(pvars + 0x2B8)];
            }
            new_target = func_L40_0053E1A8(moby, *(s32 *)(pvars + 0x2C0), 1, 0, 42.0f, -1.0f, 30.0f);
            if (*(s32 *)(pvars + 0x2A4) != new_target) {
                msg = func_L39_0066C2B8();
                if (msg == 0) {
                    return;
                }
                cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)1, msg);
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
            if (func_0038CF38(moby + 0x10, (u8 *)path + (best_index * 16 + 16)) < 0.5f) {
                s32 j;
                best_distance = 99999.0f;
                if (func_L40_0053E760(*(s32 *)(pvars + 0x2A4), &scratch_pos, -1, 1) == 0) {
                    return;
                }
                for (j = 0; j < path[0]; j++) {
                    f32 distance = func_0038CF38(&scratch_pos, (u8 *)path + j * 16 + 16);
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
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            cursor = msg + func_L39_0066C280(1, (void *)uid, D_001A5DF8[0] + 0x1F4, (void *)3, msg);
            *(s32 *)cursor = best_index;
            cursor += 4;
            *(s32 *)msg = cursor - msg;
            break;
        }
        }
    }
}
/* localdecomp:end func_L40_003EE130 */
