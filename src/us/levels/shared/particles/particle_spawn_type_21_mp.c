#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C6678 */
extern Particle *func_003CD108_005C6678(int);
extern int mp_rand_us(void);
extern unsigned char *particle_type_21_texture_mp_us[];

/* Allocates an effect record (id 0x15) holding a position, a second vector, an id, a value and a
 * float, and returns it; returns 0 when a4 is 0 or no record is free. */
Particle *particle_spawn_type_21_mp_us(vu0_v4 *a0, vu0_v4 *a1, int a2, int a3, int a4, int a5, float f)
{
    Particle *particle;
    FirePuffData *data;

    if (a4 == 0)
        return 0;
    particle = func_003CD108_005C6678(0x15);
    if (particle != 0) {
        particle->position = *a0;
        particle->color = a2;
        particle->shape = 0;
        particle->size = f;
        particle->draw_range = 0xA4;
        particle->blend = 0x48;
        particle->spin = mp_rand_us();
        data = &particle->data.fire_puff;
        particle->texture = **particle_type_21_texture_mp_us;
        particle->timer = a4;
        data->total_life = a4;
        data->start_size = f;
        data->start_color = a2;
        data->end_color = a3;
        data->sheds = a5;
        data->velocity = *a1;
    }
    return particle;
}
/* localdecomp:end func_L39_005C6678 */
