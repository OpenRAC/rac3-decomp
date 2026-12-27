#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L13_003C66C8 */
extern vu0_q puff_emitter_offsets[];
extern u8 D_L13_001D66E0[] __attribute__((section(".sdata")));
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Particle emitter: every 25 to 75 frames sprays a puff from one of two offsets, chosen at
   random. The timer at 0x96 counts down in between. */
void puff_emitter_update(struct Moby *moby) {
    f32 spray_velocity[4] __attribute__((aligned(16)));
    vu0_q offsets[2];
    u16 frames_left;
    f32 spray_scale;

    frames_left = moby->state_time;
    if (frames_left == 0) {
        offsets[0] = puff_emitter_offsets[0];
        offsets[1] = puff_emitter_offsets[1];
        moby->state_time = rand_int(25, 75);
        spray_scale = 0.07000001f;
        vec_scale(spray_velocity, D_L13_001D66E0, spray_scale);
        moby_particle_spray(moby, &offsets[rand_below(2)], 3.0f, spray_velocity, 10, 0, spray_scale, 1.0f, 10.0f, 1.0f, 0);
    } else {
        moby->state_time = frames_left - 1;
    }
}
/* localdecomp:end func_L13_003C66C8 */
