#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of the PAL function at the same position (L06 shared, @ps2as) */
/* localdecomp:start func_L06_00353F28 */
extern u8 megabot_burst_effect_us[0x30] __attribute__((section(".sdata")));
__asm__(".extern D_L06_001DD348, 8");
extern void megabot_thruster_blast(u8 *, u8 *);
extern void megabot_turret_points(u8 *, u8 *, void *, void *);
extern void particle_spawn_jet(void *, void *, void *, void *, s32);
extern void megabot_spawn_ground_dust(u8 *, u8 *, void *, s32);

/* Spawns four jet particles at two points derived from the record (two heights) and calls
 * `megabot_spawn_ground_dust` for each point with 0x14. */
void megabot_thruster_end_burst(u8 *obj, u8 *rec) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;

    megabot_thruster_blast(obj, rec);
    megabot_turret_points(obj, rec, &a, &b);
    c = *(vu0_v4 *)(rec + 0x110);
    c.z = c.z + -0.3f;
    particle_spawn_jet(0, &a, &c, megabot_burst_effect_us, 1);
    particle_spawn_jet(0, &b, &c, megabot_burst_effect_us, 1);
    c.z = c.z + -0.075f;
    particle_spawn_jet(0, &a, &c, megabot_burst_effect_us, 1);
    particle_spawn_jet(0, &b, &c, megabot_burst_effect_us, 1);
    megabot_spawn_ground_dust(obj, rec, &a, 0x14);
    megabot_spawn_ground_dust(obj, rec, &b, 0x14);
}
/* localdecomp:end func_L06_00353F28 */
