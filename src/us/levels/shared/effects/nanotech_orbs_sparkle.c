#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C670;
extern f32 hero_gravity_down_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0039C670 */
extern f32 nanotech_sparkle_speed_min_us, nanotech_sparkle_speed_max_us, nanotech_sparkle_size_us, nanotech_sparkle_second_size_us;
extern s32 D_L01_001DE1E4, nanotech_sparkle_color_us, nanotech_sparkle_second_color_us, nanotech_sparkle_color_alt_us;
__asm__(".extern D_L01_001DE1DC, 4");
__asm__(".extern D_L01_001DE1E0, 4");
__asm__(".extern D_L01_001DE1F4, 4");
__asm__(".extern D_L01_001DE1F8, 4");
__asm__(".extern D_L01_001DE1E4, 4");
__asm__(".extern D_L01_001DE1E8, 4");
__asm__(".extern D_L01_001DE1EC, 4");
__asm__(".extern D_L01_001DE1F0, 4");
/* Spawns two drifting particles at the moby, moving at a random angle around the line to the
   camera; a pvar flag picks the color. */
void nanotech_orbs_sparkle_us(struct Moby *obj) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern s32 rand_below_us(s32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void vec_rotate_axis_us(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
    vu0_v4 delta, axis, direction;
    struct Nanotech2Vars *state;
    s32 color;
    vec_sub_ab(&delta, &D_L01_001E2A40_0039C670, &obj->position);
    state=obj->pvar;
    vec_scale_us((f32 *)&axis, hero_gravity_down_us, rand_range_us(nanotech_sparkle_speed_min_us * 0.0166666675f, nanotech_sparkle_speed_max_us * 0.0166666675f));
    vec_rotate_axis_us(&direction, &axis, &delta, rand_angle_us());
    if (state->flag) color = nanotech_sparkle_color_alt_us;
    else color = nanotech_sparkle_color_us;
    particle_spawn_drift(&obj->position, &direction, color, nanotech_sparkle_size_us, D_L01_001DE1E4, rand_below_us(255)&255, 1, 64, 0);
    particle_spawn_drift(&obj->position, &direction, nanotech_sparkle_second_color_us, nanotech_sparkle_second_size_us, D_L01_001DE1E4, rand_below_us(255)&255, 1, 64, 0);
}
/* localdecomp:end func_L01_0039C670 */
