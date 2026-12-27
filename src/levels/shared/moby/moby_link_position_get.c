#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/cuboid.h"


/* localdecomp:start func_L40_00414200 */
extern u8 *moby_array;
extern u8 *level_cuboids_l40[];

/*
 * Gets the position a linked moby points at: the point-table row w0 (`level_cuboids_l40`, 128
 * bytes a row, +0x30) when w4 is -1, else the position of the moby with that index (w4); its z is
 * raised to at least the moby's own z.
 * @param moby the linking moby
 * @param position out: where it points.
 */
void moby_link_position_get(struct Moby *moby, vu0_q *position) {
    struct MobyLinkPositionVars *link_vars = moby->pvar;
    if (link_vars->path == -1) {
        *position = *(vu0_q *)&((Cuboid *)level_cuboids_l40[0])[link_vars->target].position;
    } else {
        *position = *(vu0_q *)&((struct Moby *)moby_array)[link_vars->path].position;
    }
    if (((vu0_v4 *) position)->z < moby->position.z) {
        ((vu0_v4 *) position)->z = moby->position.z;
    }
}
/* localdecomp:end func_L40_00414200 */
