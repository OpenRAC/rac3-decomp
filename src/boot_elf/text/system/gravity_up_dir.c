#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/gravity_up_dir.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3C4D90.c's earlier functions (tools/port_from_us.py) */
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void matrix_transpose_rotation();
void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);
extern void vec_scale(f32 *, void *, f32);

/* localdecomp:start func_003C5538 */
extern s32 gravity_is_local;
extern s32 gravity_is_cylinder;
extern struct Hero hero;
extern void gravity_dir_around_axis(void *, void *, s32);
/* Writes the local up direction at pos to out, or the down direction when flag is 0. Gravity may
   be flat (+z), cylindrical, or centered on a point, where the w of that point chooses inward or
   outward. */
void gravity_direction(void *pos, f32 *out, s32 up) {
    if (gravity_is_local == 0) {
        vu0_q r;
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(r));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(r));
    } else if (gravity_is_cylinder != 0) {
        gravity_dir_around_axis(pos, out, 1);
    } else {
        vu0_q p, q, r;
        HeroGravityView *hero_data = &hero;
        f32 sign = 1.0f;
        if (hero_data->v.w > 0.0f) {
            sign = -1.0f;
        }
        __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(vu0_v4 *)pos));
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(hero_data->v));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(q), "j"(p));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(r));
        ((void (*)(void *, void *, f32))vec_set_length)(out, out, sign);
    }
    if (up == 0) {
        vec_scale(out, out, -1.0f);
    }
}
/* localdecomp:end func_003C5538 */
