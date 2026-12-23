#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00458A70 */
typedef int u128_00458A70 __attribute__((mode(TI)));
extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);
extern u8 *particle_spin_textures_phoenix[];

/* Spawns a type 0x30 particle at pos moving at vel, with a life in frames, size, color (it
   starts transparent) and spin. Returns it, or 0. */
u8 *particle_spawn_spin(u128_00458A70 *pos, u128_00458A70 *vel, s32 life, s32 spin, s32 color, f32 size) {
    u8 *particle = particle_alloc(0x30);
    if (particle != 0) {
        s32 rgb = color & 0xFFFFFF;
        u8 *q;
        *(u128_00458A70 *)(particle + 0x10) = *pos;
        particle[9] = 0x12;
        particle[3] = 0x44;
        *(s32 *)(particle + 4) = rgb;
        particle[1] = 0;
        particle[2] = *particle_spin_textures_phoenix[0];
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        particle[8] = rand_below(0x100);
        q = particle + 0x20;
        *(u128_00458A70 *)(particle + 0x20) = *vel;
        *(f32 *)(q + 0x10) = 2.0f / (f32)life;
        *(s16 *)(particle + 0xA) = life;
        *(s16 *)(q + 0x1C) = spin;
        *(s32 *)(q + 0x14) = rgb;
        *(s32 *)(q + 0x18) = color;
    }
    return particle;
}
/* localdecomp:end func_L03_00458A70 */
