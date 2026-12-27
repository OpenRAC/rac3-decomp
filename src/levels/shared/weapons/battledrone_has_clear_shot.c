#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L14_0035F928 */
extern s32 coll_hit_moby[];
extern void moby_point_position(struct Moby *a0, s32 a1, u8 *a2);
extern s32 coll_line(u8 *a0, vu0_q *a1, s32 a2, struct Moby *a3, s32 t0);
/* Returns 1 if the line from joint 0 to the target position is clear, or the only thing in the
   way is the target moby itself. */
s32 battledrone_has_clear_shot(struct Moby *moby) {
    u8 muzzle_pos[16];
    vu0_q target_pos;
    struct BattledroneHasClearShotVars *pvars;
    s32 hit_moby;
    pvars = moby->pvar;
    moby_point_position(moby, 0, muzzle_pos);
    target_pos = *(vu0_q *)&pvars->target_info.position;
    if (coll_line(muzzle_pos, &target_pos, 16, moby, 0) == 0) {
        return 1;
    }
    hit_moby = coll_hit_moby[0];
    if (hit_moby != 0) {
        if (hit_moby == pvars->target_info.target) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_0035F928 */
