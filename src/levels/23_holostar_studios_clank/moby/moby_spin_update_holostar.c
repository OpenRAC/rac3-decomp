#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_003A59A8 */
extern f32 angle_add(f32, f32);
extern f32 angle_wrap_front(f32);
/* Spins the moby about its vertical axis: on the first frame converts the pvars turn speed from
   degrees per second to radians per frame and sets the starting yaw from degrees. */
void moby_spin_update_holostar(struct Moby *moby) {
    struct MobySpinUpdateHolostarVars *vars = moby->pvar;
    if (moby->state == 0) {
        vars->angle = vars->angle * 0.017453293f * 0.020000001f;
        moby->rotation.z = angle_wrap_front(vars->unk_04 * 0.017453293f);
        moby->state = 1;
    }
    moby->rotation.z = angle_add(moby->rotation.z, vars->angle);
}
/* localdecomp:end func_L23_003A59A8 */
