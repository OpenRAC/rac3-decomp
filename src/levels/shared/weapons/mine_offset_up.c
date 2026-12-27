#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_0053C1E8 */
extern void vec_set_length(void *, void *, f32);

/* Moves point by distance along the shot's up direction: world z unless the shot is on a
   magnetic surface (pvars +0x36 is -1). */
void mine_offset_up(struct Moby *moby, struct Mine2Vars *point, f32 distance)
{
    struct Mine2Vars *pvars = moby->pvar;
    vu0_v4 *pos = point;
    vu0_v4 v;

    if (pvars->unk_36 != -1) {
        pos->z += distance;
    } else {
        vec_set_length(&v, &pvars->unk_20, distance);
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(*pos) : "m"(v));
    }
}
/* localdecomp:end func_L39_0053C1E8 */
