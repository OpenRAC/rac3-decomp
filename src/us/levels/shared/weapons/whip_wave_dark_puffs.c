#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_weapons.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_00393BC0 */
#include "vu0.h"
extern f32 whip_wave_puff_size_min_us;
__asm__(".extern D_L01_001DE0C8, 4");
extern f32 whip_wave_puff_size_max_us;
__asm__(".extern D_L01_001DE0CC, 4");
extern struct ParticleTypeTextures particle_type_textures_us;
extern s32 level_current_us;
extern void vec_random_direction_length(vu0_v4 *v, f32 a, f32 b);
extern f32 rand_range_us(f32 a, f32 b);
extern f32 rand_range_signed_us(f32 a, f32 b);
extern s32 rand_below_us(s32 a);
extern struct Particle *particle_spawn_sprite_us(void *pos, vu0_v4 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, f32 c, s32 g);

/* Four casts of black then violet puffs from the V5 shock wave. */
void whip_wave_dark_puffs_us(void *pos) {
    vu0_v4 vel;
    f32 up, size, scale;
    s32 i, d;
    struct Particle *p;

    for (i = 3; i >= 0; i--) {
        vec_random_direction_length(&vel, 0.0250000022f, 0.0666666701f);
        up = vel.z;
        up = fabs_asm(up);
        up += rand_range_us(1.0f, 3.0f) * 0.0166666675f;
        vel.z = up;
        size = rand_range_us(whip_wave_puff_size_min_us, whip_wave_puff_size_max_us);
        rand_below_us(3);
        switch (level_current_us) {
        case 0x29: rand_below_us(3); break;
        case 0x2A: rand_below_us(3); break;
        }
        scale = 1.25f;
        d = (s32)rand_range_signed_us(2.0f, 3.0f);
        p = particle_spawn_sprite_us(pos, &vel, 0x3C, 0, d, 0x7F, 0x7F,
                              rand_range_us(0.800000011921f, scale) * 210000.0f * size, size * 2100.0f, 0.00433333358f, 6);
        if (p != 0) {
            p->blend = 0x44;
            p->texture = particle_type_textures_us.texture[0];
        }
        d = (s32)rand_range_signed_us(2.0f, 3.0f);
        p = particle_spawn_sprite_us(pos, &vel, 0x3C, 0x7C0030, d, 0x30, 0x30,
                              rand_range_us(0.800000011921f, scale) * 210000.0f * scale * size, size * 4200.0f, 0.00433333358f, 0);
        if (p != 0) {
            p->blend = 0x44;
            p->texture = particle_type_textures_us.texture[0];
        }
    }
}
/* localdecomp:end func_L01_00393BC0 */
