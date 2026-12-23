#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_004345B8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004345B8;
extern f32 rand_range(f32, f32);
extern void vec_set_length(V4_004345B8 *out, V4_004345B8 *v, f32 r);
extern void vec_jitter(f32 *v, f32 r);
extern void *bolt_projectile_spawn(void *, void *, void *, s32, f32);
extern void *arc_shot_spawn(void *, void *, void *, s32, s32, f32);
extern s32 rand_below(s32);
extern s32 class_sound_play(s32, s32, void *, s32);

/* Spawns a projectile from a random point in a box around the moby plus an offset, aimed back
   towards it with some jitter; the kind picks which of two spawners is used, and half the time
   it plays a sound. */
void kerwan_cinematic_fire(void *moby, V4_004345B8 offset, V4_004345B8 min_offset, V4_004345B8 max_offset, s32 kind) {
    V4_004345B8 pos;
    V4_004345B8 start_offset;
    V4_004345B8 velocity;
    void *spawned;

    start_offset.x = rand_range(min_offset.x, max_offset.x);
    start_offset.y = rand_range(min_offset.y, max_offset.y);
    start_offset.z = rand_range(min_offset.z, max_offset.z);
    velocity = start_offset;
    vec_set_length(&velocity, &velocity, -0.6f);
    vec_jitter(&velocity.x, 0.3f);
    vec_add_ba(&pos, (u8 *)moby + 0x10, &start_offset);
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
