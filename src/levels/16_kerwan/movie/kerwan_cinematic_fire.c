#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_004345B8 */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern void vec_set_length(vu0_v4 *out, vu0_v4 *v, f32 r);
extern void vec_jitter(f32 *v, f32 r);
extern void *bolt_projectile_spawn(void *, void *, void *, s32, f32);
extern void *arc_shot_spawn(void *, void *, void *, s32, s32, f32);
extern s32 rand_below(s32);
extern s32 class_sound_play(s32, s32, void *, s32);

/* Spawns a projectile from a random point in a box around the moby plus an offset, aimed back
   towards it with some jitter; the kind picks which of two spawners is used, and half the time
   it plays a sound. */
void kerwan_cinematic_fire(struct Moby *moby, vu0_v4 offset, vu0_v4 min_offset, vu0_v4 max_offset, s32 kind) {
    vu0_v4 pos;
    vu0_v4 start_offset;
    vu0_v4 velocity;
    void *spawned;

    start_offset.x = rand_range(min_offset.x, max_offset.x);
    start_offset.y = rand_range(min_offset.y, max_offset.y);
    start_offset.z = rand_range(min_offset.z, max_offset.z);
    velocity = start_offset;
    vec_set_length(&velocity, &velocity, -0.6f);
    vec_jitter(&velocity.x, 0.3f);
    vec_add_ba(&pos, &moby->position, &start_offset);
    vec_add_ab(&pos, &pos, &offset);
    if (kind == 3) {
        spawned = bolt_projectile_spawn(0, &velocity, &pos, 0, 0.0f);
    } else {
        spawned = arc_shot_spawn(0, &pos, &velocity, 0, 200, 0.0f);
    }
    if (spawned != 0 && rand_below(2) == 0) {
        class_sound_play(0, 0, spawned, 0x1F7C);
    }
}
/* localdecomp:end func_L16_004345B8 */
