#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0041B2D0 */
typedef struct {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} SVt_0041B2D0;

typedef struct {
    u8 pad0[0x40];
    s32 w40;
} SC_0041B2D0;

typedef struct {
    u8 pad0[4];
    SC_0041B2D0 *c;
} SB_0041B2D0;

typedef struct {
    u8 pad0[0x14];
    SVt_0041B2D0 *vt;
    u8 pad18[0x1A14 - 0x18];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x2544 - 0x24CA];
    s32 w2544;
    u8 pad2548[0x10];
    SB_0041B2D0 *p2558;
} CrankPlayer;

typedef struct {
    f32 progress;
    f32 f4;
    s32 progress_time;
    s32 claim_progress;
    u8 pad10[4];
    s32 w14;
    f32 f18;
    u8 pad1C[4];
    s32 w20;
    s32 w24;
    f32 f28;
    f32 f2C;
    f32 f30;
    s32 w34;
    u8 pad38[0x18];
    s32 holder_index;
    u8 pad54[8];
    s32 w5C;
} CrankVars;

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31[0x37];
    CrankVars *vars;
} CrankMoby;

typedef struct {
    u32 w0;
    s32 w4;
} SMsg_0041B2D0;

extern CrankPlayer *mp_player_table[8] __attribute__((section(".sdata")));
extern u8 mp_game_cameras[];
extern u8 *level_cuboids_l40;
extern void guber_event_read(void *, void *, s32);
extern void crank_release_player(void *, s32);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void func_L04_003FDBF0(s32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* crank_net_event: handles the crank's guber events. Kind 1 is a grab: with players claiming at once, the one with the larger progress wins (ties go to the lower id), the loser is released (crank_release_player);
 * the winner goes to state 3 (or 4 when it turns the other way), the camera locks on it and it enters its crank state 0x37. Kind 0 carries the progress (a float), a force flag, a value and a release byte.
 * @param moby the crank
 * @param event the event */
void crank_net_event(CrankMoby *moby, SMsg_0041B2D0 *event) {
    CrankVars *crank_vars;
    s32 event_kind;
    CrankPlayer *player;
    s32 take_it;
    u8 release;
    s32 player_index;
    s32 claim_progress;
    f32 progress;
    s32 force;
    s32 value;

    event_kind = event->w0 & 0xF;
    crank_vars = moby->vars;
    switch (event_kind) {
    case 1:
        guber_event_read(event, &player_index, 4);
        guber_event_read(event, &claim_progress, 4);
        if (player_index == -1) {
            if (claim_progress > crank_vars->claim_progress) {
                crank_vars->claim_progress = claim_progress;
                crank_release_player(moby, 0);
            }
            break;
        }
        take_it = 0;
        if (crank_vars->holder_index == -1) {
            take_it = 1;
        } else if (crank_vars->holder_index != player_index) {
            if (claim_progress > crank_vars->claim_progress) {
                take_it = 1;
            } else if (claim_progress == crank_vars->claim_progress && player_index < crank_vars->holder_index) {
                take_it = 1;
            }
            if (take_it) {
                crank_release_player(moby, 0);
            }
        }
        player = mp_player_table[player_index];
        if (take_it && player != 0) {
            crank_vars->claim_progress = claim_progress;
            crank_vars->w14 = 0;
            crank_vars->holder_index = player->w2544;
            player->vt->fn34(player, 0x37, 1, 1, 1);
            moby->b30 = 0xFF;
            if (player->b1A14) {
                camera_scripted_set_mp(player->b24C9, mp_game_cameras + player->b24C9 * 0x460, mp_game_cameras + player->b24C9 * 0x460 + 0x10, 3, 0x96, 0);
                camera_scripted_set_angles(player->b24C9, level_cuboids_l40 + crank_vars->w20 * 128 + 0x70);
                camera_scripted_set_position(player->b24C9, level_cuboids_l40 + crank_vars->w20 * 128 + 0x30);
                func_L04_003FDBF0(player->b24C9, crank_vars->f28, crank_vars->f2C);
            }
            if (crank_vars->w34 == 0) {
                moby_set_state(moby, 3, -1);
                if (player->p2558->c->w40 == 0) {
                    moby_set_state(moby, 4, -1);
                }
            } else {
                moby_set_state(moby, 3, -1);
            }
            crank_vars->w24 = 0;
            crank_vars->f18 = crank_vars->progress * (crank_vars->f30 * 6.28318548f);
        } else {
            moby->b30 = 0x20;
        }
        break;
    case 0:
        guber_event_read(event, &progress, 4);
        guber_event_read(event, &force, 4);
        guber_event_read(event, &value, 4);
        guber_event_read(event, &release, 1);
        if (release) {
            crank_release_player(moby, 0);
        }
        if (crank_vars->progress_time < (s32)(event->w4 + (event->w0 >> 13))) {
            CrankPlayer *holder = 0;
            if (crank_vars->holder_index >= 0) {
                holder = mp_player_table[crank_vars->holder_index];
            }
            if (force != 0 || holder == 0 || holder->b1A14 == 0) {
                crank_vars->progress = progress;
            }
            crank_vars->progress_time = event->w4 + (event->w0 >> 13);
            crank_vars->f4 = progress;
            if (crank_vars->progress == 0.0f || crank_vars->progress == 1.0f) {
                crank_vars->w5C = value;
            }
            if (crank_vars->w34 != 0 && force != 0) {
                if (crank_vars->progress == 1.0f) {
                    moby_set_state(moby, 5, -1);
                } else if (moby->b20 == 5) {
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_0041B2D0 */
