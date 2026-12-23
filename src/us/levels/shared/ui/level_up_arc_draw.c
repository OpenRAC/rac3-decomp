#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00319880 (src/levels/shared/L01_00314158.c). */
#include "common.h"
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
typedef struct {
    vu0_v4 first, second, origin, current, end;
    f32 phase[3], rate[3], scale[3];
    f32 phase2[3], rate2[3], scale2[3];
    s32 delay;
    void *owner;
    s32 timer, duration, finished, pad;
} LevelUpArc;
extern void level_up_arc_draw(void *, LevelUpArc *);

/* localdecomp:start func_L01_00319428 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, kind;
    u8 *owner;
    s32 remaining, duration, finished;
} Effect_00319880;
#include "vu0.h"
void level_up_arc_draw(void *owner_, LevelUpArc *in_) {
    u8 *owner = (u8 *)owner_;
    void *in = in_;
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(f32 *, f32 *, f32);
    extern s32 func_0037E208(s32, s32);
    extern void level_up_arc_ribbon(void *, s32, void *, s32);
    Effect_00319880 *input = (Effect_00319880 *)in;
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
        random.x = func_0037E250(-1.0f, 1.0f);
        random.y = func_0037E250(-1.0f, 1.0f);
        random.z = func_0037E250(-1.0f, 1.0f);
        func_00388830((f32 *)&random, (f32 *)&random, 0.075f);
        vec_add_ab(out, out, &random);
    }
    if (*(s32 *)((u8 *)input + 0x98) >= 10) level_up_arc_ribbon(owner, func_0037E208(64, 128), points, 13);
    else level_up_arc_ribbon(owner, func_0037E208(0, 64), points, 13);
}
/* localdecomp:end func_L01_00319428 */
