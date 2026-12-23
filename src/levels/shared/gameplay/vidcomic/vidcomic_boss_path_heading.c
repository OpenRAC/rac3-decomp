#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034B688 */
#include "vu0.h"

extern s32 vidcomic_boss_path_runs_rightwards;
extern f32 fast_atan2(f32, f32);
extern f32 angle_wrap_front(f32);

/* Returns the wrapped heading from one point to another in the x-z plane, measured with the
   orientation flipped according to the direction of the current path (`vidcomic_boss_path_runs_rightwards`). */
f32 vidcomic_boss_path_heading(void *from, void *to) {
    vu0_v4 delta;
    f32 z_sign;
    f32 angle_offset;

    z_sign = 1.0f;
    if (vidcomic_boss_path_runs_rightwards != 0) {
        z_sign = -1.0f;
    }
    angle_offset = 3.1415927f;
    if (vidcomic_boss_path_runs_rightwards != 0) {
        angle_offset = 0.0f;
    }
    vec_sub_ab(&delta, to, from);
    return angle_wrap_front(angle_offset + fast_atan2(delta.x, z_sign * delta.z));
}
/* localdecomp:end func_L31_0034B688 */

/* localdecomp:start func_L31_0034B700 */
extern float vidcomic_boss_path_length;
extern float vidcomic_boss_point_search_falloff;
extern s32 vidcomic_boss_point_search_steps;
extern float vec_distance(void *, void *);
extern void vidcomic_boss_wriggle_point(void *, void *, float);
__asm__(".extern D_L31_001DD1A8, 4");
__asm__(".extern D_L31_001DD210, 4");
__asm__(".extern D_L31_001E12B4, 16");
/* Finds the path point lying a given distance from a reference point, for placing a body segment
   behind the one before it. It starts from the path fraction base minus distance / path length
   and refines it over a few shrinking steps, writing the fraction to *out_t and the point to
   out. */
void vidcomic_boss_path_point_at_distance(void *moby, void *out, float *out_t, void *from, float from_t, float distance) {
    float gain;
    s32 i;
    *out_t = from_t - distance / vidcomic_boss_path_length;
    gain = 1.0f / vidcomic_boss_point_search_falloff;
    for (i = 0; i < vidcomic_boss_point_search_steps; i++) {
        if (*out_t > 1.0f) {
            *out_t = 1.0f;
        } else if (*out_t < 0.0f) {
            *out_t = 0.0f;
        }
        gain *= vidcomic_boss_point_search_falloff;
        vidcomic_boss_wriggle_point(moby, out, *out_t);
        if (i != vidcomic_boss_point_search_steps - 1) {
            *out_t += gain * ((vec_distance(out, from) - distance) / vidcomic_boss_path_length);
        }
    }
}
/* localdecomp:end func_L31_0034B700 */
