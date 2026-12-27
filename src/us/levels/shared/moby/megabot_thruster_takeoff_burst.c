#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L06_00353E08 */

extern void megabot_thruster_blast_us(u8 *, u8 *);
extern void megabot_turret_points(u8 *, u8 *, f32 *, f32 *);
extern void particle_spawn_jet(s32, f32 *, f32 *, s32 *, s32);
extern void megabot_spawn_ground_dust_us(u8 *, u8 *, f32 *, s32);
extern s32 megabot_burst_effect_us;
__asm__(".extern D_L06_001DD348, 4");

/*
 * Spawns paired jet particles (particle_spawn_jet) at two points from helper
 * `megabot_turret_points`, at two heights below the position, then calls
 * `megabot_spawn_ground_dust_us` for each point.
 */
void megabot_thruster_takeoff_burst_us(u8 *a0, struct MegabotFireMortarVars *a1) {
    f32 va[4];
    f32 vb[4];
    f32 vc[4];

    megabot_thruster_blast_us(a0, a1);
    megabot_turret_points(a0, a1, va, vb);
    *(vu0_q *)vc = *(vu0_q *)&a1->jet_velocity;
    vc[2] += -0.3f;
    particle_spawn_jet(0, va, vc, &megabot_burst_effect_us, 1);
    particle_spawn_jet(0, vb, vc, &megabot_burst_effect_us, 1);
    vc[2] += -0.075f;
    particle_spawn_jet(0, va, vc, &megabot_burst_effect_us, 1);
    particle_spawn_jet(0, vb, vc, &megabot_burst_effect_us, 1);
    megabot_spawn_ground_dust_us(a0, a1, va, 0x14);
    megabot_spawn_ground_dust_us(a0, a1, vb, 0x14);
}
/* localdecomp:end func_L06_00353E08 */
