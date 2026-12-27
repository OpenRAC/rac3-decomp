#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00550638 */
extern s32 *D_001D5A10_sda;
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern u8 *hero_local_get(s32);

/*
 * Returns 1 when the point passes the camera view test and lies within 6 units of any local
 * player's hero; returns 0 if the moby's byte is clear. Sets the point's w to 0.5.
 */
s32 point_near_local_hero_in_view_mp(struct Moby *moby, f32 *point)
{
    vu0_q view_point;
    s32 i;

    if (moby->in_view == 0)
        return 0;
    view_point = *(vu0_q *)point;
    point[3] = 0.5f;
    if (sphere_in_view_mp(&view_point, 0, 36.0f) == 0)
        return 0;
    for (i = 0; i < *D_001D5A10_sda; i++) {
        if (vec_distance_squared(hero_local_get(i) + 0xA0, point) < 36.0f)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00550638 */
