#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L02_003A0498 */
extern void item_machine_draw_helix_ribbon(struct Moby *o, s32 a);

/* Draw callback of the item machine: draws the helix ribbon in its color and then as a thinner
   white core. */
void item_machine_draw_helix(struct Moby *moby) {
    item_machine_draw_helix_ribbon(moby, 0);
    item_machine_draw_helix_ribbon(moby, 1);
}
/* localdecomp:end func_L02_003A0498 */
