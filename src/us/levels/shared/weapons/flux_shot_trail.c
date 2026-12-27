#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_003478E8 */

__asm__(".extern D_L01_001DD354_003478E8, 4");
__asm__(".extern D_L01_001DD358_003478E8, 4");
__asm__(".extern D_L01_001DD35C, 4");
__asm__(".extern D_L01_001DD360_003478E8, 4");
__asm__(".extern D_L01_001DD364_003478E8, 4");
__asm__(".extern D_L01_001DD368_003478E8, 4");
extern f32 D_L01_001DD354_003478E8;
extern f32 D_L01_001DD358_003478E8;
extern f32 flux_trail_angle_step_us;
extern f32 D_L01_001DD360_003478E8;
extern f32 D_L01_001DD364_003478E8;
extern f32 D_L01_001DD368_003478E8;
extern char *entity_slot_data(s32, s32);
extern f32 angle_wrap(f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void flux_trail_point_offset(FluxTrailPoint *points, s32 count);

/*
 * A per-step call of the Flux Rifle shot that lays its trail: the next point of its list at pos,
 * its angle from n x 40 degrees (`flux_trail_angle_step_us`), a spin of 1 to 1 degree
 * (D_L01_001DD354_003478E8, D_L01_001DD358_003478E8), width 0.3 (D_L01_001DD360_003478E8) and a
 * drift of 0.01-0.5 either way (D_L01_001DD364_003478E8, D_L01_001DD368_003478E8) x 1/60.
 */
void flux_shot_trail_us(struct Moby *shot, vu0_q *pos)
{
    FluxShotTrailFluxShotVars *vars = shot->pvar;
    u32 lists;
    FluxTrailPoint **list;
    s32 n;

    lists = (u32)entity_slot_data(0xC04, vars->slot);
    n = vars->points;
    /* the shot's own list among them */
    list = (FluxTrailPoint **)(vars->trail * 4 + lists);
    *(vu0_q *)(*list)[n].pos = *pos;
    (*list)[n].angle = angle_wrap(n * (flux_trail_angle_step_us * 0.017453292f));
    (*list)[n].spin = rand_range_us(D_L01_001DD354_003478E8, D_L01_001DD358_003478E8) * 0.017453292f;
    (*list)[n].width = D_L01_001DD360_003478E8;
    (*list)[n].drift = rand_range_signed_us(D_L01_001DD364_003478E8, D_L01_001DD368_003478E8) * 0.016666668f;
    flux_trail_point_offset(*list, n);
    vars->points++;
}
/* localdecomp:end func_L01_003478E8 */
