#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00634E58 */
extern void hero_point_polar_mp(void *, void *, s32, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 vec_distance(void *, void *);
extern u8 coll_hit_point_mp[];

/* Tests a line at the given height from just inside the hero's radius to reach ahead of him.
   Returns 1 on a hit, storing the distance to the hit point in *distance_out if it is set, else
   0. */
s32 hero_probe_forward_mp(struct MpHero *ratchet, f32 height, f32 reach, f32 *distance_out) {
    f32 zero = 0.0f;
    f32 start[4];
    f32 end[4];
    hero_point_polar_mp(ratchet, start, 1, ratchet->radius - 0.02f, zero, height);
    hero_point_polar_mp(ratchet, end, 1, reach, zero, height);
    if (coll_line(start, end, 2, 0, 0)) {
        if (distance_out != 0) {
            *distance_out = vec_distance(start, coll_hit_point_mp);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00634E58 */
