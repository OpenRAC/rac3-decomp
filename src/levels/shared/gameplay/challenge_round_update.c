#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B2F80 */
extern void challenge_round_init(struct Moby *a0);
extern void challenge_advance_round(void *a0, s32 *a1);
extern s32 timer_tick(u8 *);
extern s32 challenge_round_succeeded(struct Moby *, struct Challenge2Vars *);
extern s32 challenge_round_failed(struct Moby *, struct Challenge2Vars *);
extern void challenge_fail(struct Moby *, struct Challenge2Vars *);
extern void challenge_hud_update(struct Moby *, struct Challenge2Vars *);

/* Update of a challenge round: every 5 frames it tests the success conditions, then the failure
   conditions, and otherwise refreshes the on-screen counters. */
void challenge_round_update(struct Moby *moby) {
    struct Challenge2Vars *vars = moby->pvar;
    if (moby->state == 0) {
        ((void (*)(u8 *, u8 *))challenge_round_init)(moby, vars);
    }
    switch (moby->state) {
    case 1:
        moby->mode_flags |= 2;
        break;
    case 2:
        if (timer_tick(&vars->timer) != 0) {
            vars->timer = 5;
            if (challenge_round_succeeded(moby, vars) != 0) {
                challenge_advance_round(moby, (s32 *)vars);
                return;
            }
            if (challenge_round_failed(moby, vars) != 0) {
                challenge_fail(moby, vars);
                return;
            }
        }
        challenge_hud_update(moby, vars);
        break;
    }
}
/* localdecomp:end func_L01_003B2F80 */

/* localdecomp:start func_L01_003B3050 */
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;
/* Clears the current round, the tracked member list and the pending message, then puts the moby
   into state 1. */
void challenge_round_init(struct Moby *moby) {
    challenge_current_round = 0;
    challenge_tracked_moby_head = 0;
    challenge_message_text_id = 0;
    challenge_message_amount = 0;
    challenge_message_item = 0;
    challenge_message_extra_phrase = 0;
    challenge_message_frame = 0;
    moby->update_dist = 255;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 1, -1);
}
/* localdecomp:end func_L01_003B3050 */
