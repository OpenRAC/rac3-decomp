#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0039A828 */
#include "vu0.h"
typedef struct {
    vu0_v4 start, end, sdir, edir;
    u8 pad40[0x58];
    s32 level;
} AcidArcDrawView;
extern s32 D_L01_001DE134;
__asm__(".extern D_L01_001DE134, 4");
/* Draws one acid arc: samples a cubic curve between its two ends, jitters each point by 0.075,
   and draws a ribbon through them, brighter while the arc's release timer is 10 or more. */
void nitro_acid_arc_draw_us(u8 *owner, AcidArcDrawView *state) {
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern void arc_ribbon_draw(u8 *, s32, void *, s32);
    vu0_v4 points[D_L01_001DE134 + 1];
    vu0_v4 start, end, jitter;
    s32 i;
    f32 t;
    for (i = 0; i < D_L01_001DE134; i++) {
        t = (f32)i / (D_L01_001DE134 - 1);
        start = state->start;
        end = state->end;
        vec_add_ba(&start, &start, &state->sdir);
        vec_add_ba(&end, &end, &state->edir);
        vec_cubic(&points[i], &state->sdir, &state->edir, &start, &end, t);
        jitter.w = 0.0f;
        jitter.x = rand_range_us(-1.0f, 1.0f);
        jitter.y = rand_range_us(-1.0f, 1.0f);
        jitter.z = rand_range_us(-1.0f, 1.0f);
        vec_set_length_us(&jitter, &jitter, 0.075f);
        vec_add_ba(&points[i], &points[i], &jitter);
    }
    if (state->level >= 10) {
        arc_ribbon_draw(owner, rand_int_us(64, 128), points, D_L01_001DE134 + 1);
    } else {
        arc_ribbon_draw(owner, rand_int_us(0, 64), points, D_L01_001DE134 + 1);
    }
}
/* localdecomp:end func_L01_0039A828 */
