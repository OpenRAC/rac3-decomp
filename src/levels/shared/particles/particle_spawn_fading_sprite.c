#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004437E8 */
typedef int u128_004437E8 __attribute__((mode(TI)));

extern u8 *fading_sprite_particle_textures[];
extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);

/* Spawns a type 0x7D sprite particle whose size goes from size to end over its life, with a
   start and an end color and a random spin. Returns it, or 0. */
u8 *particle_spawn_fading_sprite(void *position, s32 color, s32 end_color, s32 life, f32 size, f32 end_size) {
    u8 *particle = particle_alloc(0x7D);
    u8 *data;

    if (particle != 0) {
        *(u128_004437E8 *)(particle + 0x10) = *(u128_004437E8 *)position;
        *(s32 *)(particle + 4) = color;
        data = particle + 0x20;
        particle[9] = 0x44;
        particle[1] = 0;
        particle[3] = 0x44;
        particle[2] = *fading_sprite_particle_textures[0];
        *(s16 *)(particle + 0xA) = life;
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        particle[8] = rand_below(0xFF);
        *(s32 *)(data + 4) = color;
        *(s32 *)(data + 8) = end_color;
        *(f32 *)(data + 0) = (end_size - size) / (f32)life * 210000.0f;
        *(f32 *)(data + 0xC) = 1.0f / (f32)life;
    }
    return particle;
}
/* localdecomp:end func_L30_004437E8 */
