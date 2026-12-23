#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004729D8 */
typedef int Q_004729D8 __attribute__((mode(TI)));

extern u8 *particle_packed_frames_texture[];
extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);

/* Spawns particle type 0x6C with two vectors, random packed frame numbers and four motion bytes
   in units of 1/128 (each picked at random when passed as 0). tex 1 to 14 fixes the upper
   nibble, which also sets the alpha. Returns the particle, or 0. */
u8 *particle_spawn_packed_frames(Q_004729D8 *pos, f32 *vec_a, f32 *vec_b, s32 blend, s32 life, u8 c1E, u8 c1F, u8 c1C, u8 c1D, u8 tex, f32 scale)
{
    u8 *particle = particle_alloc(0x6C);
    u8 *data;
    f32 *data_vec_b;
    s32 low_nibble, high_nibble;
    if (particle != 0) {
        *(Q_004729D8 *)(particle + 0x10) = *pos;
        particle[3] = blend;
        particle[1] = 0;
        particle[9] = 0x44;
        data = particle + 0x20;
        particle[8] = rand_below(0xFF);
        data_vec_b = (f32 *)(particle + 0x30);
        particle[2] = *particle_packed_frames_texture[0];
        *(s16 *)(particle + 0xA) = life;
        ((f32 *)data)[0] = vec_a[0];
        ((f32 *)data)[1] = vec_a[1];
        ((f32 *)data)[2] = vec_a[2];
        data_vec_b[0] = vec_b[0];
        data_vec_b[1] = vec_b[1];
        data_vec_b[2] = vec_b[2];
        low_nibble = rand_int(0, 0xB);
        if (tex != 0 && tex < 15) high_nibble = tex;
        else high_nibble = rand_int(0, 0xF);
        data[0xC] = low_nibble | (high_nibble << 4);
        data[0xD] = rand_int(1, 4) << 4;
        data[0xE] = life;
        if (c1E == 0) data[0x1E] = (s32)(rand_range(0.3f, 0.5f) * 128.0f);
        else data[0x1E] = c1E;
        if (c1F == 0) data[0x1F] = (s32)(rand_range(1.0f, 2.0f) * 128.0f);
        else data[0x1F] = c1F;
        if (c1C == 0) data[0x1C] = (s32)(rand_range(0.9f, 1.1f) * 0.10000001f * 128.0f);
        else data[0x1C] = c1C;
        if (c1D == 0) data[0x1D] = (s32)(rand_range(0.0f, 0.0125f) * 128.0f);
        else data[0x1D] = c1D;
        data[0xF] = (s32)(scale * 128.0f);
        *(s32 *)(particle + 4) = ((high_nibble + 0x70) << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_004729D8 */
