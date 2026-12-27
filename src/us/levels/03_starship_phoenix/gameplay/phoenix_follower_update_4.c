#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `phoenix_follower_idle_start` in
 * src/levels/03_starship_phoenix/gameplay/phoenix_follower_update.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10.
 */
extern s32 func_00382468();
extern void moby_anim_blend_us();
extern void moby_set_state();
extern void phoenix_follower_idle_start_us();
extern void phoenix_follower_idle_start_us(void *, void *);

/* localdecomp:start func_L03_0039BC20 */
#include "vu0.h"

/* Sets the moby's animation to 7 when `text_get_alternate`(2) is nonzero, else to 0 (only if different),
 * clears a field, zeroes a vector in the other object, then calls moby_set_state with state 1. */
void phoenix_follower_idle_start_us(void *arg, void *b) {
    struct Moby *a = arg;
    PhoenixFollowerIdlePvars *p = b;
    if (func_00382468(2) != 0) {
        if (a->cur_seq != 7) {
            moby_anim_blend_us(a, 7, 0, 10);
        }
    } else if (a->cur_seq != 0) {
        moby_anim_blend_us(a, 0, 0, 10);
    }
    p->unk_58 = 0;
    qzero(&p->unk_D0);
    moby_set_state(a, 1, -1);
}
/* localdecomp:end func_L03_0039BC20 */
