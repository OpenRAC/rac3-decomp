#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CDCF0 */

extern u8 *particle_texture_table[];
extern Particle *part_alloc(s32);

/* Spawns a type 59 particle. In follow mode 1 with a target moby it keeps its offset from the
   target, so it can move with it. Returns the particle, or 0 if none is free. */
Particle *particle_spawn_still_mp(vu0_v4 *position, s32 color, u8 roll, s32 texture_index, s32 normal_blend, s32 life, s32 follow_mode, u8 *target, f32 size) {
    Particle *particle;
    StillData *data;

    particle = part_alloc(59);
    if (particle != 0) {
        data = &particle->data.still;
        data->mode = follow_mode;
        data->anchor = target;
        if (follow_mode == 1 && target != 0) {
            __asm__ __volatile__(
                "lqc2 $vf2, 0x10(%1)\n"
                "lqc2 $vf1, 0(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, 0x20(%0)\n"
                : : "r"(particle), "r"(target), "r"(position) : "memory");
        }
        particle->position = *position;
        particle->color = color;
        particle->draw_range = 0x21;
        particle->blend = normal_blend ? 0x44 : 0x48;
        particle->spin = roll;
        particle->shape = 0;
        particle->size = size * 210000.0f;
        particle->texture = *particle_texture_table[texture_index];
        particle->timer = life;
    }
    return particle;
}
/* localdecomp:end func_L39_005CDCF0 */
