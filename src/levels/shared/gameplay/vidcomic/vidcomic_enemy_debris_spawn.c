#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L30_003A1A68 */
extern f32 vidcomic_enemy_debris_speed_min;
extern f32 vidcomic_enemy_debris_speed_max;
extern f32 vidcomic_enemy_debris_rise_min;
extern f32 vidcomic_enemy_debris_rise_max;
extern void vec_scale(Vec4 *, void *, f32);
extern void func_L01_00451FE0(f32, f32, f32, f32, u8 *, s32, Vec4 *, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
/* Throws the moby's debris pieces, with a velocity of 0.75 times the one at the start of its
   pvars. */
void vidcomic_enemy_debris_spawn(u8 *moby) {
    Vec4 velocity;
    vec_scale(&velocity, *(void **)(moby + 104), 0.75f);
    func_L01_00451FE0(vidcomic_enemy_debris_speed_min, vidcomic_enemy_debris_speed_max, vidcomic_enemy_debris_rise_min, vidcomic_enemy_debris_rise_max, moby, 7, &velocity, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
}
/* localdecomp:end func_L30_003A1A68 */
