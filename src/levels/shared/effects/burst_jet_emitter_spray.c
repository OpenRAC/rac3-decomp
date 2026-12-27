#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DCF78 */
__asm__(".extern D_L05_001DF1DC_sda, 4");
extern f32 D_L05_001DF1DC_sda;
__asm__(".extern D_L05_001DF1D8_sda, 4");
extern f32 D_L05_001DF1D8_sda;
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Emits two bursts of particles from random points on the moby, thrown against its third axis
   with some scatter, then counts down the remaining bursts at pvars +4 and sets the next delay
   (90 to 180 frames at 60 Hz). */
void burst_jet_emitter_spray(struct Moby *moby) {
    struct BurstJetEmitterSprayVars *pvars;
    vu0_v4 base_offset;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 random_dir;
    f32 size_ratio;
    s32 i;
    s32 count;

    size_ratio = moby->scale / moby->pclass->scale;
    pvars = moby->pvar;
    *(vu0_q *)&point = 0;
    point.z = D_L05_001DF1DC_sda;
    base_offset = point;
    vec_scale(&base_offset, &base_offset, size_ratio);
    for (i = 0; i < 2; i++) {
        vec_scale(&velocity, moby->matrix, rand_range(-D_L05_001DF1D8_sda, D_L05_001DF1D8_sda) * size_ratio);
        vec_add_ab(&point, &velocity, &base_offset);
        vec_scale(&velocity, &moby->matrix[1], rand_range(-0.6f, 0.6f) * size_ratio);
        vec_add_ab(&point, &velocity, &point);
        *(vu0_q *)&random_dir = 0;
        random_dir.x = rand_range(-1.0f, 1.0f);
        random_dir.y = rand_range(-1.0f, 1.0f);
        random_dir.z = rand_range(-2.0f, 0.0f);
        velocity = random_dir;
        vec_scale(&random_dir, &moby->matrix[2], -1.0f);
        vec_add_ab(&velocity, &random_dir, &velocity);
        vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f) * 0.0200000014f);
        count = rand_int(3, 6);
        moby_particle_spray(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.0400000028f, size_ratio, 15.0f, 1.0f, 0);
    }
    pvars->timer2--;
    pvars->timer = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DCF78 */
