#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern MobyClassGuberInfo *moby_class_interface(struct Moby *);

/* localdecomp:start func_L39_0066CDD0 */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0xC];
    /* 0x18 */ struct Moby *moby;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ void (*hook)(struct Moby *);
    /* 0x24 */ s32 timer;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ u8 elect;
    /* 0x2D */ u8 unk_2D[3];
    /* 0x30 */ s32 last_send_time;
    /* 0x34 */ u8 unk_34[0x10];
    /* 0x44 */ s32 decider;
    /* 0x48 */ s32 controller;
    /* 0x4C */ s32 previous_controller;
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 sequence;
} Type7Guber;
extern s32 mp_network_state[];
extern s32 net_time[];
extern s32 guber_type7_client_left_time;
__asm__(".extern D_L39_00246334, 4");
__asm__(".extern D_L39_00246338, 4");
extern f32 guber_type7_hand_over_distance;
extern s32 *mp_local_player_count;
extern s32 frame_count_mp;
extern s32 guber_type7_elect_client(void *);
extern s32 guber_type7_find_controller(void *, f32 *, f32 *);
extern void guber_type7_send_grant(s32 *, s32, u8, u8);
extern void guber_type7_send_hand_over(s32 *, s32, u8, u8);
extern void guber_type7_send_release(s32 *, u8, u8);
/* Per-frame update of a type-7 guber: runs its timed class callback and hook, and on the
   deciding console picks which client should control it from player distances, sending grant,
   release or hand-over events. A hand-over needs the new player to be clearly closer. */
void guber_type7_update(Type7Guber *guber) {
    f32 distances[2];
    s32 best_client;
    s32 my_turn;
    struct MpNetworkState *net_state;
    if (guber->moby == 0) return;
    if (guber->timer >= 0 && guber->timer <= net_time[0]) {
        guber->timer = -1;
        ((Type7ClassInterface *)moby_class_interface(guber->moby))->fn14(guber->moby, 0);
    }
    if (guber->hook != 0) guber->hook(guber->moby);
    if (guber->elect == 0) return;
    if (guber->unk_08 == 2) return;
    net_state = mp_network_state;
    if (!(guber_type7_client_left_time + 3000 < net_state->time)) return;
    if (guber->decider == -1) guber->decider = guber_type7_elect_client(guber);
    my_turn = 1;
    if (*mp_local_player_count >= 3) { s32 t = ((s32)guber->moby >> 8 ^ frame_count_mp) & 0xF; my_turn = t == 0; }
    if (!my_turn) return;
    if (guber->decider != net_state->client) return;
    if (guber->last_send_time + 3000 >= net_state->time && guber->controller != -1) return;
    best_client = guber_type7_find_controller(guber, &distances[0], &distances[1]);
    if (guber->controller == -1) {
        if (best_client != -1) {
            guber_type7_send_grant((s32 *)guber, best_client, guber->sequence, *(u8 *)&net_state->client);
            guber->previous_controller = -1;
            guber->controller = best_client;
            guber->sequence++;
            return;
        }
    } else if (best_client == -1) {
        guber_type7_send_release((s32 *)guber, guber->sequence, *(u8 *)&net_state->client);
        guber->controller = best_client;
        guber->previous_controller = -1;
        guber->sequence++;
        return;
    }
    if (guber->controller == best_client) return;
    if (guber->controller == -1) return;
    if (best_client == -1) return;
    if (distances[1] > guber_type7_hand_over_distance && (distances[0] < guber_type7_hand_over_distance || distances[0] < distances[1] * 0.5f)) {
        s32 previous;
        struct MpNetworkState *state_bytes = (struct MpNetworkState *)mp_network_state;
        guber_type7_send_hand_over((s32 *)guber, best_client, guber->sequence, *(u8 *)&state_bytes->client);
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
    u8 range;
    u8 pad31[0xBE - 0x31];
    u8 pending_flags;
} ControllerSearchMoby;

typedef struct {
    u8 pad0[0x18];
    ControllerSearchMoby *unk_18;
    u8 pad1C[0x48 - 0x1C];
    s32 unk_48;
} ControllerSearchGuber;

typedef struct {
    s32 unk_00;
    s32 unk_04;
} ControllerPlayerLink;


extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));
extern u8 hero_value_decode_table[];
extern f32 vec_distance_squared(void *, void *);
extern f32 guber_type7_team_penalty;
extern f32 guber_type7_hero_state_penalty;
extern f32 guber_type7_vehicle_penalty;
__asm__(".extern D_L39_0024633C, 4");
__asm__(".extern D_L39_00246340, 4");
__asm__(".extern D_L39_00246344, 4");

typedef union ControllerDecodeBuf {
    u8 b[8];
    u32 w[2];
} ControllerDecodeBuf;

/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ s32 get_state_0066D028(u8 *q) {
    ControllerDecodeBuf buf;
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
        *out++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns the client index of player n when he exists, his encrypted state is not 0x92 and his
   client record is connected, else -1. */
static __inline__ s32 get_team_0066D028(s32 player_index) {
    struct MpHero *player;
    s32 state;
    s16 eligible;

    if ((u32)player_index < 8 && mp_player_objects[player_index] != 0) {
        eligible = 0;
        player = mp_player_objects[player_index];
        state = get_state_0066D028(&player->state);
        if ((state ^ 0x92) != 0) {
            if ((ControllerPlayerLink *)player->net_data != 0) {
                if (((ControllerPlayerLink *)player->net_data)->unk_04 != 0) {
                    eligible++;
                }
            }
        }
        if ((u8)eligible) {
            return ((ControllerPlayerLink *)mp_player_objects[player_index]->net_data)->unk_00;
        }
    }
    return -1;
}

/* Finds the player who should control the guber: the closest within its range (moby byte +0x30,
   255 meaning 1024), with penalties added for team, hero state 0x14 and riding a vehicle. Writes
   the best distance to *a and the current controller's to *b, and returns the winner's client
   index or -1. */
s32 guber_type7_find_controller(void *guber, f32 *best_dist, f32 *current_dist) {
    ControllerSearchGuber *self = guber;
    s32 best = -1;
    s32 i;
    struct MpHero *p;
    f32 range;
    f32 range_sq;
    f32 score;
    f32 dist_sq;
    f32 length;
    s32 x;
    s16 flag;

    range = self->unk_18->range;
    if (self->unk_18->range == 0xFF) {
        range = 1024.0f;
    }
    range_sq = range * range;
    *best_dist = range + 1.0f;
    *current_dist = range + 1.0f;
    for (i = 0; i < 8; i++) {
        p = mp_player_objects[i];
        if (p == 0) {
            continue;
        }
        dist_sq = vec_distance_squared(((f32 *)&p->position), self->unk_18->pos);
        if (dist_sq < range_sq) {
            length = sqrt_asm(dist_sq);
            score = length;
            if (p->team == 0 && (self->unk_18->pending_flags & 0x10)) {
                score += guber_type7_team_penalty;
            } else if (p->team == 1 && (self->unk_18->pending_flags & 8)) {
                score = length + guber_type7_team_penalty;
            }
            x = get_state_0066D028(&p->state_type[0]);
            if ((x ^ 0x14) == 0) {
                score += guber_type7_hero_state_penalty;
            }
            if ((s32)p->vehicle != 0) {
                score += guber_type7_vehicle_penalty;
            }
            if (range < score) {
                score = range;
            }
            if (i == self->unk_48) {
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
