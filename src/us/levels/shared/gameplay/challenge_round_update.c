#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003B1788 */
extern void challenge_round_init(struct Moby *, struct Challenge2Vars *);
extern s32 timer_tick_us(void *);
extern s32 challenge_round_succeeded_us(struct Moby *, struct Challenge2Vars *);
extern void challenge_advance_round(struct Moby *, struct Challenge2Vars *);
extern s32 challenge_round_failed_us(struct Moby *, struct Challenge2Vars *);
extern void challenge_fail(struct Moby *, struct Challenge2Vars *);
extern void challenge_hud_update_us(struct Moby *, struct Challenge2Vars *);

/* Steps a moby's state machine: runs the init helper in state 0, sets a draw flag in state 1, and
 * in state 2 ticks a timer and picks between two follow-up actions or the default update. */
void challenge_round_update_us(struct Moby *a0) {
    struct Challenge2Vars *st = a0->pvar;

    if (a0->state == 0) {
        challenge_round_init(a0, st);
    }
    switch (a0->state) {
    case 1:
        a0->mode_flags |= 2;
        break;
    case 2:
        if (timer_tick_us(&st->timer) != 0) {
            st->timer = 6;
            if (challenge_round_succeeded_us(a0, st) != 0) {
                challenge_advance_round(a0, st);
                return;
            }
            if (challenge_round_failed_us(a0, st) != 0) {
                challenge_fail(a0, st);
                return;
            }
        }
        challenge_hud_update_us(a0, st);
        break;
    }
}
/* localdecomp:end func_L01_003B1788 */
