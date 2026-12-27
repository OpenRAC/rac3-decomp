#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CDE10 */
extern s32 timer_tick_short(void *);
extern void particle_free(Particle *);

/* Updates a type 59 particle: in follow mode 1 places it at its target's position plus the
   stored offset, and frees it when its lifetime ends. */
void particle_update_follow_target_mp(Particle *particle) {
    StillData *data = &particle->data.still;

    if (data->mode == 1 && data->anchor != 0) {
        __asm__ __volatile__(
            "lqc2 $vf1, 0x10(%0)\n"
            "lqc2 $vf2, 0x20(%1)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0x10(%1)\n"
            : : "r"(data->anchor), "r"(particle) : "memory");
    }
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005CDE10 */
