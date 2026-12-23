#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_spawn_point_choose.h"

/* declared by functions of L39_00670968.c, which this file was cut from */
extern void *mp_memset(void *, s32, s32);

/* localdecomp:start func_L39_00671448 */
#include "vu0.h"

typedef struct {
    vu0_v4 m0;
    vu0_v4 m10;
    vu0_v4 m20;
    vu0_v4 pos;
    u8 pad40[0x30];
    vu0_v4 rot;
} MpSpawnCuboid;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xE0];
} MpSpawnMoby;

typedef struct {
    u8 pad0[0xC60];
    s32 wC60;
    s32 wC64;
} MpSpawnNodeChoice;

typedef struct {
    u8 pad0[0xA0];
    vu0_v4 pos;
    u8 padB0[0x1F4 - 0xB0];
    f32 f1F4;
    u8 pad1F8[0x19E4 - 0x1F8];
    u8 b19E4;
    u8 b19E5;
    u8 b19E6;
    u8 pad19E7[0x2524 - 0x19E7];
    u8 *p2524;
    u8 pad2528[0x2544 - 0x2528];
    s32 w2544;
    s32 w2548;
    u8 pad254C[0x2558 - 0x254C];
    MpSpawnNodeChoice *p2558;
} MpSpawnHero;

typedef struct {
    s32 a[8];
    s32 b[8];
    u8 pad40[0x48];
    s32 t88[8];
    s32 tA8[8];
    s32 tC8[8];
} MpSpawnNodeList;

typedef struct {
    s32 idx[64];
    u8 pad100[4];
    s32 w104;
    s32 w108;
} MpDeathmatchSpawnList;

typedef struct {
    u8 pad0[0x20C];
    MpSpawnNodeList *p20C;
    u8 pad210[4];
    MpDeathmatchSpawnList *p214;
} MpSpawnMatchState;

typedef struct {
    u8 pad0[0x178];
    s32 w178;
    u8 pad17C[4];
    s32 w180;
} MpSpawnGameRules;

typedef union {
    u8 b[8];
    u32 w[2];
} Buf_00671448;

extern MpSpawnMatchState mp_score_table;
extern MpSpawnGameRules *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640_00671448, 16");
extern MpSpawnCuboid *mp_level_cuboids;
extern MpSpawnCuboid *mp_level_cuboids_00671448;
__asm__(".extern D_L39_0024C000_00671448, 16");
extern MpSpawnHero *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_00671448, 32");
extern u8 *mp_moby_instances;
__asm__(".extern D_L39_0024BF5C_00671448, 16");
extern s16 player_mine_lists_mp[8][64];
extern u8 hero_value_decode_table[];
extern vu0_v4 coll_hit_point_mp[];
extern f32 mp_spawn_blocked_offset;
__asm__(".extern D_L39_0024642C, 4");

extern s32 rand_below_mp(s32);
extern f32 vec_distance(void *, void *);
extern f32 lensq_cc2e8(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, f32, u8 *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Returns the player's moby. */
static __inline__ u8 *moby_00671448(MpSpawnHero *ratchet) { return ratchet->p2524; }

/* Returns the float at +0x1F4 of the player, used as its collision radius. */
static __inline__ f32 radius_00671448(MpSpawnHero *ratchet) { return ratchet->f1F4; }

/* Reads the scrambled 32-bit value whose seed byte is at p; 0 when it was never set. */
static __inline__ u32 decode_00671448(u8 *cell) {
    Buf_00671448 plain;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    plain.w[0] ^= (u32)cell;
    plain.w[1] ^= plain.w[0];
    return plain.w[1];
}

/* Chooses a spawn point for a player and writes its position and rotation. Deathmatch picks
   among the points that suit the other players' positions; team modes use the player's selected
   node, or else the team's node with the most distant player. */
void mp_spawn_point_choose(void *ratchet, void *out_pos, void *out_rot, s32 initial) {
    MpSpawnHero *player = ratchet;
    vu0_v4 *pos = out_pos;
    vu0_v4 v0;
    vu0_v4 v10;
    f32 best_distance = 0.0f;
    s32 *nodes = 0;
    s32 *second_nodes = 0;
    s32 point = -1;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 tries;
    s32 r;

    switch (mp_match_settings_ptr->w180) {
    case 0:
        nodes = mp_score_table.p20C->a;
        second_nodes = mp_score_table.p20C->b;
        break;
    case 1:
        nodes = mp_score_table.p20C->a;
        second_nodes = mp_score_table.p20C->b;
        break;
    case 2:
        nodes = mp_score_table.p214->idx;
        break;
    default:
        nodes = mp_score_table.p20C->a;
        second_nodes = mp_score_table.p20C->b;
        break;
    }

    if (mp_match_settings_ptr->w180 == 2) {
        if (initial != 0) {
            k = 0;
            for (i = 0; i < 64; i++) {
                if (nodes[i] != -1) {
                    k++;
                }
            }
            n = k / mp_match_settings_ptr->w178;
            if (n < 2) {
                k = 0;
                for (i = 0; i < 64; i++) {
                    if (nodes[i] != -1) {
                        if (k == player->w2544) {
                            point = nodes[i];
                            break;
                        }
                        k++;
                    }
                }
            } else {
                s32 t;
                r = rand_below_mp(n);
                k = 0;
                t = n * player->w2544 + r;
                for (i = 0; i < 64; i++) {
                    if (nodes[i] != -1) {
                        if (k == t) {
                            point = nodes[i];
                            break;
                        }
                        k++;
                    }
                }
            }
        } else if (mp_score_table.p214->w104 != 0) {
            i = 0;
            r = rand_below_mp(64);
            while (r > 0 || nodes[i] == -1) {
                i++;
                if (i >= 64) {
                    i = 0;
                }
                if (r > 0 && nodes[i] != -1) {
                    r--;
                }
            }
            point = nodes[i];
        } else {
            f32 score[64];
            f32 bs[64];
            s32 bi[64];
            f32 near_weight;

            mp_memset(score, 0, 0x100);
            near_weight = 0.00390625f;
            for (j = 0; j < 8; j++) {
                if (mp_player_objects[j] != 0) {
                    for (i = 0; i < 64; i++) {
                        if (nodes[i] != -1) {
                            f32 d;
                            v10 = mp_level_cuboids[nodes[i]].pos;
                            d = vec_distance(&mp_player_objects[j]->pos, &v10);
                            if (d >= 40.0f) {
                                d -= 40.0f;
                                score[i] += (1.0f - d * d * 0.00006103515625f) * 1000.0f;
                            } else {
                                d -= 40.0f;
                                score[i] += (1.0f - d * d * near_weight) * 1000.0f;
                            }
                        }
                    }
                }
            }
            for (j = 0; j < 8; j++) {
                if (j != player->w2544) {
                    s32 m;
                    for (m = 1; m <= player_mine_lists_mp[j][0]; m++) {
                        MpSpawnMoby *o = (MpSpawnMoby *)mp_moby_instances + player_mine_lists_mp[j][m];
                        if (o != 0) {
                            for (i = 0; i < 64; i++) {
                                if (nodes[i] != -1) {
                                    v10 = mp_level_cuboids[nodes[i]].pos;
                                    if (vec_distance(&o->pos, &v10) < 4.0f) {
                                        score[i] += -1000.0f;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            for (i = 0; i < 64; i++) {
                bs[i] = -1000000.0f;
                bi[i] = -1;
            }
            for (i = 0; i < 64; i++) {
                for (j = 0; j < mp_score_table.p214->w108; j++) {
                    if (nodes[i] != -1 && score[i] > bs[j]) {
                        s32 m;
                        for (m = mp_score_table.p214->w108 - 1; m >= j + 1; m--) {
                            bs[m] = bs[m - 1];
                            bi[m] = bi[m - 1];
                        }
                        bs[j] = score[i];
                        bi[j] = nodes[i];
                        break;
                    }
                }
            }
            {
                s32 choice = rand_below_mp(mp_score_table.p214->w108);
                for (i = 0; i < mp_score_table.p214->w108; i++) {
                }
                point = bi[choice];
            }
        }
    } else {
        if (player->p2558 != 0) {
            MpSpawnNodeChoice *s = player->p2558;
            if (s->wC60 != -1) {
                if (player->w2548 == mp_score_table.p20C->t88[s->wC60]) {
                    point = nodes[s->wC60];
                }
            } else if (s->wC64 != -1) {
                if (player->w2548 == mp_score_table.p20C->tA8[s->wC64]) {
                    point = second_nodes[s->wC64];
                }
            }
        }
    }

    if (point == -1) {
        for (i = 0; i < 8; i++) {
            if (nodes[i] != -1 && mp_score_table.p20C->tC8[i] == player->w2548) {
                f32 farthest = 0.0f;
                v10 = mp_level_cuboids_00671448[nodes[i]].pos;
                j = 0;
                do {
                    MpSpawnHero *o = mp_player_objects[j];
                    f32 d;
                    if (o == 0) {
                        break;
                    }
                    if (o != player) {
                        vec_sub_ab(&v0, &o->pos, &v10);
                        d = lensq_cc2e8(&v0);
                        if (farthest < d) {
                            farthest = d;
                        }
                    }
                    j++;
                } while (j < 8);
                if (best_distance < farthest || point == -1) {
                    best_distance = farthest;
                    point = nodes[i];
                }
            }
        }
        if (point == -1) {
            point = nodes[0];
            if (point == -1) {
                return;
            }
        }
    }

    *(vu0_q *)pos = *(vu0_q *)&mp_level_cuboids[point].pos;
    {
        if (mp_match_settings_ptr->w180 != 2) {
            tries = 0;
            vec_scale(&v0, &mp_level_cuboids_00671448[point].m10, (f32)player->w2544 * radius_00671448(player) * 2.0f);
            vec_add_ba(pos, pos, &v0);
            vec_scale(&v0, &mp_level_cuboids_00671448[point].m20, radius_00671448(player) * 1.05f);
            vec_add_ab(pos, pos, &v0);
            while (coll_sphere_push(pos, 0x24, radius_00671448(player), moby_00671448(player)) != 0 && tries < 4) {
                tries++;
                {
                    vu0_v4 t;
                    vec_sub_ba(&t, &coll_hit_point_mp[1], pos);
                    vec_add_ab(pos, pos, &t);
                }
            }
            vec_sub_ab(pos, pos, &v0);
        } else {
            tries = 0;
            for (i = 0; i < 8; i++) {
                if (mp_player_objects[i] != 0) {
                    MpSpawnHero *o = mp_player_objects[i];
                    if ((decode_00671448(&o->b19E6) ^ 0x14) == 0 || (decode_00671448(&o->b19E4) ^ 0x7A) == 0) {
                        tries++;
                    }
                }
            }
            if (tries >= 2) {
                dir_from_angles(&v0, radius_00671448(player), (f32)player->w2544 * 6.2831855f * 0.125f, 0.0f);
                vec_add_ab(pos, pos, &v0);
            }
            vec_scale(&v0, &mp_level_cuboids_00671448[point].m20, radius_00671448(player) * 1.05f);
            vec_add_ab(pos, pos, &v0);
            if (coll_sphere_push(pos, 0x25, radius_00671448(player), moby_00671448(player)) != 0) {
                vu0_v4 t20;
                vec_set_length(&t20, &mp_level_cuboids_00671448[point].m0, radius_00671448(player) * 4.8f);
                vec_sub_ab(pos, pos, &t20);
                vec_set_length(&t20, &mp_level_cuboids_00671448[point].m0, radius_00671448(player) * 2.2f);
                while (coll_sphere_push(pos, 0x25, radius_00671448(player), moby_00671448(player)) != 0 && tries < 4) {
                    vec_add_ab(pos, pos, &t20);
                    tries++;
                }
            }
            vec_sub_ab(pos, pos, &v0);
        }
    }
    {
        vu0_v4 t20;
        vu0_v4 t30;
        t20 = *pos;
        t30 = *pos;
        vec_scale(&v0, &mp_level_cuboids_00671448[point].m20, 2.0f);
        vec_add_ba(&t20, &t20, &v0);
        vec_scale(&v0, &mp_level_cuboids_00671448[point].m20, -30.0f);
        vec_add_ab(&t30, &t30, &v0);
        if (coll_line(&t20, &t30, 0x32, moby_00671448(player), 0) != 0) {
            *(vu0_q *)pos = *(vu0_q *)&coll_hit_point_mp[0];
            vec_set_length(&v0, &coll_hit_point_mp[2], mp_spawn_blocked_offset);
            vec_add_ab(pos, pos, &v0);
        }
        *(vu0_v4 *)out_rot = mp_level_cuboids_00671448[point].rot;
    }
}
/* localdecomp:end func_L39_00671448 */
