#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L40_0041B2D0 */


typedef struct {
    f32 progress;
    f32 progress2;
    s32 progress_time;
    s32 claim_progress;
    u8 pad10[4];
    s32 unk_14;
    f32 turned_angle;
    u8 pad1C[4];
    s32 cuboid_index;
    s32 fall_speed;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    s32 unk_34;
    u8 pad38[0x18];
    s32 holder_index;
    u8 pad54[8];
    s32 unk_5C;
} CrankVars;


extern struct MpPlayerTable *mp_player_table[8] __attribute__((section(".sdata")));
extern u8 mp_game_cameras[];
extern u8 *level_cuboids_l40;
extern void guber_event_read(void *, void *, s32);
extern void crank_release_player(void *, s32);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void camera_class5_set_floats(s32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/*
 * Handles the crank's guber events. Kind 1 is a grab: with players claiming at once, the one with
 * the larger progress wins (ties go to the lower id), the loser is released
 * (crank_release_player); the winner goes to state 3 (or 4 when it turns the other way), the
 * camera locks on it and it enters its crank state 0x37. Kind 0 carries the progress (a float), a
 * force flag, a value and a release byte.
 * @param moby the crank
 * @param event the event.
 */
void crank_net_event(struct Moby *moby, SMsg *event) {
    CrankVars *crank_vars;
    s32 event_kind;
    struct MpPlayerTable *player;
    s32 take_it;
    u8 release;
    s32 player_index;
    s32 claim_progress;
    f32 progress;
    s32 force;
    s32 value;

    event_kind = event->unk_00 & 0xF;
    crank_vars = moby->pvar;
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
            crank_vars->unk_14 = 0;
            crank_vars->holder_index = player->unk_2544;
            ((CrankNetEventView *)player->unk_14)->fn34(player, 0x37, 1, 1, 1);
            moby->update_dist = 0xFF;
            if (player->unk_1A14) {
                camera_scripted_set_mp(player->player, mp_game_cameras + player->player * 0x460, mp_game_cameras + player->player * 0x460 + 0x10, 3, 0x96, 0);
                camera_scripted_set_angles(player->player, level_cuboids_l40 + crank_vars->cuboid_index * 128 + 0x70);
                camera_scripted_set_position(player->player, level_cuboids_l40 + crank_vars->cuboid_index * 128 + 0x30);
                camera_class5_set_floats(player->player, crank_vars->unk_28, crank_vars->unk_2C);
            }
            if (crank_vars->unk_34 == 0) {
                moby_set_state(moby, 3, -1);
                if (player->unk_2558->unk_04->unk_40 == 0) {
                    moby_set_state(moby, 4, -1);
                }
            } else {
                moby_set_state(moby, 3, -1);
            }
            crank_vars->fall_speed = 0;
            crank_vars->turned_angle = crank_vars->progress * (crank_vars->unk_30 * 6.28318548f);
        } else {
            moby->update_dist = 0x20;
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
        if (crank_vars->progress_time < (s32)(event->unk_04 + (event->unk_00 >> 13))) {
            struct MpPlayerTable *holder = 0;
            if (crank_vars->holder_index >= 0) {
                holder = mp_player_table[crank_vars->holder_index];
            }
            if (force != 0 || holder == 0 || holder->unk_1A14 == 0) {
                crank_vars->progress = progress;
            }
            crank_vars->progress_time = event->unk_04 + (event->unk_00 >> 13);
            crank_vars->progress2 = progress;
            if (crank_vars->progress == 0.0f || crank_vars->progress == 1.0f) {
                crank_vars->unk_5C = value;
            }
            if (crank_vars->unk_34 != 0 && force != 0) {
                if (crank_vars->progress == 1.0f) {
                    moby_set_state(moby, 5, -1);
                } else if (moby->state == 5) {
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_0041B2D0 */
