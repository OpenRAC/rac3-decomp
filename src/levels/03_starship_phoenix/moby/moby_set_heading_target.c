#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B2DA8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x68]; void *p68; } HeadingTargetMoby;
typedef struct { u8 pad[8]; f32 f8; f32 fC; u128_t v10; } HeadingTargetPvars;
extern f32 fast_atan2(f32, f32);
extern void moby_set_state(void *, s32, s32);
/* Gives the moby a target point: stores it at pvars+0x10, sets the angle at pvars+8 to 0.6 times
   the direction towards it plus 0.4 times the angle at pvars+0xC (a plain weighted sum, probably
   a heading), and switches to state 2. */
void moby_set_heading_target(void *moby, u128_t *target) {
    HeadingTargetPvars *pvars = ((HeadingTargetMoby *)moby)->p68;
    f32 offset[4];
    pvars->v10 = *target;
    vec_sub_ba(offset, &pvars->v10, (u8 *)moby + 0x10);
    pvars->f8 = fast_atan2(offset[0], offset[1]) * 0.6f + pvars->fC * 0.4f;
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L03_003B2DA8 */
