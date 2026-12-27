#include "common.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L19_0045E1A8 */
extern u8 *particle_icon_textures[];
extern Particle *particle_alloc(s32);

/* Creates a type 0x29 particle at pos, belonging to owner, with a texture from a table, a color
   and a size. Blend 0xFF takes the blend settings from the mode bits (bit 0 additive). Returns
   the particle, or 0. */
Particle *particle_spawn_icon(u8 *pos, struct Moby *owner, s32 texture_index, s32 colour, u8 mode, s16 t1, u8 blend, f32 size)
{
    Particle *particle;
    IconData *data;

    particle = particle_alloc(0x29);
    if (particle != 0) {
        data = &particle->data.icon;
        *(vu0_q *)&particle->position = *(vu0_q *)pos;
        particle->color = colour;
        if (blend == 0xFF) {
            particle->draw_range = (mode >> 5) * 16 + 4;
            if (mode & 1)
                particle->blend = 0x48;
            else
                particle->blend = 0x44;
        } else {
            particle->draw_range = mode;
            particle->blend = blend;
        }
        particle->shape = 0;
        particle->texture = particle_icon_textures[0][texture_index];
        particle->size = size * 210000.0f;
        particle->timer = t1;
        particle->spin = 0xA0;
        data->owner = owner;
    }
    return particle;
}
/* localdecomp:end func_L19_0045E1A8 */
