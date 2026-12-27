#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003C6B90 */
#include "vu0.h"
extern vu0_v4 annihilation_coll_hit_normal;
/* Checks for a drop one unit ahead of the moby. Returns 0 if the ground there is fine, 1 if
   there is a flat enough landing 9 units ahead (its height is stored in the private data), or 2
   if there is not. */
s32 walker_check_gap(struct Moby *moby)
{
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    vu0_v4 probe, offset, ground_normal;
    struct WalkerCheckGapRecord *vars = moby->pvar;
    f32 height, lowest_allowed, slope;
    probe = moby->position;
    offset.x = fast_cos(moby->rotation.z);
    offset.y = fast_sin(moby->rotation.z);
    offset.z = 0.0f;
    vec_add_ab(&probe, &probe, &offset);
    height = raycast_down_height_front(&probe, 0x22, 0, 0.5f);
    if (height < moby->position.z && fabs_asm(height - moby->position.z) > vars->unk_3C) {
        offset.x = fast_cos(moby->rotation.z) * 9.0f;
        offset.y = fast_sin(moby->rotation.z) * 9.0f;
        offset.z = 0.0f;
        vec_add_ba(&probe, &moby->position, &offset);
        vars->probe = probe;
        height = raycast_down_height_front(&probe, 0x22, 0, 6.0f);
        ground_normal = annihilation_coll_hit_normal;
        lowest_allowed = moby->position.z - 2.0f;
        slope = vec_length_xy(&ground_normal);
        slope = fast_atan2(ground_normal.z, slope);
        if (lowest_allowed < height && slope < 0.1745329201221466f) {
            vars->height = height;
            return 1;
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L07_003C6B90 */
