#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003B2090 */
#include "vu0.h"

extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns six pairs of sparkle particles with random velocities at the end of the beam. */
void beam_l13_hit_sparks_us(struct Moby *obj) {
    struct BeamVars *p = obj->pvar;
    f32 vel[4];
    f32 pos[4];
    s32 i;
    f32 f20;
    f32 f21;

    for (i = 5; i >= 0; i--) {
        vec_random_direction_length(vel, 0.100000009f, 0.166666672f);
        f20 = rand_range_us(1.0f, 2.0f);
        vec_set_length_us(pos, p, p->length);
        vec_add_ba(pos, &p->unk_10, pos);
        ((void (*)(f32 *, s32, f32, f32, s32, s32, s32, f32 *, f32, s32))particle_spawn_sparkle)(pos, 10, f20, f20, 0x7F076007, 0, rand_int_us(-3, 3), vel, 0.0f, 0);
        f21 = f20 * 0.5f;
        ((void (*)(f32 *, s32, f32, f32, s32, s32, s32, f32 *, f32, s32))particle_spawn_sparkle)(pos, 10, f21, f21, 0x7F075F07, 0, rand_int_us(-3, 3), vel, 0.0f, 0);
    }
}
/* localdecomp:end func_L13_003B2090 */
