#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `puff_emitter_update`. Constants changed from PAL to NTSC-U: 25 -> 30; 75 ->
 * 90; 0.07 -> 0.0583333.
 */
/* localdecomp:start func_L13_003C4500 */
extern vu0_q puff_emitter_offsets_us[];
extern u8 D_L13_001D66E0_003C4500[] __attribute__((section(".sdata")));
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Particle emitter: every 30 to 90 frames sprays a puff from one of two offsets, chosen at
   random. The timer at 0x96 counts down in between. */
void puff_emitter_update_us(struct Moby *a0) {
    f32 v[4] __attribute__((aligned(16)));
    vu0_q p[2];
    u16 t;
    f32 f;

    t = a0->state_time;
    if (t == 0) {
        p[0] = puff_emitter_offsets_us[0];
        p[1] = puff_emitter_offsets_us[1];
        a0->state_time = rand_int_us(30, 90);
        f = 0.0583333373f;
        vec_scale_us(v, D_L13_001D66E0_003C4500, f);
        moby_particle_spray_us(a0, &p[rand_below_us(2)], 3.0f, v, 10, 0, f, 1.0f, 10.0f, 1.0f, 0);
    } else {
        a0->state_time = t - 1;
    }
}
/* localdecomp:end func_L13_003C4500 */
