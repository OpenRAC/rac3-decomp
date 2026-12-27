#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_00434168 */
extern s32 D_001A5FC0 __attribute__((section(".data")));
extern s32 consistency_check_config_us __attribute__((section(".data")));
extern void moby_remove_us(struct Moby *);
extern s32 moby_make_guber(struct Moby *, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);

/* In state 0, removes the moby when D_001A5FC0 is nonzero or `consistency_check_config_us` is zero; otherwise calls
 * `moby_make_guber`, sets its flag byte and two data fields and moves it to state 1. */
void mp_vote_moby_update_us(struct Moby *a0) {
    struct ClassL40_00434168Vars *p = a0->pvar;
    if (a0->state == 0) {
        if (D_001A5FC0 != 0 || consistency_check_config_us == 0) {
            moby_remove_us(a0);
        } else {
            moby_make_guber(a0, -1, 1);
            a0->update_dist = 16;
            p->unk_1E = 160;
            p->unk_1C = -3;
            moby_set_state(a0, 1, -1);
        }
    }
}
/* localdecomp:end func_L40_00434168 */
