#include "common.h"
#include "names/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C6718);

extern struct Moby *coll_ball_mobys[];
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern s32 moby_is_class_500_to_540();
extern f32 angle_between(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(f32 *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
s32 steer_reaction_direction(struct Moby *, f32 *, f32 *, f32, f32, f32);
/* localdecomp:start func_003C6720 */
/* Bends a knockback direction toward nearby crates and similar targets: looks around a point a
   units along v and, among targets within lim radians of v, turns out to the median heading.
   Returns 1 if the search found anything. */
s32 steer_reaction_direction(struct Moby *moby_ptr, f32 *out, f32 *dir, f32 range, f32 max_angle, f32 unused) {
    struct Moby *moby = moby_ptr;
    f32 t[4] __attribute__((aligned(16)));
    f32 u[4] __attribute__((aligned(16)));
    f32 headings[16];
    f32 ang, d;
    s32 found, i, cnt;
    *(vu0_q *)out = *(vu0_q *)dir;
    *(vu0_q *)t = *(vu0_q *)dir;
    t[2] = 0.0f;
    vec_set_length(t, t, range);
    __asm__(
        "lqc2 $vf2, %1\n"
        "lqc2 $vf1, %2\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : "=m"(*(vu0_v4 *)u) : "m"(*(vu0_v4 *)t), "m"(moby->position) : "vf1", "vf2");
    ang = fast_atan2(t[0], t[1]);
    found = ball_damage(u, 0, moby, 0, range);
    if (found != 0) {
        cnt = 0;
        for (i = 0; i < found && i < 16; i++) {
            if (moby_is_class_500_to_540(coll_ball_mobys[i]) != 0 || (coll_ball_mobys[i]->pclass != 0 && ((KnockbackTargetClass *)coll_ball_mobys[i]->pclass)->unk_46 == 0x16)) {
                d = fast_atan2(coll_ball_mobys[i]->position.x - moby->position.x, coll_ball_mobys[i]->position.y - moby->position.y);
                if (angle_between(ang, d) < max_angle) {
                    headings[cnt++] = d;
                }
            }
        }
        if (cnt != 0) {
            s32 j, k;
            for (j = 0; j < cnt - 1; j++) {
                s32 jj = j + 1;
                for (k = 0; k < cnt - jj; k++) {
                    if (headings[k + 1] < headings[k]) {
                        f32 tmp = headings[k];
                        headings[k] = headings[k + 1];
                        headings[k + 1] = tmp;
                    }
                }
            }
            d = headings[cnt >> 1];
            ang = vec_length_xy(out);
            out[0] = fast_cos(d) * ang;
            out[1] = fast_sin(d) * ang;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C6720 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C6980);
