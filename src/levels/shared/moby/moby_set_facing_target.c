#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B11A8 */
/* Sets the point at pvars+0x10 to the moby's position plus the offset at pvars+0x20. */
void moby_set_facing_target(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vec_add_ab(vars + 0x10, moby + 0x10, vars + 0x20);
}
/* localdecomp:end func_L03_003B11A8 */
