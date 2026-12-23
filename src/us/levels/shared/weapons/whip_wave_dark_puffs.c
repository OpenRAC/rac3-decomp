#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_00393BC0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_395020;
typedef struct { u8 pad0[0xD4]; u8 *puff_tex; u8 pad1[0x184 - 0xD8]; u8 *rock_tex; } WhipWaveParticleTextures;
extern f32 whip_wave_puff_size_min_us;
__asm__(".extern D_L01_001DE0C8, 4");
extern f32 whip_wave_puff_size_max_us;
__asm__(".extern D_L01_001DE0CC, 4");
extern WhipWaveParticleTextures particle_type_textures_us;
extern s32 level_current_us;
extern void vec_random_direction_length(V4_395020 *v, f32 a, f32 b);
extern f32 func_0037E250(f32 a, f32 b);
extern f32 rand_range_signed(f32 a, f32 b);
extern s32 func_0037E1D8(s32 a);
extern u8 *particle_spawn_sprite(void *pos, V4_395020 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, f32 c, s32 g);

/* whip_wave_dark_puffs: four casts of black then violet puffs from the V5 shock wave */
void whip_wave_dark_puffs_us(void *pos) {
    V4_395020 vel;
    f32 up, size, scale;
    s32 i, d;
    u8 *p;

    for (i = 3; i >= 0; i--) {
        vec_random_direction_length(&vel, 0.0250000022f, 0.0666666701f);
        up = vel.z;
        up = fabs_asm(up);
        up += func_0037E250(1.0f, 3.0f) * 0.0166666675f;
        vel.z = up;
        size = func_0037E250(whip_wave_puff_size_min_us, whip_wave_puff_size_max_us);
        func_0037E1D8(3);
        switch (level_current_us) {
        case 0x29: func_0037E1D8(3); break;
        case 0x2A: func_0037E1D8(3); break;
        }
        scale = 1.25f;
        d = (s32)rand_range_signed(2.0f, 3.0f);
        p = particle_spawn_sprite(pos, &vel, 0x3C, 0, d, 0x7F, 0x7F,
                              func_0037E250(0.800000011921f, scale) * 210000.0f * size, size * 2100.0f, 0.00433333358f, 6);
        if (p != 0) {
            p[3] = 0x44;
            p[2] = particle_type_textures_us.puff_tex[0];
        }
        d = (s32)rand_range_signed(2.0f, 3.0f);
        p = particle_spawn_sprite(pos, &vel, 0x3C, 0x7C0030, d, 0x30, 0x30,
                              func_0037E250(0.800000011921f, scale) * 210000.0f * scale * size, size * 4200.0f, 0.00433333358f, 0);
        if (p != 0) {
            p[3] = 0x44;
            p[2] = particle_type_textures_us.puff_tex[0];
        }
    }
}
/* localdecomp:end func_L01_00393BC0 */
