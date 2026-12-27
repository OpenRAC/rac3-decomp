#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 timer_tick_us(void *);

/* localdecomp:start func_L01_00460EA8 */
__asm__(".extern D_L01_001D7EB4_00460EA8, 4");
extern s32 D_L01_001D7EB4_00460EA8 __attribute__((section(".sdata")));
/* Update for particle type 9: spins it and fades its alpha in over the first quarter of the
   countdown period and out over the last quarter, in gray. */
void particle_gray_fade_update_us(Particle *particle) {
    extern s32 timer_tick_us(void *);
    extern void particle_free_us(Particle *);
    extern f32 angle_add_us(f32, f32);
    GrayFadeData *data = &particle->data.gray_fade;
    s32 ticks, life, alpha;
    f32 angle;
    if (timer_tick_us(data)) {
        particle_free_us(particle);
        return;
    }
    angle = angle_add_us(data->spin_phase, data->spin_speed);
    data->spin_phase = angle;
    particle->spin = (s32)(angle * 128.0f / 3.1415927f) - 128;
    ticks = D_L01_001D7EB4_00460EA8;
    life = ticks;
    if (particle->data.gray_fade.frames_left > life * 3 / 4) {
        alpha = data->max_alpha * (life - particle->data.gray_fade.frames_left) / (ticks / 4);
    } else if (particle->data.gray_fade.frames_left < ticks / 4) {
        alpha = data->max_alpha * particle->data.gray_fade.frames_left / (ticks / 4);
    } else {
        alpha = data->max_alpha;
    }
    particle->color = (alpha << 24) + (particle->blend == 0x48 ? 0x4F4F4F : 0x7F7F7F);
}
/* localdecomp:end func_L01_00460EA8 */
