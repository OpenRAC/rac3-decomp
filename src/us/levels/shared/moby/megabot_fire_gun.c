#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_U_L06_00351718 */
extern vu0_v4 zero_vector_megabot __attribute__((section(".sdata")));
extern void megabot_cannon_muzzle(u8 *, u8 *, s32, void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void megabot_spawn_shot_us(u8 *, void *, void *, s32, f32, f32);
extern void particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);

/*
 * Fires one energy shot from the gun on side a2: takes the muzzle position and direction from the
 * part, launches the projectile with the pvars damage and adds a sparkle at the muzzle.
 */
void megabot_fire_gun_us(u8 *a0, struct MegabotFireGunVars *a1, s32 a2) {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30[4];
    megabot_cannon_muzzle(a0, a1, a2, v30, &pos, &v10);
    vec_scale_us(&v20, &v10, 0.5833333730697632f);
    megabot_spawn_shot_us(a0, &pos, &v20, a1->texture,
                      -fast_atan2_us(vec_length_xy_us(v30), v30[0].z), (f32)a1->damage);
    particle_spawn_sparkle(&pos, 10, 0x5F007000, 0, 2, &zero_vector_megabot, 0, 4.0f, 5.0f, 0.0f);
}
/* localdecomp:end func_U_L06_00351718 */
