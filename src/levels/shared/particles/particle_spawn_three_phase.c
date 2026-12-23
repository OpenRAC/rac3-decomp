#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_00221098.h"
#include "vu0.h"

typedef int Q_463218 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00463378 */
extern u8 *particle_smoke_textures[];
extern u8 *particle_type_textures[];
/* Spawns a type 2 particle that fades in at its start velocity and size, blends velocity, size
   and color to the end values, then fades out. Texture -1 means the default; bit 0x10000 of the
   texture selects additive drawing. */
u8 *particle_spawn_three_phase(Q_463218 *pos, f32 *start_velocity, f32 *end_velocity, s32 start_color, s32 end_color, s32 fade_in_frames, s32 blend_frames, s32 fade_out_frames, s32 texture) {
    extern u8 *particle_alloc(s32);
    extern f32 rand_range(f32 low, f32 high);
    extern void vec_pack_scaled_bytes(void *, void *);
    extern void vec_unpack_biased_bytes(void *, void *);
    f32 v0[4], v1[4];
    u8 *particle = particle_alloc(2);
    u8 *vars;
    if (particle) {
        *(Q_463218 *)(particle+0x10) = *pos;
        *(f32 *)(particle+0xC) = 0.0f;
        *(s32 *)(particle+4) = start_color;
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        particle[8] = (s32)rand_range(*(f32 *)(particle+0xC),255.0f);
        if (texture == -1) {
            particle[2] = particle_smoke_textures[0][0];
        } else {
            particle[2] = particle_type_textures[texture & 0xFFFF][0];
            if (texture & 0x10000) particle[3] = 0x48;
        }
        *(s16 *)(particle+0xA) = fade_in_frames;
        vars = particle+0x20;
        *(s16 *)(vars+0x16) = (s32)(start_velocity[3] * 210000.0f / 1000.0f);
        *(s16 *)(vars+0x18) = (s32)(end_velocity[3] * 210000.0f / 1000.0f);
        vec_pack_scaled_bytes(start_velocity, vars);
        vec_pack_scaled_bytes(end_velocity, vars+4);
        vec_unpack_biased_bytes(v0, vars);
        vec_unpack_biased_bytes(v1, vars+4);
        *(s32 *)(vars+8) = start_color;
        *(s32 *)(vars+0xC) = end_color;
        *(s16 *)(vars+0x10) = fade_in_frames;
        *(s16 *)(vars+0x12) = blend_frames;
        *(s16 *)(vars+0x14) = fade_out_frames;
    }
    return particle;
}
/* localdecomp:end func_L01_00463378 */
