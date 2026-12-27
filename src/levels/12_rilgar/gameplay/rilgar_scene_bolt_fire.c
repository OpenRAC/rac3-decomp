#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L12_004258A8 */
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(f32 *, f32);
extern s32 bolt_projectile_spawn(s32, void *, void *, s32, f32);
extern s32 rand_below(s32);
extern void class_sound_play(s32, s32, s32, s32);

/* Fires a bolt projectile from a random point near the moby: the offset is picked per axis
   between spread_min and spread_max and added to origin_offset, and the bolt flies roughly back
   against it. Half the time it plays a sound on the bolt. */
void rilgar_scene_bolt_fire(struct Moby *moby, vu0_v4 *origin_offset, vu0_v4 *spread_min, vu0_v4 *spread_max) {
    vu0_v4 origin;
    vu0_v4 low;
    vu0_v4 high;
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 velocity;
    s32 bolt;
    vu0_v4 *low_ptr;
    vu0_v4 *high_ptr;

    origin = *origin_offset;
    low = *spread_min;
    high = *spread_max;
    low_ptr = &low;
    high_ptr = &high;
    offset.x = rand_range(low_ptr->x, high_ptr->x);
    offset.y = rand_range(low_ptr->y, high_ptr->y);
    offset.z = rand_range(low_ptr->z, high_ptr->z);
    velocity = offset;
    vec_set_length(&velocity, &velocity, -0.6f);
    vec_jitter((f32 *)&velocity, 0.3f);
    vec_add_ba(&position, &moby->position, &offset);
    vec_add_ab(&position, &position, &origin);
    bolt = bolt_projectile_spawn(0, &velocity, &position, 0, 0.0f);
    if (bolt != 0 && rand_below(2) == 0) {
        class_sound_play(0, 0, bolt, 0x1F7C);
    }
}
/* localdecomp:end func_L12_004258A8 */
