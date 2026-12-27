#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_00221098.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_00463378 */
extern u8 *particle_smoke_textures[];
extern u8 *particle_type_textures[];
/* Spawns a type 2 particle that fades in at its start velocity and size, blends velocity, size
   and color to the end values, then fades out. Texture -1 means the default; bit 0x10000 of the
   texture selects additive drawing. */
Particle *particle_spawn_three_phase(vu0_v4 *pos, f32 *start_velocity, f32 *end_velocity, s32 start_color, s32 end_color, s32 fade_in_frames, s32 blend_frames, s32 fade_out_frames, s32 texture) {
    extern Particle *particle_alloc(s32);
    extern f32 rand_range(f32 low, f32 high);
    extern void vec_pack_scaled_bytes(void *, void *);
    extern void vec_unpack_biased_bytes(void *, void *);
    f32 v0[4], v1[4];
    Particle *particle = particle_alloc(2);
    ThreePhaseData *data;
    if (particle) {
        particle->position = *pos;
        particle->size = 0.0f;
        particle->color = start_color;
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        particle->spin = (s32)rand_range(particle->size,255.0f);
        if (texture == -1) {
            particle->texture = particle_smoke_textures[0][0];
        } else {
            particle->texture = particle_type_textures[texture & 0xFFFF][0];
            if (texture & 0x10000) particle->blend = 0x48;
        }
        particle->timer = fade_in_frames;
        data = &particle->data.three_phase;
        data->start_size = (s32)(start_velocity[3] * 210000.0f / 1000.0f);
        data->end_size = (s32)(end_velocity[3] * 210000.0f / 1000.0f);
        vec_pack_scaled_bytes(start_velocity, data->start_velocity);
        vec_pack_scaled_bytes(end_velocity, data->end_velocity);
        vec_unpack_biased_bytes(v0, data->start_velocity);
        vec_unpack_biased_bytes(v1, data->end_velocity);
        data->start_color = start_color;
        data->end_color = end_color;
        data->fade_in_frames = fade_in_frames;
        data->blend_frames = blend_frames;
        data->fade_out_frames = fade_out_frames;
    }
    return particle;
}
/* localdecomp:end func_L01_00463378 */
