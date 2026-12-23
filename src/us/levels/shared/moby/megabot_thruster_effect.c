#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L06_00354A40 (src/levels/shared/L06_00351930.c) */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L06_00353D40 */
extern void megabot_turret_points(s32, u8 *, void *, void *);
extern void particle_spawn_jet(s32, void *, void *, void *, s32);
extern void megabot_spawn_ground_dust(u8 *, u8 *, void *, s32);
__asm__(".extern D_L06_001DD338, 4");
extern u8 D_L06_001DD338;

/* Computes two points of a moby with `megabot_turret_points`, spawns a jet particle at each with
 * particle_spawn_jet, then calls `megabot_spawn_ground_dust` for each. */
void megabot_thruster_effect(u8 *a0, u8 *a1) {
    u128_t t[3];
    t[2] = *(u128_t *)(a1 + 0x110);
    ((float *)&t[2])[2] += -0.3f;
    megabot_turret_points((s32)a0, a1, &t[0], &t[1]);
    particle_spawn_jet(0, &t[0], &t[2], &D_L06_001DD338, 1);
    particle_spawn_jet(0, &t[1], &t[2], &D_L06_001DD338, 1);
    megabot_spawn_ground_dust(a0, a1, &t[0], 1);
    megabot_spawn_ground_dust(a0, a1, &t[1], 1);
}
/* localdecomp:end func_L06_00353D40 */
