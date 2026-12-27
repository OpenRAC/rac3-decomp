#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `miniturret_sink_bubbles` in
 * src/levels/shared/weapons/miniturret_turret_update.c. Constants changed from PAL to NTSC-U: 4 ->
 * 5.
 */
#include "vu0.h"

/* localdecomp:start func_L01_0032B970 */
extern s32 rand_below_us(s32);
extern f32 surface_height_at_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 particle_spawn_bubble_us(void *, void *, f32, f32, s32);

/* Spawns a bubble at a sinking Miniturret, on about one call in four. */
void miniturret_sink_bubbles_us(struct Moby *moby) {
    f32 velocity[4];
    f32 got;
    struct MiniturretVars *vars = moby->pvar;

    if (rand_below_us(5) != 0) {
        return;
    }
    got = surface_height_at_us(&moby->position, velocity);
    vec_scale_us(velocity, vars, 0.25f);
    particle_spawn_bubble_us(&moby->position, velocity, rand_range_us(0.05f, 0.1f) * 210000.0f, got, 0x88A0A0A0);
}
/* localdecomp:end func_L01_0032B970 */
