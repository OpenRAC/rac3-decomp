#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_0041D8F0 */
extern u8 *moby_array;
extern s32 *team_code_table __attribute__((section(".data")));
extern s32 pickup_take_event_pending(s32);
extern void moby_guber_send_two_words(s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
} NodeCrankPollCrankVars;


typedef struct {
    /* 0x00 */ u8 pad_00[0xA8];
    /* 0xA8 */ s32 unk_A8;
} NodeCrankPollTeamCodeTable;


/*
 * The node's check of its crank (the moby whose index is at pVar +0x3C): when the crank's progress
 * is exactly 0.0 or 1.0 and that team is not already the node's owner in the table, and no capture
 * event is queued, calls `moby_guber_send_two_words` to start the capture for team 0 or 1 by the
 * player that finished the crank (crank pVar +0x5C). Does nothing for skip != 0 or a node in a
 * non-zero state.
 * @param moby the node
 * @param skip non-zero to do nothing
 * @return 0.
 */
s32 node_crank_poll(struct Moby *moby, s32 skip) {
    struct NodeCrankPollVars *vars = moby->pvar;
    s32 crank_index;
    NodeCrankPollCrankVars *crank_vars;
    f32 progress;
    s32 team;

    if (skip != 0) {
        return 0;
    }
    if (vars->unk_20 != 0) {
        return 0;
    }
    crank_index = vars->crank_index;
    if (crank_index >= 0) {
        crank_vars = *(u8 **)&((struct Moby *)(moby_array + (crank_index << 8)))->pvar;
        progress = *(f32 *)crank_vars;
        if (progress == 1.0f || progress == 0.0f) {
            team = 0;
            if (progress == 1.0f) {
                team = 1;
            }
            if (((NodeCrankPollTeamCodeTable *)((u8 *)team_code_table + (vars->unk_2C << 2)))->unk_A8 == team) {
                return 0;
            }
            if (pickup_take_event_pending((s32)moby) != 0) {
                return 0;
            }
            moby_guber_send_two_words((s32)moby, team, crank_vars->unk_5C);
        } else {
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_0041D8F0 */
