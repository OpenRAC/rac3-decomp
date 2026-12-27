#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_0036A5C0 */
extern void vec_cubic(void *, void *, void *, void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void arc_l05_ribbon_draw(void *, s32, void *, s32);

/* Draws one arc: 17 jittered points on a cubic curve from the arc's start to its current end, as
   a ribbon that is brighter while more than 7 frames of life remain. */
void arc_draw_us(void *a0, struct ArcRecord *s) {
    vu0_v4 pts[17];
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 r;
    vu0_q qc;
    s32 i;

    for (i = 0; i < 16; i++) {
        a = s->arc;
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(s->position));
        b = s->unk_10;
        vec_add_ba(&a, &a, &s->unk_20);
        {
            vu0_q qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(b));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(b) : "j"(qr));
        }
        vec_cubic(&pts[i], &s->unk_20, &s->position, &a, &b, (f32)i / 15.0f);
        *(s32 *)&r.w = 0;
        r.x = rand_range_us(-1.0f, 1.0f);
        r.y = rand_range_us(-1.0f, 1.0f);
        r.z = rand_range_us(-1.0f, 1.0f);
        vec_set_length_us(&r, &r, 0.075f);
        vec_add_ab(&pts[i], &pts[i], &r);
    }
    if (s->unk_98 >= 10) {
        arc_l05_ribbon_draw(a0, rand_int_us(0x40, 0x80), pts, 0x11);
    } else {
        arc_l05_ribbon_draw(a0, rand_int_us(0, 0x40), pts, 0x11);
    }
}
/* localdecomp:end func_L05_0036A5C0 */
