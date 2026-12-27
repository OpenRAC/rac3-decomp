#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
typedef struct {
    u8 pad0[124];
    s32 f124;
    u8 pad128[8];
    s32 f136;
    u8 pad140[20];
} ShockArcDrawShockArcTip;
typedef struct {
    u8 pad0[48];
    ShockArcDrawShockArcTip sub;
} Entry;
#include "vu0.h"
#include "structs/gameplay_types.h"
extern void shock_arc_draw_us(s32, Entry *);

/* localdecomp:start func_L01_0034CF60 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xA8];
    /* 0xA8 */ s32 unk_A8;
} ShockArcDrawInput;

/* Builds 25 points along an arc, a cubic from its start to its tip bent by its two wobble offsets
   with a little random jitter, and draws them as a ribbon at a random strength, weaker once fewer
   than 10 linger frames remain. */
void shock_arc_draw_us(s32 owner_, Entry *in_) {
    u8 *owner = (u8 *)owner_;
    void *in = in_;
    extern void vec_cubic_interp(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern void shock_ribbon_draw(void *, s32, void *, s32);
    Effect *input = in;
    vu0_q points[25];
    vu0_v4 a, b, random;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 24; i++, out++) {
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
        vec_cubic_interp(out, input->origin, input->attached, &a, &b, (f32)i / 23.0f);
        random.w = 0.0f;
        random.x = rand_range_us(-1.0f, 1.0f);
        random.y = rand_range_us(-1.0f, 1.0f);
        random.z = rand_range_us(-1.0f, 1.0f);
        vec_set_length_us(&random, &random, 0.075f);
        vec_add_ab(out, out, &random);
    }
    if (((ShockArcDrawInput *)input)->unk_A8 >= 10) shock_ribbon_draw(owner, rand_int_us(64, 128), points, 25);
    else shock_ribbon_draw(owner, rand_int_us(0, 64), points, 25);
}
/* localdecomp:end func_L01_0034CF60 */
