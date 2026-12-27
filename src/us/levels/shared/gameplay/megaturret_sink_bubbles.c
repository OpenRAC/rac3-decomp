#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `megaturret_sink_bubbles` in
 * src/levels/shared/gameplay/miniturret_barrel_point.c: `rand_below_us` takes 5 for PAL's 4.
 */
/* localdecomp:start func_L01_0032EB28 */
extern s32 rand_below_us(s32);
extern f32 surface_height_at_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 particle_spawn_bubble_us(s32, s32, f32, f32, s32);

/* Spawns a bubble at the sinking upgraded turret, on about one call in four. */
void megaturret_sink_bubbles_us(struct Moby *a0) {
    f32 v[4];
    f32 h;
    struct MegaturretVars *s = a0->pvar;

    if (rand_below_us(5) != 0) {
        return;
    }
    h = surface_height_at_us(&a0->position, v);
    vec_scale_us(v, s, 0.25f);
    particle_spawn_bubble_us((s32)(&a0->position), (s32)v, rand_range_us(0.05f, 0.1f) * 210000.0f, h, 0x88A0A0A0);
}
/* localdecomp:end func_L01_0032EB28 */
