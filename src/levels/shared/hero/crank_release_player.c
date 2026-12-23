#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0041B820 */
/* scramble shaped after `wrench_sync_anim_mp` in L39_005598D8.c (same 0x19E4 check-byte scramble) */
extern u8 *mp_player_table[8] __attribute__((section(".sdata")));
__asm__(".extern D_L40_00249330, 32");
extern u8 scramble_table[];
extern void moby_set_state(void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void crank_event_send_progress(void *moby, s32 type, s32 val, f32 f);

typedef struct { f32 f0; u8 pad4[0x10]; s32 f14; u8 pad18[0x1C]; s32 f34; s32 f38; u8 pad3C[0x14]; s32 f50; } V_0041B820;

/* crank_release_player: lets the player gripping the crank go: clears its flag, puts it back in its normal state unless it is already in the vehicle state (decoded value 0x31), returns the crank to state 1,
 * restores the local camera, and, with announce set on a local player, sends crank_event_send_progress (and a second one when the crank is the held kind).
 * @param crank the crank moby
 * @param announce non-zero to send the progress events */
void crank_release_player(u8 *crank, s32 announce) {
    V_0041B820 *crank_vars;
    u8 *player;
    u8 *player_moby;
    s16 in_vehicle;
    long t;
    s32 player_state;
    s32 i;

    crank_vars = *(V_0041B820 **)(crank + 0x68);
    player = 0;
    if (crank_vars->f50 >= 0) {
        player = mp_player_table[crank_vars->f50];
    }
    if (player != 0) {
        player_moby = *(u8 **)(player + 0x2524);
        *(u16 *)(player_moby + 0x34) &= 0x7FFF;
        if (*(u8 **)(player + 0x2530) != 0 && (*(u8 **)(player + 0x2530))[0x27B] != 0) {
            u32 decoded[2];
            u8 *b;
            u8 *scrambled_state;
            in_vehicle = 0;
            scrambled_state = player + 0x19E4;
            t = *scrambled_state;
            player_state = 0;
            if (t != 0) {
                s32 m;
                s32 k;
                s32 n = *scrambled_state;
                m = n + 1;
                k = ((s32)scrambled_state - n) & 7;
                b = (u8 *)decoded;
                for (i = 0; i < 40; i += 5) {
                    *b++ = scramble_table[m + ((k + i) & 7) * 255];
                }
                decoded[0] ^= (u32)scrambled_state;
                decoded[1] ^= decoded[0];
                player_state = decoded[1];
            }
            if ((player_state ^ 0x31) == 0) {
                in_vehicle++;
            }
        } else {
            in_vehicle = 0;
        }
        if (!(u8)in_vehicle) {
            (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0, 1, 0, 1);
        }
        moby_set_state(crank, 1, -1);
        if (player[0x1A14] != 0) {
            camera_end_current(player[0x24C9], 2);
        }
        if (announce != 0 && player[0x1A14] != 0) {
            ((void (*)(void *, s32, s32, s32, f32))crank_event_send_progress)(crank, 1, 1, 250, crank_vars->f0);
            if (crank_vars->f34 != 0) {
                ((void (*)(void *, s32, s32, s32, f32))crank_event_send_progress)(crank, 1, 1, crank_vars->f38 * 1000, 0.0f);
            }
        }
    }
    crank_vars->f14 = 0;
    crank_vars->f50 = -1;
}
/* localdecomp:end func_L40_0041B820 */

/* localdecomp:start func_L40_0041B9F0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x14];
    void (*fn14)(void *);
    u8 pad18[0x30 - 0x18];
    void (*fn30)(void *);
    void (*fn34)(void *, s32, s32, s32, s32);
} HeroVtable;

typedef struct {
    u8 pad0[0x34];
    u16 h34;
    u8 pad36[0x42 - 0x36];
    u8 b42;
    u8 b43;
    u8 pad44[0xF8 - 0x44];
    f32 fF8;
} HeroMoby;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x27B - 0x1C];
    u8 b27B;
} H_0041B9F0;

typedef struct {
    u8 pad0[0x14];
    HeroVtable *vt;
    u8 pad18[0xA0 - 0x18];
    vu0_v4 pos;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    u8 padBC[0x110 - 0xBC];
    f32 f110;
    f32 f114;
    u8 pad118[0x2F0 - 0x118];
    s32 w2F0;
    u8 pad2F4[0x450 - 0x2F4];
    s32 w450;
    u8 pad454[0x46A - 0x454];
    u8 b46A;
    u8 pad46B[0x478 - 0x46B];
    s32 w478;
    u8 pad47C[0x618 - 0x47C];
    s32 w618;
    s32 w61C;
    u8 pad620[0xFD0 - 0x620];
    f32 fFD0;
    u8 padFD4[0x19E4 - 0xFD4];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1A14 - 0x19E7];
    u8 b1A14;
    u8 pad1A15[0x23B8 - 0x1A15];
    f32 f23B8;
    u8 pad23BC[0x251C - 0x23BC];
    s32 w251C;
    u8 pad2520[4];
    HeroMoby *w;
    u8 pad2528[0x2530 - 0x2528];
    H_0041B9F0 *h;
    s32 w2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 team;
    s32 w254C;
} CrankPlayer;

typedef struct {
    f32 progress;
    f32 f4;
    u8 pad8[4];
    s32 wC;
    u8 pad10[4];
    u32 w14;
    f32 f18;
    f32 f1C;
    u8 pad20[4];
    f32 f24;
    u8 pad28[0x30 - 0x28];
    f32 turns_needed;
    s32 w34;
    u8 pad38[4];
    f32 rest_z;
    vu0_v4 v40;
    s32 player_index;
    f32 f54;
    f32 f58;
    s32 w5C;
} CrankVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    CrankVars *pv;
    u8 pad6C[0x96 - 0x6C];
    u16 h96;
    u8 pad98[0xF8 - 0x98];
    f32 fF8;
} CrankMoby;

typedef union {
    vu0_v4 v;
    u8 b[8];
    u32 w[2];
} ProtectedValueBuf;

extern vu0_v4 coll_line_hit_point;
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void matrix_from_angles(void *, void *);
extern void divide_vector_xyz(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void game_spring(f32 *, f32, f32, f32, f32, f32 *);
extern void StepAngleTowardTarget(void *, f32, f32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern s32 moby_make_guber(void *, s32, s32);
extern s32 pickup_contents_event_pending(void *);
extern void crank_event_send_grab(void *, s32);
extern void crank_release_player(u8 *, s32);

/* Unscrambles one of the values the game keeps hidden in the player struct: returns 0 when the
   check byte at q is 0, else gathers 8 bytes from the table `scramble_table`, XORs them with the
   address and each other, and returns the second word. */
static inline u32 Dec_0041B9F0(u8 *scrambled) {
    ProtectedValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)scrambled;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

#define Out_0041B9F0(g) ({ \
    s16 r_; \
    if ((g)->h != 0 && (g)->h->b27B != 0) { \
        r_ = 0; \
        if ((Dec_0041B9F0(&(g)->b19E4) ^ 0x31) == 0) { \
            r_++; \
        } \
    } else { \
        r_ = 0; \
    } \
    r_; })

/* crank_update: update of a Siege node's capture crank (a wheel the player grips and turns;
   node_crank_poll reads its progress). State 0 snaps it to the ground. State 1 waits and, when a
   local player within 3, facing it, on the button and with no enemy within 4.5 uses it, sends
   crank_event_send_grab. States 3 and 4 (turning one way or the other) walk the player around
   the wheel from the stick, set its walk animation, add the angle turned to the progress (pVar
   +0x0 = angle turned / (turns needed, pVar +0x30, * 2 pi), clamped 0..1) and let go when the
   player moves away, hits the cancel button or the progress is held full too long. State 5 holds
   it at full. The player's own vtable +0x30 is called each frame. @param moby the crank */
void crank_update(CrankMoby *moby) {
    CrankVars *crank_vars = moby->pv;
    CrankPlayer *player;

    if (crank_vars == 0) {
        moby->fF8 = angle_add(moby->fF8, 0.12566371f);
        return;
    }
    player = 0;
    if (crank_vars->player_index >= 0) {
        player = (CrankPlayer *)mp_player_table[crank_vars->player_index];
    }
    if (player != 0) {
        if ((Dec_0041B9F0(&player->b19E4) ^ 0x37) != 0) {
            crank_release_player((u8 *)moby, 1);
            return;
        }
        if ((u8)Out_0041B9F0(player)) {
            crank_release_player((u8 *)moby, 1);
            return;
        }
    }
    if (player != 0 && player->b1A14 != 0) {
        s32 a = crank_vars->f58 * 10.0f;
        s32 b = crank_vars->progress * 10.0f;
        if ((u32)(moby->state - 3) < 2 && a != b) {
            ((void (*)(void *, s32, s32, s32, f32))crank_event_send_progress)(moby, 0, 0, 250, crank_vars->progress);
        }
    }
    crank_vars->f58 = crank_vars->progress;
    if (player == 0 && crank_vars->player_index >= 0) {
        crank_vars->player_index = -1;
        if ((u32)(moby->state - 3) < 2) {
            moby_set_state(moby, 1, -1);
        }
    }
    switch (moby->state) {
    case 0:
        moby_make_guber(moby, -1, 1);
        {
            vu0_v4 a;
            vu0_v4 b;
            a = moby->pos;
            b = moby->pos;
            a.z += 0.5f;
            b.z -= 0.5f;
            if (coll_line(&a, &b, 0x12, moby, 0)) {
                moby->pos = coll_line_hit_point;
                moby->pos.z -= 0.3f;
            }
        }
        crank_vars->rest_z = moby->pos.z;
        moby->pos.z = crank_vars->rest_z;
        crank_vars->wC = 0;
        crank_vars->f4 = crank_vars->progress;
        moby_set_state(moby, 1, -1);
        qzero(&crank_vars->v40);
        crank_vars->w5C = -1;
        crank_vars->player_index = -1;
        break;
    case 1: {
        s32 i;
        if (moby->pos.z < crank_vars->rest_z) {
            moby->pos.z = moby->pos.z + 0.060000002f;
        }
        if (moby->pos.z > crank_vars->rest_z) {
            moby->pos.z = crank_vars->rest_z;
        }
        for (i = 0; i < 8; i++) {
            f32 ang;
            f32 dz;
            f32 dist;
            s32 button_pressed;
            player = (CrankPlayer *)mp_player_table[i];
            if (player == 0 || player->b1A14 == 0) {
                continue;
            }
            if ((Dec_0041B9F0(&player->b19E4) ^ 0x31) == 0 || player->w254C != 0) {
                continue;
            }
            if ((Dec_0041B9F0(&player->b19E6) ^ 0x14) == 0 || player->w251C != 0) {
                continue;
            }
            ang = angle_between(player->fB8, fast_atan2(moby->pos.x - player->pos.x, moby->pos.y - player->pos.y));
            dz = fabs_asm(player->pos.z - 0.3f - moby->pos.z);
            button_pressed = pad_pressed_within(0x80, 10, 0, player->w2534);
            dist = vec_distance_xy(&moby->pos, &player->pos);
            if (dist < 3.0f && player->b46A == 0) {
                if (ang < 1.9198622f && dz < 0.2f && crank_vars->w14 >= 0x4C && player->w478 == 10 && player->w450 != 0 &&
                    button_pressed != 0 && moby->pos.z == crank_vars->rest_z) {
                    s32 clear = 1;
                    s32 j;
                    crank_vars->f54 = 0.0f;
                    for (j = 0; j < 8; j++) {
                        CrankPlayer *other_player = (CrankPlayer *)mp_player_table[j];
                        if (other_player == 0 || other_player == player || other_player->team == player->team) {
                            continue;
                        }
                        if ((Dec_0041B9F0(&other_player->b19E6) ^ 0x14) == 0) {
                            continue;
                        }
                        if (vec_distance(&moby->pos, &other_player->pos) < 4.5f) {
                            clear = 0;
                            break;
                        }
                    }
                    if (clear) {
                        if (pickup_contents_event_pending(moby) == 0) {
                            crank_event_send_grab(moby, i);
                        }
                        break;
                    }
                } else {
                    if (dist < 3.0f && ang < 1.9198622f && dz < 0.2f) {
                    }
                    if (dist < 3.0f && ang < 1.9198622f) {
                    }
                }
            }
        }
        if (crank_vars->player_index == -1) {
            crank_vars->w14++;
        }
        break;
    }
    case 3: {
        if (player->b1A14 == 0) {
            if ((Dec_0041B9F0(&player->b19E4) ^ 0x37) != 0) {
                player->vt->fn34(player, 0x37, 1, 0, 1);
            }
        }
        {
            vu0_v4 dir;
            vu0_v4 step;
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 back_distance;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 speed_change;
            f32 t;
            s32 k;

            player->w->h34 |= 0x8000;
            rot = (vu0_v4){0.0f, 0.0f, player->f23B8, 0.0f};
            qzero(&dir);
            if (player->b1A14 != 0) {
                rot.z = player->h->f18;
            }
            yaw = fast_atan2(moby->pos.x - player->pos.x, moby->pos.y - player->pos.y);
            if ((pad_pressed_within(0x80, 6, 0, player->w2534) && player->w2F0 >= 0x33) ||
                vec_distance_xy(&moby->pos, &player->pos) >= 4.0f || (u8)Out_0041B9F0(player)) {
                if (player->b1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    if (crank_vars->w34 != 0 && crank_vars->progress == 1.0f) {
                        moby_set_state(moby, 5, -1);
                    } else {
                        moby_set_state(moby, 1, -1);
                    }
                    return;
                }
            }
            if (crank_vars->progress != 1.0f) {
                dir.x = -player->f110;
                dir.y = -player->f114;
            }
            len = vec_length_xy(&dir);
            if (1.0f < len) {
                divide_vector_xyz(&dir, &dir, len);
            }
            matrix_from_angles(mat, &rot);
            vec4_transform(&dir, &dir, mat);
            fwd.x = fast_cos(player->w->fF8);
            fwd.y = fast_sin(player->w->fF8);
            fwd.z = 0.0f;
            speed_change = vec3_dot(&crank_vars->v40, &dir) - crank_vars->f1C;
            if (0.0022f < speed_change) {
                speed_change = 0.0022f;
            }
            if (speed_change < -0.0022f) {
                speed_change = -0.0022f;
            }
            crank_vars->v40 = dir;
            crank_vars->f1C = crank_vars->f1C + speed_change;
            if (0.07400001f < crank_vars->f1C) {
                crank_vars->f1C = 0.07400001f;
            }
            if (crank_vars->f1C < 0.0f) {
                crank_vars->f1C = 0.0f;
            }
            if (fabs_asm(crank_vars->f1C) < 0.00055f) {
                crank_vars->f1C = 0.0f;
            }
            vec_set_length(&step, &fwd, crank_vars->f1C);
            if (player->w618 & 2) {
                if (player->w->b43 == 0x33) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 6.0f);
                }
            }
            if (player->w->b43 != 0x33 && player->w61C == 0) {
                if (player->w->b42 == 0x30 && fabs_asm(crank_vars->f1C) == 0.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                } else if (player->w->b42 == 0x2F) {
                    if (0.0f < crank_vars->f1C && crank_vars->progress != 1.0f) {
                        hero_anim_set_mp(player, 0x30, 0, 0, 12.0f);
                    }
                } else if (player->w->b42 == 0x30 && 0.044400007f < crank_vars->f1C) {
                    hero_anim_set_mp(player, 0x31, 0, 0, 12.0f);
                } else if (player->w->b42 == 0x31 && crank_vars->f1C < 0.029600004f) {
                    hero_anim_set_mp(player, 0x30, 0, 0, 13.0f);
                } else if (crank_vars->progress == 1.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                }
            }
            z = player->pos.z;
            vec_add_ba(&player->pos, &player->pos, &step);
            ang = fast_atan2(moby->pos.x - player->pos.x, moby->pos.y - player->pos.y);
            step.x = fast_cos(ang) * -1.05f;
            step.y = fast_sin(ang) * -1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &moby->pos, &step);
                vec_sub_ab(&off, &tgt, &player->pos);
                off.z = 0.0f;
                back_distance = -vec_length_xy(&off);
                game_spring(&back_distance, 0.0f, 0.0216f, 0.43200004f, 0.14000002f, &crank_vars->f54);
                vec_set_length(&off, &off, crank_vars->f54);
                vec_add_ba(&player->pos, &player->pos, &off);
            }
            player->pos.z = z;
            player->fFD0 = angle_add(1.5707964f, ang);
            StepAngleTowardTarget(&player->fB8, player->fFD0, 0.12566371f, 0);
            crank_vars->f24 = crank_vars->f24 + 0.00392f;
            player->pos.z = player->pos.z - (crank_vars->f24 - 2.0f);
            {
                f32 floor_z = raycast_down_height_front(&player->pos, 0, 0, 0.5f);
                player->pos.z = player->pos.z - 2.0f;
                if (player->pos.z < floor_z) {
                    player->pos.z = floor_z;
                    crank_vars->f24 = 0.0f;
                }
            }
            if (player->w->b43 != 0x33) {
                t = angle_add(-0.2617994f, ang);
                StepAngleTowardTarget(&moby->fF8, t, 0.06283186f, 0);
                if (1.0471976f < angle_sub(moby->fF8, t)) {
                    moby->fF8 = angle_sub(moby->fF8, 1.0471976f);
                } else if (angle_sub(moby->fF8, t) < -1.0471976f) {
                    moby->fF8 = angle_add(moby->fF8, 1.0471976f);
                }
            }
            crank_vars->f18 = crank_vars->f18 + angle_between(ang, yaw);
            crank_vars->progress = crank_vars->f18 / (crank_vars->turns_needed * 6.2831855f);
            if (1.0f < crank_vars->progress) {
                crank_vars->progress = 1.0f;
            }
            if (crank_vars->progress < 0.0f) {
                crank_vars->progress = 0.0f;
            }
            if (player->b1A14 == 0) {
                if (crank_vars->progress == 1.0f) {
                    crank_vars->progress = 0.999f;
                } else if (crank_vars->progress == 0.0f) {
                    crank_vars->progress = 0.001f;
                }
            }
            player->vt->fn30(player);
            if (crank_vars->progress == 1.0f) {
                crank_vars->w5C = crank_vars->player_index;
                moby->h96++;
                k = 0x78;
                if (crank_vars->w34 == 0) {
                    k = 0;
                }
                if (((k + 0x3C) * 5 + 2) / 6 < moby->h96 && player->b1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    if (crank_vars->w34 != 0) {
                        moby_set_state(moby, 5, -1);
                    } else {
                        moby_set_state(moby, 1, -1);
                    }
                }
            }
        }
        break;
    }
    case 4: {
        if (player->b1A14 == 0) {
            if ((Dec_0041B9F0(&player->b19E4) ^ 0x37) != 0) {
                player->vt->fn34(player, 0x37, 1, 0, 1);
            }
        }
        {
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 dir;
            vu0_v4 step;
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 back_distance;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 speed_change;
            f32 t;
            s32 k;

            rot = (vu0_v4){0.0f, 0.0f, player->f23B8, 0.0f};
            qzero(&dir);
            if (player->b1A14 != 0) {
                rot.z = player->h->f18;
            }
            yaw = angle_add(fast_atan2(moby->pos.x - player->pos.x, moby->pos.y - player->pos.y), 3.1415927f);
            if ((pad_pressed_within(0x80, 6, 0, player->w2534) && player->w2F0 >= 0x33) ||
                vec_distance_xy(&moby->pos, &player->pos) >= 4.0f || (u8)Out_0041B9F0(player)) {
                if (player->b1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    moby_set_state(moby, 1, -1);
                    return;
                }
            }
            if (0.0f < crank_vars->progress) {
                dir.x = player->f110;
                dir.y = player->f114;
            }
            len = vec_length_xy(&dir);
            if (1.0f < len) {
                divide_vector_xyz(&dir, &dir, len);
            }
            matrix_from_angles(mat, &rot);
            vec4_transform(&dir, &dir, mat);
            fwd.x = fast_cos(player->w->fF8);
            fwd.y = fast_sin(player->w->fF8);
            fwd.z = 0.0f;
            speed_change = vec3_dot(&crank_vars->v40, &dir) - crank_vars->f1C;
            if (0.0022f < speed_change) {
                speed_change = 0.0022f;
            }
            if (speed_change < -0.0022f) {
                speed_change = -0.0022f;
            }
            crank_vars->v40 = dir;
            crank_vars->f1C = crank_vars->f1C + speed_change;
            if (0.07400001f < crank_vars->f1C) {
                crank_vars->f1C = 0.07400001f;
            }
            if (crank_vars->f1C < 0.0f) {
                crank_vars->f1C = 0.0f;
            }
            if (fabs_asm(crank_vars->f1C) < 0.00055f) {
                crank_vars->f1C = 0.0f;
            }
            vec_set_length(&step, &fwd, crank_vars->f1C);
            if (player->w618 & 2) {
                if (player->w->b43 == 0x33) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 6.0f);
                }
            }
            if (player->w->b43 != 0x33 && player->w61C == 0) {
                if (player->w->b42 == 0x30 && fabs_asm(crank_vars->f1C) == 0.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                } else if (player->w->b42 == 0x2F) {
                    if (0.0f < crank_vars->f1C && 0.0f < crank_vars->progress) {
                        hero_anim_set_mp(player, 0x30, 0, 0, 12.0f);
                    }
                } else if (player->w->b42 == 0x30 && 0.044400007f < crank_vars->f1C) {
                    hero_anim_set_mp(player, 0x31, 0, 0, 12.0f);
                } else if (player->w->b42 == 0x31 && crank_vars->f1C < 0.029600004f) {
                    hero_anim_set_mp(player, 0x30, 0, 0, 13.0f);
                } else if (crank_vars->progress == 0.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                }
            }
            z = player->pos.z;
            vec_add_ba(&player->pos, &player->pos, &step);
            ang = angle_add(fast_atan2(moby->pos.x - player->pos.x, moby->pos.y - player->pos.y), 3.1415927f);
            step.x = fast_cos(ang) * 1.05f;
            step.y = fast_sin(ang) * 1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &moby->pos, &step);
                vec_sub_ab(&off, &tgt, &player->pos);
                off.z = 0.0f;
                back_distance = -vec_length_xy(&off);
                game_spring(&back_distance, 0.0f, 0.0216f, 0.43200004f, 0.14000002f, &crank_vars->f54);
                vec_set_length(&off, &off, crank_vars->f54);
                vec_add_ba(&player->pos, &player->pos, &off);
            }
            player->pos.z = z;
            player->fFD0 = angle_add(1.5707964f, ang);
            StepAngleTowardTarget(&player->fB8, player->fFD0, 0.12566371f, 0);
            crank_vars->f24 = crank_vars->f24 + 0.00392f;
            player->pos.z = player->pos.z - (crank_vars->f24 - 2.0f);
            {
                f32 floor_z = raycast_down_height_front(&player->pos, 0, 0, 0.5f);
                player->pos.z = player->pos.z - 2.0f;
                if (player->pos.z < floor_z) {
                    player->pos.z = floor_z;
                    crank_vars->f24 = 0.0f;
                }
            }
            if (player->w->b43 != 0x33) {
                t = angle_add(0.2617994f, ang);
                StepAngleTowardTarget(&moby->fF8, t, 0.06283186f, 0);
                if (1.0471976f < angle_sub(moby->fF8, t)) {
                    moby->fF8 = angle_sub(moby->fF8, 1.0471976f);
                } else if (angle_sub(moby->fF8, t) < -1.0471976f) {
                    moby->fF8 = angle_add(moby->fF8, 1.0471976f);
                }
            }
            crank_vars->f18 = crank_vars->f18 - angle_between(ang, yaw);
            crank_vars->progress = crank_vars->f18 / (crank_vars->turns_needed * 6.2831855f);
            if (1.0f < crank_vars->progress) {
                crank_vars->progress = 1.0f;
            }
            if (crank_vars->progress < 0.0f) {
                crank_vars->progress = 0.0f;
            }
            if (player->b1A14 == 0) {
                if (crank_vars->progress == 1.0f) {
                    crank_vars->progress = 0.999f;
                } else if (crank_vars->progress == 0.0f) {
                    crank_vars->progress = 0.001f;
                }
            }
            player->vt->fn30(player);
            if (crank_vars->progress == 0.0f) {
                moby->h96++;
                k = 0x78;
                if (crank_vars->w34 == 0) {
                    k = 0;
                }
                crank_vars->w5C = crank_vars->player_index;
                if (moby->h96 >= ((k + 0x3C) * 5 + 2) / 6 && player->b1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    }
    case 5: {
        f32 lo = crank_vars->rest_z - 0.5f;
        if (lo < moby->pos.z) {
            moby->pos.z = moby->pos.z - 0.060000002f;
        }
        if (moby->pos.z < lo) {
            moby->pos.z = lo;
        }
        crank_release_player((u8 *)moby, 0);
        break;
    }
    }
}
/* localdecomp:end func_L40_0041B9F0 */
