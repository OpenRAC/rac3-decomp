#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/node_net_event_capture.h"


/* localdecomp:start func_L40_0041D5A8 */
typedef struct { u8 pad[0xA8]; s32 a[8]; } SiegeNodeOwners;
typedef struct { u8 pad0[0x38]; u8 b38[8]; u8 pad40[0x1F4 - 0x40]; s32 n1F4; f32 f1F8[2]; u8 pad200[0xC]; SiegeNodeOwners *p20C; } SiegeCaptureState;
typedef struct { u8 pad[0x68]; f32 *p68; u8 rest[0x94]; } NodeColumnMoby;
extern SiegeCaptureState siege_match_state;
extern s32 node_capture_counts[2];
__asm__(".extern D_L40_00249840, 16");
extern u8 *mp_match_settings_l40;
__asm__(".extern D_L40_00241640, 16");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern NodeColumnMoby *moby_array_0041D5A8;
extern s32 *local_player_count_ptr;
extern s32 net_client_index_l40[];
typedef struct { s32 a; s32 b; } NodeCaptureRecord;
typedef struct { u8 pad0[0x20]; NodeCaptureRecord w; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; u8 f40[1]; } NodeCaptureVars;
extern void guber_event_read(void *, void *, s32);
extern u8 *hero_local_get(s32);
extern void help_show_mp(void *, s32);
extern void class_sound_play_mp(s32, s32, void *, s32);
extern void node_turret_group_restore(s32, s32);
extern void node_assign_defenders(void *, s32);
extern void node_notify_linked_mobys(void *, s32, s32);
extern void node_update_colour(void *, s32);
extern void tie_follow_moby_mp(void *, void *, s32);

/* node_net_event_capture: handles a node's capture event (kind 0): the event carries the new owner team (0 Blue, 1 Red) and the capturing player slot. It bumps the team and player capture counters (`node_capture_counts`, the match table +0x38),
 * shows help 10 to the capturing team and 0x1C to the old owner, plays the capture sound (class 0x1C2F), stores the owner in the node-owner table, recomputes each team's share of nodes (when match byte +0x196 is set),
 * colours the node column (`node_notify_linked_mobys`, `node_update_colour`) and, on the console that made the capture, hands the node's linked defenders to the new team (node_assign_defenders).
 * @param moby the node
 * @param event the event being read */
void node_net_event_capture(u8 *moby, u32 *event) {
    NodeCaptureVars *vars;
    NodeCaptureRecord *last;
    s32 args[2];
    s32 sound_index;
    s32 old_team;
    s32 i;
    u8 *p;
    f32 *q;

    vars = *(NodeCaptureVars **)(moby + 0x68);
    last = &vars->w;
    if ((*event & 0xF) == 0) {
        sound_index = 1;
        old_team = -1;
        if (vars->f2C >= 0) {
            old_team = siege_match_state.p20C->a[vars->f2C];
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
            if (*(s32 *)(p + 0x2548) == args[0]) {
                help_show_mp(p, 10);
                sound_index = 2;
            } else if (*(s32 *)(p + 0x2548) == old_team) {
                help_show_mp(p, 0x1C);
            }
        }
        class_sound_play_mp(sound_index, 0x110, moby, 0x1C2F);
        if ((u32)args[1] < 8) {
            siege_match_state.b38[args[1]]++;
        }
        if (vars->f2C >= 0) {
            s32 cnt = 0;
            s32 other = 0;
            s32 k;
            s32 cur;
            siege_match_state.p20C->a[vars->f2C] = args[0];
            cur = args[0];
            for (k = 0; k < 8; k++) {
                if (siege_match_state.p20C->a[k] == cur) {
                    cnt++;
                } else if (siege_match_state.p20C->a[k] == (cur + 1) % 2) {
                    other++;
                }
            }
            if (((s8 *)mp_match_settings_l40)[0x196] != 0) {
                siege_match_state.f1F8[args[0]] = (f32)cnt / (f32)siege_match_state.n1F4;
                siege_match_state.f1F8[(args[0] + 1) % 2] = (f32)other / (f32)siege_match_state.n1F4;
            }
        }
        if (vars->f3C >= 0) {
            q = moby_array_0041D5A8[vars->f3C].p68;
            if (args[0] == 0) {
                *q = 0.0f;
            } else {
                *q = 1.0f;
            }
        }
        node_turret_group_restore(vars->f34, args[0]);
        if (vars->f38 >= 0 && ((*event >> 10) & 7) == net_client_index_l40[0]) {
            node_assign_defenders(moby_array + (vars->f38 << 8), args[0]);
        }
        node_notify_linked_mobys(moby, args[0], 0);
        node_update_colour(moby, 1);
        tie_follow_moby_mp(moby, vars->f40, -1);
    }
}
/* localdecomp:end func_L40_0041D5A8 */
