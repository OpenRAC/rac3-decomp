#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/scene_moby_burst_spawn.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_moby.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L08_004070C0 */
extern CutscenePlayback aquatos_playing_scene;
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_jitter(void *, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_shapes_spark_burst(void *, s32, s32, s32, f32, f32, f32);

/* Burst effect on entry idx of the moby table at `aquatos_playing_scene`: two clouds of rising drift
   particles around its position plus an offset, then sparks all over its body in burst_color. */
void scene_moby_burst_spawn(s32 index, vu0_v4 *offset, s32 count1, s32 count2, s32 life1, s32 life2, s32 color1, s32 color2, f32 size1, f32 size2, s32 burst_color) {
    struct Moby *moby;
    vu0_v4 base;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 center;
    s32 i;

    base = *offset;
    center = *offset;
    moby = aquatos_playing_scene.actors[index];
    vec_add_ab(&center, &moby->position, &center);
    if (count1 > 0) {
        vu0_v4 *point_ptr = &point;
        vu0_v4 *velocity_ptr = &velocity;
        i = count1;
        do {
            point = center;
            vec_jitter(point_ptr, 1.0f);
            qzero(&velocity);
            velocity.z = rand_range(0.0f, 0.030000001f);
            particle_spawn_drift(point_ptr, velocity_ptr, color1, size1 * rand_range(0.2f, 0.5f), life1, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
            i--;
        } while (i != 0);
    }
    if (count2 > 0) {
        vu0_v4 *point_ptr = &point;
        vu0_v4 *velocity_ptr = &velocity;
        i = count2;
        do {
            point = center;
            vec_jitter(point_ptr, 0.3f);
            qzero(&velocity);
            velocity.z = rand_range(0.0f, 0.010000001f);
            particle_spawn_drift(point_ptr, velocity_ptr, color2, size2 * rand_range(1.5f, 2.5f), life2, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
            i--;
        } while (i != 0);
    }
    moby_shapes_spark_burst(moby, burst_color, burst_color, 10, 3.0f, 7.0f, 3.0f);
}
/* localdecomp:end func_L08_004070C0 */
