#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003FF170 */
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
extern s32 coll_line(u8 *a, u8 *b, s32 flags, struct Moby *moby, s32 e);
extern u8 *final_boss_coll_hit_moby[];

/* Casts a line from point 0 of the companion moby to the point at pvars +0x220. Returns 0 only
   when it hits a class 0x1E02 moby that is not the target (pvars +0x230). */
s32 soldier_bot_l20_no_ally_in_line_of_fire(struct Moby *moby) {
    u8 muzzle[16];
    struct SoldierBotVars *pvars;
    struct Moby *hit_moby;

    pvars = moby->pvar;
    moby_point_position(&pvars->torso->bsphere, 0, muzzle);
    if (coll_line(muzzle, &pvars->aim_point, 0, moby, 0) == 0) {
        return 1;
    }
    hit_moby = final_boss_coll_hit_moby[0];
    if (hit_moby == 0) {
        return 1;
    }
    if (hit_moby->oclass != 0x1E02) {
        return 1;
    }
    return hit_moby == pvars->target;
}
/* localdecomp:end func_L20_003FF170 */
