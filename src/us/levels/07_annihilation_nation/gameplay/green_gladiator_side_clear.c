#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

s32 green_gladiator_side_clear_us(struct Moby *, s32);
extern f32 angle_sub_us(f32, f32);

/* localdecomp:start func_L07_003A4950 */
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
extern s32 arena_path_is_clear(s32, void *, void *);

/* Returns whether the next step round the target to the given side (about 1.8 units of arc) is
   reachable. */
s32 green_gladiator_side_clear_us(struct Moby *moby, s32 side) {
    struct GreenGladiatorSideRecord *p = moby->pvar;
    f32 v[4];
    f32 d;
    f32 num = 1.8000001f;
    f32 a;
    f32 r;

    d = vec_distance_xy_us(&moby->position, &p->target_info.position);
    a = num / d;
    if (a > 3.14159274f) {
        a = 3.14159274f;
    }
    if (side == 0) {
        r = angle_sub_us(p->angle, a);
    } else {
        r = angle_add_us(p->angle, a);
    }
    vec_offset_by_angle_xy(v, &p->target_info.position.x, r, d);
    return arena_path_is_clear(p->controller, moby, v);
}
/* localdecomp:end func_L07_003A4950 */
