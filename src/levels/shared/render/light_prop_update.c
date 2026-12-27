#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L41_0041B308 */
extern void tie_place_at_moby_mp(struct Moby *, s32);
extern void moby_set_state(struct Moby *, s32, s32);

/*
 * Update of a light prop: on the first frame hooks the light (`tie_place_at_moby_mp`) and goes to
 * state 1.
 * @param moby the prop.
 */
void light_prop_update(struct Moby *moby) {
    if (moby->state == 0) {
        tie_place_at_moby_mp(moby, -1);
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L41_0041B308 */
