#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039BD08 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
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
void nitro_acid_arc_draw(u8 *owner, AcidArcDrawView *state) {
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E208(s32, s32);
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
        jitter.x = func_0037E250(-1.0f, 1.0f);
        jitter.y = func_0037E250(-1.0f, 1.0f);
        jitter.z = func_0037E250(-1.0f, 1.0f);
        func_00388830(&jitter, &jitter, 0.075f);
        vec_add_ba(&points[i], &points[i], &jitter);
    }
    if (state->level >= 10) {
        arc_ribbon_draw(owner, func_0037E208(64, 128), points, D_L01_001DE134 + 1);
    } else {
        arc_ribbon_draw(owner, func_0037E208(0, 64), points, D_L01_001DE134 + 1);
    }
}
/* localdecomp:end func_L01_0039A828 */
