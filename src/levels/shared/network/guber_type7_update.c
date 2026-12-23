#include "common.h"

/* declared by functions of L39_0066C808.c, which this file was cut from */
typedef struct {
    u8 pad0[52];
    u16 unk34;
} Src669F78;
typedef struct {
    u8 pad0[8];
    s32 unk8;
} Info669F78;
extern Info669F78 *func_L39_005C1018(Src669F78 *);

/* localdecomp:start func_L39_0066CDD0 */
typedef struct { u8 p0[8]; s32 w8; u8 pC[0xC]; Src669F78 *moby; u8 p1C[4]; void (*hook)(Src669F78 *); s32 timer; u8 p28[4]; u8 elect; u8 p2D[3]; s32 last_send_time; u8 p34[0x10]; s32 decider; s32 controller; s32 previous_controller; u8 p50; u8 sequence; } O_0066CDD0;
typedef struct { u8 p0[8]; s32 w8; u8 pC[0x11C]; s32 w128; } G_0066CDD0;
typedef struct { u8 p0[0x14]; void (*fn14)(Src669F78 *, s32); } V_0066CDD0;
extern s32 D_001A5CD0[];
extern s32 D_001A5DF8[];
extern s32 D_L39_00246334;
__asm__(".extern D_L39_00246334, 4");
__asm__(".extern D_L39_00246338, 4");
extern f32 D_L39_00246338;
extern s32 *D_L39_00241120;
extern s32 D_L39_0024112C;
extern Info669F78 *func_L39_005C1018(Src669F78 *);
extern s32 func_L39_0066CB78(void *);
extern s32 func_L39_0066D028(void *, f32 *, f32 *);
extern void func_L39_0066DA90(s32 *, s32, u8, u8);
extern void func_L39_0066DB50(s32 *, s32, u8, u8);
extern void func_L39_0066DC28(s32 *, u8, u8);
/* Per-frame update of a type-7 guber: runs its timed class callback and hook, and on the
   deciding console picks which client should control it from player distances, sending grant,
   release or hand-over events. A hand-over needs the new player to be clearly closer. */
void func_L39_0066CDD0(O_0066CDD0 *guber) {
    f32 distances[2];
    s32 best_client;
    s32 my_turn;
    s32 *net_state;
    if (guber->moby == 0) return;
    if (guber->timer >= 0 && guber->timer <= D_001A5DF8[0]) {
        guber->timer = -1;
        ((V_0066CDD0 *)func_L39_005C1018(guber->moby))->fn14(guber->moby, 0);
    }
    if (guber->hook != 0) guber->hook(guber->moby);
    if (guber->elect == 0) return;
    if (guber->w8 == 2) return;
    net_state = D_001A5CD0;
    if (!(D_L39_00246334 + 3000 < net_state[0x128 / 4])) return;
    if (guber->decider == -1) guber->decider = func_L39_0066CB78(guber);
    my_turn = 1;
    if (*D_L39_00241120 >= 3) { s32 t = ((s32)guber->moby >> 8 ^ D_L39_0024112C) & 0xF; my_turn = t == 0; }
    if (!my_turn) return;
    if (guber->decider != net_state[2]) return;
    if (guber->last_send_time + 3000 >= net_state[0x128 / 4] && guber->controller != -1) return;
    best_client = func_L39_0066D028(guber, &distances[0], &distances[1]);
    if (guber->controller == -1) {
        if (best_client != -1) {
            func_L39_0066DA90((s32 *)guber, best_client, guber->sequence, ((u8 *)net_state)[8]);
            guber->previous_controller = -1;
            guber->controller = best_client;
            guber->sequence++;
            return;
        }
    } else if (best_client == -1) {
        func_L39_0066DC28((s32 *)guber, guber->sequence, ((u8 *)net_state)[8]);
        guber->controller = best_client;
        guber->previous_controller = -1;
        guber->sequence++;
        return;
    }
    if (guber->controller == best_client) return;
    if (guber->controller == -1) return;
    if (best_client == -1) return;
    if (distances[1] > D_L39_00246338 && (distances[0] < D_L39_00246338 || distances[0] < distances[1] * 0.5f)) {
        s32 previous;
        u8 *state_bytes = (u8 *)D_001A5CD0;
        func_L39_0066DB50((s32 *)guber, best_client, guber->sequence, state_bytes[8]);
        previous = guber->controller;
        guber->controller = best_client;
        guber->previous_controller = previous;
        guber->sequence = guber->sequence + 1;
    }
}
/* localdecomp:end func_L39_0066CDD0 */

/* localdecomp:start func_L39_0066D028 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[0x30 - 0x20];
    u8 unk30;
    u8 pad31[0xBE - 0x31];
    u8 unkBE;
} Cfg_0066D028;

typedef struct {
    u8 pad0[0x18];
    Cfg_0066D028 *unk18;
    u8 pad1C[0x48 - 0x1C];
    s32 unk48;
} Obj_0066D028;

typedef struct {
    s32 w0;
    s32 w4;
} Lnk_0066D028;

typedef struct {
    u8 pad0[0xA0];
    f32 pos[4];
    u8 padB0[0x19E4 - 0xB0];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x2528 - 0x19E7];
    s32 w2528;
    u8 pad252C[0x2548 - 0x252C];
    s32 w2548;
    u8 pad254C[0x2558 - 0x254C];
    Lnk_0066D028 *p2558;
} Pl_0066D028;

extern Pl_0066D028 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern u8 D_L39_004997E0[];
extern f32 func_L01_0040E548(void *, void *);
extern f32 D_L39_0024633C;
extern f32 D_L39_00246340;
extern f32 D_L39_00246344;
__asm__(".extern D_L39_0024633C, 4");
__asm__(".extern D_L39_00246340, 4");
__asm__(".extern D_L39_00246344, 4");

typedef union Buf_0066D028 {
    u8 b[8];
    u32 w[2];
} Buf_0066D028;

/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ s32 get_state_0066D028(u8 *q) {
    Buf_0066D028 buf;
    u8 *out;
    s32 m;
    s32 k;
    s32 n;
    s32 j;
    long t;

    t = *q;
    if (t == 0) {
        return 0;
    }
    n = *q;
    m = n + 1;
    k = ((u32)q - n) & 7;
    out = buf.b;
    for (j = 0; j < 40; j += 5) {
        *out++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns the client index of player n when he exists, his encrypted state is not 0x92 and his
   client record is connected, else -1. */
static __inline__ s32 get_team_0066D028(s32 player_index) {
    Pl_0066D028 *player;
    s32 state;
    s16 eligible;

    if ((u32)player_index < 8 && D_L39_0024CE20[player_index] != 0) {
        eligible = 0;
        player = D_L39_0024CE20[player_index];
        state = get_state_0066D028(&player->b19E4);
        if ((state ^ 0x92) != 0) {
            if (player->p2558 != 0) {
                if (player->p2558->w4 != 0) {
                    eligible++;
                }
            }
        }
        if ((u8)eligible) {
            return D_L39_0024CE20[player_index]->p2558->w0;
        }
    }
    return -1;
}

/* Finds the player who should control the guber: the closest within its range (moby byte +0x30,
   255 meaning 1024), with penalties added for team, hero state 0x14 and riding a vehicle. Writes
   the best distance to *a and the current controller's to *b, and returns the winner's client
   index or -1. */
s32 func_L39_0066D028(void *guber, f32 *best_dist, f32 *current_dist) {
    Obj_0066D028 *self = guber;
    s32 best = -1;
    s32 i;
    Pl_0066D028 *p;
    f32 range;
    f32 range_sq;
    f32 score;
    f32 dist_sq;
    f32 length;
    s32 x;
    s16 flag;

    range = self->unk18->unk30;
    if (self->unk18->unk30 == 0xFF) {
        range = 1024.0f;
    }
    range_sq = range * range;
    *best_dist = range + 1.0f;
    *current_dist = range + 1.0f;
    for (i = 0; i < 8; i++) {
        p = D_L39_0024CE20[i];
        if (p == 0) {
            continue;
        }
        dist_sq = func_L01_0040E548(p->pos, self->unk18->pos);
        if (dist_sq < range_sq) {
            length = sqrt_asm(dist_sq);
            score = length;
            if (p->w2548 == 0 && (self->unk18->unkBE & 0x10)) {
                score += D_L39_0024633C;
            } else if (p->w2548 == 1 && (self->unk18->unkBE & 8)) {
                score = length + D_L39_0024633C;
            }
            x = get_state_0066D028(&p->b19E6);
            if ((x ^ 0x14) == 0) {
                score += D_L39_00246340;
            }
            if (p->w2528 != 0) {
                score += D_L39_00246344;
            }
            if (range < score) {
                score = range;
            }
            if (i == self->unk48) {
                *current_dist = score;
            }
            if (score < *best_dist) {
                *best_dist = score;
                best = i;
            }
        }
    }
    best = get_team_0066D028(best);
    return best;
}
/* localdecomp:end func_L39_0066D028 */
