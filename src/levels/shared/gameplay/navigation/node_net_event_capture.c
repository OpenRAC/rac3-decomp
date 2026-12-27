#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/node_net_event_capture.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_match.h"


/* localdecomp:start func_L40_0041D5A8 */
extern struct SiegeMatchState siege_match_state;
extern s32 node_capture_counts[2];
__asm__(".extern D_L40_00249840, 16");
extern struct MpMatchSettings *mp_match_settings_l40;
__asm__(".extern D_L40_00241640, 16");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern struct Moby *moby_array_0041D5A8;
extern s32 *local_player_count_ptr;
extern s32 net_client_index_l40[];
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} NodeCaptureRecord;
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ NodeCaptureRecord w;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 alt_slot_team_index;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 group;
    /* 0x38 */ s32 moby_index;
    /* 0x3C */ s32 moby_index2;
    /* 0x40 */ u8 unk_40[1];
} NodeCaptureVars;
extern void guber_event_read(void *, void *, s32);
extern struct MpHero *hero_local_get(s32);
extern void help_show_mp(void *, s32);
extern void class_sound_play_mp(s32, s32, void *, s32);
extern void node_turret_group_restore(s32, s32);
extern void node_assign_defenders(void *, s32);
extern void node_notify_linked_mobys(void *, s32, s32);
extern void node_update_colour(void *, s32);
extern void tie_follow_moby_mp(void *, void *, s32);

/*
 * Handles a node's capture event (kind 0): the event carries the new owner team (0 Blue, 1 Red)
 * and the capturing player slot. It bumps the team and player capture counters
 * (`node_capture_counts`, the match table +0x38), shows help 10 to the capturing team and 0x1C to
 * the old owner, plays the capture sound (class 0x1C2F), stores the owner in the node-owner table,
 * recomputes each team's share of nodes (when match byte +0x196 is set), colours the node column
 * (`node_notify_linked_mobys`, `node_update_colour`) and, on the console that made the capture,
 * hands the node's linked defenders to the new team (node_assign_defenders).
 * @param moby the node
 * @param event the event being read.
 */
void node_net_event_capture(struct Moby *moby, u32 *event) {
    NodeCaptureVars *vars;
    NodeCaptureRecord *last;
    s32 args[2];
    s32 sound_index;
    s32 old_team;
    s32 i;
    struct MpHero *p;
    f32 *q;

    vars = moby->pvar;
    last = &vars->w;
    if ((*event & 0xF) == 0) {
        sound_index = 1;
        old_team = -1;
        if (vars->alt_slot_team_index >= 0) {
            old_team = siege_match_state.bases->alt_slot_team[vars->alt_slot_team_index];
        }
        last->a = 0;
        last->b = event[1];
        guber_event_read(event, &args[0], 4);
        guber_event_read(event, &args[1], 4);
        if ((u32)args[0] < 2) {
            node_capture_counts[args[0]]++;
        }
        for (i = 0; i < *local_player_count_ptr; i++) {
            p = hero_local_get(i);
            if (p->team == args[0]) {
                help_show_mp(p, 10);
                sound_index = 2;
            } else if (p->team == old_team) {
                help_show_mp(p, 0x1C);
            }
        }
        class_sound_play_mp(sound_index, 0x110, moby, 0x1C2F);
        if ((u32)args[1] < 8) {
            siege_match_state.unk_38[args[1]]++;
        }
        if (vars->alt_slot_team_index >= 0) {
            s32 cnt = 0;
            s32 other = 0;
            s32 k;
            s32 cur;
            siege_match_state.bases->alt_slot_team[vars->alt_slot_team_index] = args[0];
            cur = args[0];
            for (k = 0; k < 8; k++) {
                if (siege_match_state.bases->alt_slot_team[k] == cur) {
                    cnt++;
                } else if (siege_match_state.bases->alt_slot_team[k] == (cur + 1) % 2) {
                    other++;
                }
            }
            if (mp_match_settings_l40->options.variant != 0) {
                siege_match_state.unk_1F8[args[0]] = (f32)cnt / (f32)siege_match_state.unk_1F4;
                siege_match_state.unk_1F8[(args[0] + 1) % 2] = (f32)other / (f32)siege_match_state.unk_1F4;
            }
        }
        if (vars->moby_index2 >= 0) {
            q = moby_array_0041D5A8[vars->moby_index2].pvar;
            if (args[0] == 0) {
                *q = 0.0f;
            } else {
                *q = 1.0f;
            }
        }
        node_turret_group_restore(vars->group, args[0]);
        if (vars->moby_index >= 0 && ((*event >> 10) & 7) == net_client_index_l40[0]) {
            node_assign_defenders(moby_array + (vars->moby_index << 8), args[0]);
        }
        node_notify_linked_mobys(moby, args[0], 0);
        node_update_colour(moby, 1);
        tie_follow_moby_mp(moby, vars->unk_40, -1);
    }
}
/* localdecomp:end func_L40_0041D5A8 */
