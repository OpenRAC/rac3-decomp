#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005CDCF0 */
typedef int s128 __attribute__((mode(TI)));

extern u8 *particle_texture_table[];
extern void *part_alloc(s32);

/* Spawns a type 59 particle. In follow mode 1 with a target moby it keeps its offset from the
   target, so it can move with it. Returns the particle, or 0 if none is free. */
u8 *particle_spawn_still_mp(s128 *position, s32 color, u8 roll, s32 texture_index, s32 normal_blend, s32 life, s32 follow_mode, u8 *target, f32 size) {
    u8 *particle;
    u8 *data;

    particle = part_alloc(59);
    if (particle != 0) {
        data = particle + 0x20;
        *(s32 *)(data + 0x10) = follow_mode;
        *(u8 **)(data + 0x14) = target;
        if (follow_mode == 1 && target != 0) {
            __asm__ __volatile__(
                "lqc2 $vf2, 0x10(%1)\n"
                "lqc2 $vf1, 0(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, 0x20(%0)\n"
                : : "r"(particle), "r"(target), "r"(position) : "memory");
        }
        *(s128 *)(particle + 0x10) = *position;
        *(s32 *)(particle + 4) = color;
        particle[9] = 0x21;
        particle[3] = normal_blend ? 0x44 : 0x48;
        particle[8] = roll;
        particle[1] = 0;
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        particle[2] = *particle_texture_table[texture_index];
        *(s16 *)(particle + 0xA) = life;
    }
    return particle;
}
/* localdecomp:end func_L39_005CDCF0 */
