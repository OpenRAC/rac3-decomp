#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B11A8 */
/* Sets the point at pvars+0x10 to the moby's position plus the offset at pvars+0x20. */
void moby_set_facing_target(struct Moby *moby) {
    struct TippingPlatformVars *vars = moby->pvar;
    vec_add_ab(&vars->unk_10, &moby->position, &vars->unk_20);
}
/* localdecomp:end func_L03_003B11A8 */
