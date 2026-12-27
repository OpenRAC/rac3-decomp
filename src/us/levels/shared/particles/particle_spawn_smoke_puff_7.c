#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00461960 */
extern f32 tuned_puff_add_start_size_us;
__asm__(".extern D_L01_001D7EE8, 4");
extern s32 tuned_puff_add_min_life_us;
__asm__(".extern D_L01_001D7EF0, 4");
extern s32 tuned_puff_add_max_life_us;
__asm__(".extern D_L01_001D7EF4, 4");
extern u32 tuned_puff_add_start_colour_a_us;
__asm__(".extern D_L01_001D7ED8, 4");
extern u32 tuned_puff_add_start_colour_b_us;
__asm__(".extern D_L01_001D7EDC, 4");
extern u32 tuned_puff_add_end_colour_a_us;
__asm__(".extern D_L01_001D7EE0, 4");
extern u32 tuned_puff_add_end_colour_b_us;
__asm__(".extern D_L01_001D7EE4, 4");
extern f32 tuned_puff_blend_start_size_us;
__asm__(".extern D_L01_001D7EC8, 4");
extern s32 tuned_puff_blend_min_life_us;
__asm__(".extern D_L01_001D7ED0, 4");
extern s32 tuned_puff_blend_max_life_us;
__asm__(".extern D_L01_001D7ED4, 4");
extern u32 tuned_puff_blend_start_colour_a_us;
__asm__(".extern D_L01_001D7EB8, 4");
extern u32 tuned_puff_blend_start_colour_b_us;
__asm__(".extern D_L01_001D7EBC, 4");
extern u32 tuned_puff_blend_end_colour_a_us;
__asm__(".extern D_L01_001D7EC0, 4");
extern u32 tuned_puff_blend_end_colour_b_us;
__asm__(".extern D_L01_001D7EC4, 4");
extern u8 *particle_tuned_puff_add_textures_us[];
extern u8 *particle_split_smoke_textures_us[];
/* Spawns a type 12 sprite at pos with velocity vel, with color, size and life drawn from one of
   two tuning sets: additive when flags bit 0 is set, else blended. */
Particle *particle_spawn_tuned_puff_us(vu0_v4 *pos, vu0_v4 *vel, u8 flags, f32 size) {
    extern Particle *func_L01_0045E440(s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern u32 colour_lerp_us(u32, u32, f32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_signed_us(f32, f32);
    Particle *particle = func_L01_0045E440(12, 0);
    TunedPuffData *data;
    if (particle) {
        particle->position = *pos;
        data = &particle->data.tuned_puff;
        particle->data.tuned_puff.velocity = *vel;
        if (flags & 1) {
            f32 one = 1.0f, zero = 0.0f;
            f32 initialSize = tuned_puff_add_start_size_us;
            f32 low = (f32)tuned_puff_add_min_life_us;
            f32 high = (f32)tuned_puff_add_max_life_us;
            particle->color = tuned_puff_add_start_colour_a_us;
            particle->size = initialSize * 210000.0f;
            particle->timer = rand_range_us(low, high);
            data->start_color = colour_lerp_us(tuned_puff_add_start_colour_a_us, tuned_puff_add_start_colour_b_us, rand_range_us(zero, one));
            data->end_color = colour_lerp_us(tuned_puff_add_end_colour_a_us, tuned_puff_add_end_colour_b_us, rand_range_us(zero, one));
            {
                u8 texture = particle_tuned_puff_add_textures_us[0][0];
                particle->blend = 0x48;
                particle->texture = texture;
            }
        } else {
            f32 zero = 0.0f, one = 1.0f;
            f32 initialSize = tuned_puff_blend_start_size_us;
            f32 low = (f32)tuned_puff_blend_min_life_us;
            f32 high = (f32)tuned_puff_blend_max_life_us;
            particle->color = tuned_puff_blend_start_colour_a_us;
            particle->size = initialSize * 210000.0f;
            particle->timer = rand_range_us(low, high);
            data->start_color = colour_lerp_us(tuned_puff_blend_start_colour_a_us, tuned_puff_blend_start_colour_b_us, rand_range_us(zero, one));
            data->end_color = colour_lerp_us(tuned_puff_blend_end_colour_a_us, tuned_puff_blend_end_colour_b_us, rand_range_us(zero, one));
            {
                u8 texture = particle_split_smoke_textures_us[0][rand_below_us(8)];
                particle->blend = 0x44;
                particle->texture = texture;
            }
        }
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->spin = rand_below_us(255);
        data->spin = rand_range_signed_us(1.0f, 4.0f);
        data->slowing = size;
        data->flags = flags;
        if (flags & 4) particle->timer /= 2;
        data->total_life = particle->timer;
    }
    return particle;
}
/* localdecomp:end func_L01_00461960 */
