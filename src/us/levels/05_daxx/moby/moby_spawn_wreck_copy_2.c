#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, f32, s32, s32, f32, f32, f32);


/* localdecomp:start func_L05_003D91B0 */
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* Sprays two particles from a random offset of up to half a unit in x and z, then stores a random
   wait of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word. */
void scatter_jet_emitter_spray_us(struct Moby *moby) {
    vu0_v4 offset, axis, random, scaled;
    struct ScatterJetEmitterSprayVars *state = moby->pvar;
    s32 i = 0;
    f32 angle = rand_angle_us();
    f32 radius = rand_range_us(0.0f, 0.5f);
    qzero(&offset);
    offset.x = fast_cos_us(angle) * radius;
    offset.z = fast_sin_us(angle) * radius;
    *(vu0_q *)&axis = 0;
    axis.x = 1.0f;
    do {
        rand_direction_us(&random, 0.0166666675f, 0.0333333351f);
        vec_scale_us(&scaled, &axis, 0.0833333358f);
        vec_add_ab(&random, &scaled, &random);
        moby_particle_spray_us(moby, &offset, 0.0f, &random, rand_int_us(3, 6), 0.0f, i & 1, 0, 1.5f, 15.0f, 1.0f);
        i++;
    } while (i < 2);
    state->unk_00 = (rand_int_us(90, 180));
}
/* localdecomp:end func_L05_003D91B0 */
