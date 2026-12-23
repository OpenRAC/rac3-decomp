#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L06_00353E08 */
typedef int u128_t __attribute__((mode(TI)));

extern void megabot_thruster_blast(u8 *, u8 *);
extern void megabot_turret_points(u8 *, u8 *, f32 *, f32 *);
extern void particle_spawn_jet(s32, f32 *, f32 *, s32 *, s32);
extern void megabot_spawn_ground_dust(u8 *, u8 *, f32 *, s32);
extern s32 megabot_burst_effect_us;
__asm__(".extern D_L06_001DD348, 4");

/* Spawns paired jet particles (particle_spawn_jet) at two points from helper `megabot_turret_points`, at
 * two heights below the position at +0x110, then calls `megabot_spawn_ground_dust` for each point. */
void megabot_thruster_takeoff_burst(u8 *a0, u8 *a1) {
    f32 va[4];
    f32 vb[4];
    f32 vc[4];

    megabot_thruster_blast(a0, a1);
    megabot_turret_points(a0, a1, va, vb);
    *(u128_t *)vc = *(u128_t *)(a1 + 0x110);
    vc[2] += -0.3f;
    particle_spawn_jet(0, va, vc, &megabot_burst_effect_us, 1);
    particle_spawn_jet(0, vb, vc, &megabot_burst_effect_us, 1);
    vc[2] += -0.075f;
    particle_spawn_jet(0, va, vc, &megabot_burst_effect_us, 1);
    particle_spawn_jet(0, vb, vc, &megabot_burst_effect_us, 1);
    megabot_spawn_ground_dust(a0, a1, va, 0x14);
    megabot_spawn_ground_dust(a0, a1, vb, 0x14);
}
/* localdecomp:end func_L06_00353E08 */
