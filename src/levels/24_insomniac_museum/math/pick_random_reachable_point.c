#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* declared by functions of L24_0035AB58.c, which this file was cut from */
s32 pick_random_reachable_point(void *);

/* localdecomp:start func_L24_0035B0D0 */
#include "vu0.h"
extern f32 hover_enemy_height_offset, hover_enemy_lunge_distance;
__asm__(".extern D_L24_001DD5C8, 4");
__asm__(".extern D_L24_001DD5D4, 4");
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 func_L24_0042C1C8(void *, s32, s32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);


/* Looks for a random point to move to: tries up to eight jittered directions from the moby and
   accepts the first that has ground under it and a clear line to it. Returns 1 if one was found;
   the point is left in pvars+0x160. */
s32 pick_random_reachable_point(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct PickRandomReachablePointVars *pvars = moby->pvar;
    vu0_v4 pos;
    s32 found;
    s32 i = 0;

    pos = moby->position;
    pos.z += hover_enemy_height_offset;
    do {
        pvars->point = zero_vector;
        i++;
        vec_jitter(&pvars->point, 4.0f);
        found = 0;
        pvars->point.z = 0.0f;
        vec_set_length(&pvars->point, &pvars->point, hover_enemy_lunge_distance);
        vec_add_ab(&pvars->point, &moby->position, &pvars->point);
        pvars->point.z += hover_enemy_height_offset;
        if (func_L24_0042C1C8(&pvars->point, 0, 0, pvars->above, pvars->below) != 0) {
            found = coll_line(&pos, &pvars->point, 2, moby, 0) == 0;
        }
    } while (!found && i < 8);
    pvars->point.z -= hover_enemy_height_offset;
    return found;
}
/* localdecomp:end func_L24_0035B0D0 */
