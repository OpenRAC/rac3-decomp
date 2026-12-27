#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern f32 tuned_puff_add_start_size_us;
extern f32 tuned_puff_blend_start_size_us;

/* localdecomp:start func_L01_00461BB8 */
extern f32 tuned_puff_drag_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EF8, 4");
extern f32 tuned_puff_rise_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EFC, 4");
extern f32 tuned_puff_add_end_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EEC, 4");
extern f32 tuned_puff_add_start_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EE8, 4");
extern f32 tuned_puff_blend_end_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7ECC, 4");
extern f32 tuned_puff_blend_start_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EC8, 4");
/* Update for particle type 15: moves and slows it, shifts its height, blends size and color over
   its life, fades the last 15 frames and frees it at the end or outside the level. */
void particle_tuned_puff_update_us(Particle *particle) {
    extern f32 vec_length_us(void *);
    extern void approach_eased_us(void *, f32 *, f32, f32, f32, f32);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern u32 colour_lerp_us(u32, u32, f32);
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    TunedPuffData *data = &particle->data.tuned_puff;
    f32 drag;
    register f32 ratio;
    particle->spin += data->spin;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    drag = -vec_length_us(&data->velocity);
    approach_eased_us(&particle->data.tuned_puff.slowing, &drag, 0.0f, 0.0f, tuned_puff_drag_us * 0.00027777778450399637f, drag);
    vec_set_length_us(&data->velocity, &data->velocity, -drag);
    particle->position.z += tuned_puff_rise_us * 0.01666666753590107f;
    ratio = (f32)particle->timer / (f32)data->total_life;
    if (data->flags & 1) {
        f32 start = tuned_puff_add_end_size_us;
        f32 end = tuned_puff_add_start_size_us;
        particle->size = ((end - start) * ratio + start) * 210000.0f;
    } else {
        f32 start = tuned_puff_blend_end_size_us;
        f32 end = tuned_puff_blend_start_size_us;
        particle->size = ((end - start) * ratio + start) * 210000.0f;
    }
    particle->color = colour_lerp_us(data->end_color, data->start_color, ratio);
    if (particle->timer < 15) {
        particle->color = colour_lerp_us(particle->color & 0xFFFFFF, particle->color, (f32)particle->timer / 10.0f);
    }
    if (particle->position.x < 2.0f || particle->position.x > 1021.0f ||
        particle->position.y < 2.0f || particle->position.y > 1021.0f ||
        particle->position.z < 2.0f || particle->position.z > 1021.0f || timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
    } else if (data->slowing < 0.009999999776482582f) {
        (particle->timer)--;
    }
}
/* localdecomp:end func_L01_00461BB8 */
