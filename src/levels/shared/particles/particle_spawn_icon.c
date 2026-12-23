#include "common.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_0045E1A8 */
extern u8 *particle_icon_textures[];
extern u8 *particle_alloc(s32);

/* Creates a type 0x29 particle at pos, belonging to owner, with a texture from a table, a color
   and a size. Blend 0xFF takes the blend settings from the mode bits (bit 0 additive). Returns
   the particle, or 0. */
u8 *particle_spawn_icon(u8 *pos, u8 *owner, s32 texture_index, s32 colour, u8 mode, s16 t1, u8 blend, f32 size)
{
    u8 *particle;
    u8 *data;

    particle = particle_alloc(0x29);
    if (particle != 0) {
        data = particle + 0x20;
        *(u128_t *)(particle + 0x10) = *(u128_t *)pos;
        *(s32 *)(particle + 4) = colour;
        if (blend == 0xFF) {
            particle[9] = (mode >> 5) * 16 + 4;
            if (mode & 1)
                particle[3] = 0x48;
            else
                particle[3] = 0x44;
        } else {
            particle[9] = mode;
            particle[3] = blend;
        }
        particle[1] = 0;
        particle[2] = particle_icon_textures[0][texture_index];
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        *(s16 *)(particle + 0xA) = t1;
        particle[8] = 0xA0;
        *(u8 **)data = owner;
    }
    return particle;
}
/* localdecomp:end func_L19_0045E1A8 */
