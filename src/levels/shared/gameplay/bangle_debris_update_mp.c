#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0051AD80 */
extern f32 render_time_fraction_mp;
extern s32 debris_moby_physics(struct Moby *self);
extern s32 rand_below_mp(s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_remove(struct Moby *);

/* Update of a loose piece: it falls with drop physics until it lands (or, late on, at random),
   then fades out by 2 opacity a tick and removes itself. */
void bangle_debris_update_mp(struct Moby *moby)
{
    switch (moby->state) {
    case 0:
        if (debris_moby_physics(moby) != 0 ||
            (0.949999988079071044921875f < render_time_fraction_mp && rand_below_mp(10) == 0)) {
            moby_set_state(moby, 1, -1);
            moby->mode_flags |= 0x2800;
        }
        break;
    case 1:
        debris_moby_physics(moby);
        if (moby->opacity < 2)
            moby_remove(moby);
        else
            moby->opacity -= 2;
        break;
    }
}
/* localdecomp:end func_L39_0051AD80 */
