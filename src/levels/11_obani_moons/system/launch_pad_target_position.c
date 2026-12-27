#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/level_11.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"


/* localdecomp:start func_L11_00348EA0 */
extern struct Moby *moby_array;
extern Cuboid *cuboids;
__asm__(".extern D_L11_001DEF00, 16");
/* Writes the launch pad's destination point into dst: the position of its linked moby, or of its
   destination cuboid when it has no moby. */
void launch_pad_target_position(struct Moby *pad, vu0_q *dst) {
    struct LaunchPadVars *choice = pad->pvar;
    int moby_index = choice->moby_index;
    if (moby_index == -1)
        *dst = *(vu0_q *)&cuboids[choice->cuboid_index].position;
    else
        *dst = *(vu0_q *)&moby_array[moby_index].position;
}
/* localdecomp:end func_L11_00348EA0 */
