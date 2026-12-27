#include "common.h"
#include "names/frontbin.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003C6360);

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
/* localdecomp:start func_003C6368 */
/* Bends a knock-back direction towards a nearby target: looks for mobys around a point distance
   ahead, keeps those of certain kinds within max_angle of the heading, and turns direction_out
   to the median of their bearings. Returns 1 if the search found any moby. */
s32 steer_reaction_direction(struct Moby *o, f32 *direction_out, f32 *direction, f32 distance, f32 max_angle, f32 unused) {
    struct Moby *obj = o;
    f32 ahead[4] __attribute__((aligned(16)));
    f32 probe[4] __attribute__((aligned(16)));
    f32 headings[16];
    f32 heading, bearing;
    s32 hits, i, cnt;
    *(vu0_q *)direction_out = *(vu0_q *)direction;
    *(vu0_q *)ahead = *(vu0_q *)direction;
    ahead[2] = 0.0f;
    vec_set_length(ahead, ahead, distance);
    __asm__(
        "lqc2 $vf2, %1\n"
        "lqc2 $vf1, %2\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : "=m"(*(vu0_v4 *)probe) : "m"(*(vu0_v4 *)ahead), "m"(obj->position) : "vf1", "vf2");
    heading = fast_atan2(ahead[0], ahead[1]);
    hits = ball_damage(probe, 0, obj, 0, distance);
    if (hits != 0) {
        cnt = 0;
        for (i = 0; i < hits && i < 16; i++) {
            if (moby_is_class_500_to_540(coll_ball_mobys[i]) != 0 || (coll_ball_mobys[i]->pclass != 0 && ((KnockbackTargetClass *)coll_ball_mobys[i]->pclass)->unk_46 == 0x16)) {
                bearing = fast_atan2(coll_ball_mobys[i]->position.x - obj->position.x, coll_ball_mobys[i]->position.y - obj->position.y);
                if (angle_between(heading, bearing) < max_angle) {
                    headings[cnt++] = bearing;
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
            bearing = headings[cnt >> 1];
            heading = vec_length_xy(direction_out);
            direction_out[0] = fast_cos(bearing) * heading;
            direction_out[1] = fast_sin(bearing) * heading;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C6368 */

LINKER_REMNANT("asm/remnants", func_003C65C8);
