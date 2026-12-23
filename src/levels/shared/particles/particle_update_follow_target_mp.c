#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005CDE10 */
extern s32 timer_tick_short(void *);
extern void particle_free(u8 *);

/* Updates a type 59 particle: in follow mode 1 places it at its target's position plus the
   stored offset, and frees it when its lifetime ends. */
void particle_update_follow_target_mp(u8 *particle) {
    u8 *data = particle + 0x20;

    if (*(s32 *)(data + 0x10) == 1 && *(u8 **)(data + 0x14) != 0) {
        __asm__ __volatile__(
            "lqc2 $vf1, 0x10(%0)\n"
            "lqc2 $vf2, 0x20(%1)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0x10(%1)\n"
            : : "r"(*(u8 **)(data + 0x14)), "r"(particle) : "memory");
    }
    if (timer_tick_short(particle + 0xA) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005CDE10 */
