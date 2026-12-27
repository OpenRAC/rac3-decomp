#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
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
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/ui_types.h"
extern void level_up_arc_draw_us(void *, LevelUpArc *);

/* localdecomp:start func_L01_00319428 */
#include "vu0.h"
/* Draws one arc: 12 points on a cubic curve from its start to its head with its two handle
   offsets, jittered by 0.075 u, as a ribbon with a randomly flickering opacity (lower once the
   delay is under 10). */
void level_up_arc_draw_us(void *owner_, LevelUpArc *in_) {
    u8 *owner = owner_;
    void *in = in_;
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern s32 rand_int_us(s32, s32);
    extern void level_up_arc_ribbon(void *, s32, void *, s32);
    Effect *input = in;
    vu0_q points[13];
    vu0_v4 a, b, random;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 12; i++, out++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q qo, qe, qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qo) : "m"(*(vu0_v4 *)input->origin));
        __asm__("lqc2 %0, %1" : "=j"(qe) : "m"(*(vu0_v4 *)input->attached));
        *(vu0_q *)&a = *(vu0_q *)input->pos;
        *(vu0_q *)&b = *(vu0_q *)input->second;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&a));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qo));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&a) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qe));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&b) : "j"(qb));
        vec_cubic(out, input->origin, input->attached, &a, &b, (f32)i / 11.0f);
        random.w = 0.0f;
        random.x = rand_range_us(-1.0f, 1.0f);
        random.y = rand_range_us(-1.0f, 1.0f);
        random.z = rand_range_us(-1.0f, 1.0f);
        vec_set_length_us((f32 *)&random, (f32 *)&random, 0.075f);
        vec_add_ab(out, out, &random);
    }
    if (input->duration >= 10) level_up_arc_ribbon(owner, rand_int_us(64, 128), points, 13);
    else level_up_arc_ribbon(owner, rand_int_us(0, 64), points, 13);
}
/* localdecomp:end func_L01_00319428 */
