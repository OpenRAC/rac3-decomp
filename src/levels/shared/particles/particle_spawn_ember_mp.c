#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D3B70 */
typedef int u128_005D3B70 __attribute__((mode(TI)));

typedef struct EmberMotionSpawn {
    u128_005D3B70 v;
    s32 w10;
} EmberMotionSpawn;

typedef struct EmberParticleSpawn {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w4;
    u8 b8;
    u8 b9;
    s16 h0A;
    f32 f0C;
    u128_005D3B70 v10;
    EmberMotionSpawn q;
} EmberParticleSpawn;

extern u8 *mp_ember_particle_textures[];
extern void *part_alloc(s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);

/* Spawns a type 109 particle (probably an orange ember) with random roll, lifetime, alpha and
   shade. `blend` is its blend mode. Returns the particle, or 0 if none is free. */
void *particle_spawn_ember_mp(void *position, void *velocity, s32 blend, f32 size) {
    EmberParticleSpawn *particle;
    EmberMotionSpawn *data;

    particle = part_alloc(0x6D);
    if (particle != 0) {
        u128_005D3B70 pos = *(u128_005D3B70 *)position;
        s32 value = 0x44;
        do {
            particle->b3 = blend;
            particle->v10 = pos;
            particle->b1 = 0;
            data = &particle->q;
            particle->b9 = value;
            particle->b8 = rand_below_mp(0xFF);
            particle->h0A = (rand_int_mp(5, 0x32) * 5 + 2) / 6;
            data->v = *(u128_005D3B70 *)velocity;
            particle->f0C = size * 210000.0f * 2.5f;
            data->w10 = rand_int_mp(0x40, 0x80);
            particle->b2 = *mp_ember_particle_textures[0];
            particle->w4 = colour_lerp(0x103080, 0, rand_range_mp(0.0f, 0.5f)) | (data->w10 << 24);
        } while (0);
    }
    return particle;
}
/* localdecomp:end func_L39_005D3B70 */
