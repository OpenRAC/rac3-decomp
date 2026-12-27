#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L30_003A1A68 */
extern f32 vidcomic_enemy_debris_speed_min;
extern f32 vidcomic_enemy_debris_speed_max;
extern f32 vidcomic_enemy_debris_rise_min;
extern f32 vidcomic_enemy_debris_rise_max;
extern void vec_scale(GatlingVec4 *, void *, f32);
extern void crate_debris_spawn(f32, f32, f32, f32, struct Moby *, s32, GatlingVec4 *, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
/* Throws the moby's debris pieces, with a velocity of 0.75 times the one at the start of its
   pvars. */
void vidcomic_enemy_debris_spawn(struct Moby *moby) {
    GatlingVec4 velocity;
    vec_scale(&velocity, moby->pvar, 0.75f);
    crate_debris_spawn(vidcomic_enemy_debris_speed_min, vidcomic_enemy_debris_speed_max, vidcomic_enemy_debris_rise_min, vidcomic_enemy_debris_rise_max, moby, 7, &velocity, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
}
/* localdecomp:end func_L30_003A1A68 */
