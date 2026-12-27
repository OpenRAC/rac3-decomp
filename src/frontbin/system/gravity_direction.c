#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/gravity_direction.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3C4B40.c's earlier functions */
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void vec_scale(f32 *, void *, f32);
extern void gravity_dir_around_axis(void *a, f32 *out, s32 f);

extern s32 front_special_gravity;
extern s32 front_gravity_cylinder_mode;
extern struct Hero hero;
extern void gravity_dir_around_axis(void *, f32 *, s32);
/* localdecomp:start func_003C5180 */
/*
 * Its types and externs (vu0_v4, vu0_q, S_3BFC18, `front_special_gravity`,
 * `front_gravity_cylinder_mode`, `hero`, `vec_scale`, `gravity_dir_around_axis`) are already in
 * 3C4B40.c right above the marker; `vec_set_length` is declared there as (s32, s32, f32).
 */
/* Writes the local gravity direction at pos: up when flag is nonzero, down when it is zero.
   Straight z unless `front_special_gravity` is set; then around an axis (`front_gravity_cylinder_mode`) or towards or away from
   the point at `hero_gravity_center`, depending on the sign of its w. */
void gravity_direction(void *pos, f32 *out, s32 flag) {
    if (front_special_gravity == 0) {
        vu0_q toward;
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(toward));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(toward));
    } else if (front_gravity_cylinder_mode != 0) {
        gravity_dir_around_axis(pos, out, 1);
    } else {
        vu0_q position, centre, toward;
        HeroGravityView *hero_data = &hero;
        f32 sign = 1.0f;
        if (hero_data->v.w > 0.0f) {
            sign = -1.0f;
        }
        __asm__("lqc2 %0, %1" : "=j"(position) : "m"(*(vu0_v4 *)pos));
        __asm__("lqc2 %0, %1" : "=j"(centre) : "m"(hero_data->v));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(toward) : "j"(centre), "j"(position));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(toward));
        vec_set_length((s32)out, (s32)out, sign);
    }
    if (flag == 0) {
        vec_scale(out, out, -1.0f);
    }
}
/* localdecomp:end func_003C5180 */
