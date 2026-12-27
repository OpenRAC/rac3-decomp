#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00561630 */


extern f32 mp_shot_explosion_scale;
extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns an explosion at pos. When the projectile's pvars +0x2C is positive it passes +0x18 and
   +0x2C to the explosion, otherwise 0 and 2.0. */
void projectile_explode_mp(struct Moby *moby, u8 *pos) {
    MpShotExplosionVars *pvars = *(MpShotExplosionVars **)&moby->pvar;
    if (pvars->damage_radius > 0.0f) {
        explosion_spawn(pos, 0, 0, 20, 20, 10, 45, 0, mp_shot_explosion_scale, 0.0f, (f32)pvars->damage, pvars->damage_radius,
                          0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    } else {
        explosion_spawn(pos, 0, 0, 20, 20, 10, 45, 0, mp_shot_explosion_scale, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
}
/* localdecomp:end func_L39_00561630 */
