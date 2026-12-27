#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

extern Particle *particle_alloc(int);
extern int random_next(void);
extern u8 *glow_particle_textures[];
__asm__(".extern D_L01_00221204, 16");

/* localdecomp:start func_L01_004708C8 */
/* Spawns a glow (particle type 0x5B) that goes from color to end_color over life frames, flying
   with velocity under gravity; with sheds_sparks set it throws off fire puffs. color -1 for
   blend means 0x48, and texture index -1 the first entry. Returns the particle, or 0 (also when
   life is 0). */
Particle *particle_spawn_glow(vu0_v4 *pos, vu0_v4 *velocity, int start_color, int end_color,
                                 int life, int sheds_sparks, int texture_index, int blend, int carry,
                                 float size, float gravity_scale)
{
    Particle *particle;
    FirePuffData *data;

    if (!life) {
        return 0;
    }
    particle = particle_alloc(0x5b);
    if (particle) {
        particle->position = *pos;
        particle->position.w = (float)carry;
        particle->color = start_color;
        particle->draw_range = 0xa4;
        if (blend != -1) {
            particle->blend = blend;
        } else {
            particle->blend = 0x48;
        }
        particle->shape = 0;
        particle->size = size;
        particle->spin = random_next();
        if (texture_index == -1) {
            particle->texture = glow_particle_textures[0][0];
        } else {
            particle->texture = glow_particle_textures[0][texture_index];
        }
        particle->timer = life;
        data = &particle->data.fire_puff;
        data->total_life = life;
        data->start_size = size;
        data->start_color = start_color;
        data->end_color = end_color;
        data->sheds = sheds_sparks;
        data->velocity = *velocity;
        data->velocity.w = gravity_scale * 0.00040000001899898052f;
    }
    return particle;
}
/* localdecomp:end func_L01_004708C8 */
