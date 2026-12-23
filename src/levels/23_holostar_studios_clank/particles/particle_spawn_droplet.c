#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L23_00453470 */
extern u8 *particle_alloc(s32);
extern float rand_range(float, float);
extern u8 *particle_texture_lists_holostar[];
/* Spawns a type 0x32 particle at `position` moving with `velocity`, with a random starting
   rotation and spin. `floor_z` is probably the height it stops at and `gravity` its gravity.
   Returns the particle or 0. */
u8 *particle_spawn_droplet(void *position, void *velocity, s32 word, s32 color, float sprite_size, float floor_z, s32 texture_index, float gravity) {
    u8 *particle = particle_alloc(0x32);
    u8 *data;
    if (particle) {
        data = particle + 0x20;
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        particle[9] = 0x41;
        particle[3] = 0x44;
        particle[1] = 0;
        particle[2] = particle_texture_lists_holostar[0][texture_index];
        *(s32 *)(particle + 4) = color;
        *(float *)(particle + 0xC) = sprite_size * 210000.0f;
        particle[8] = (s32)rand_range(0.0f, 255.0f);
        *(s16 *)(particle + 0xA) = 12;
        *(u128_t *)data = *(u128_t *)velocity;
        *(s32 *)(data + 0x1C) = word;
        *(float *)(data + 0x10) = floor_z;
        *(s32 *)(data + 0x14) = (s32)rand_range(-3.0f, 3.0f);
        *(float *)(data + 0x18) = gravity;
    }
    return particle;
}
/* localdecomp:end func_L23_00453470 */
