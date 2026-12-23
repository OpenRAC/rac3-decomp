#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0030DF88 (src/levels/shared/L01_0030D258.c). */
#include "common.h"

/* localdecomp:start func_L01_0030DCE0 */
#include "vu0.h"
void coil_arc_strip_draw(u8 *owner, u8 *arc) {

    extern void func_L01_0030D500(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E208(s32, s32);
    extern void func_L01_0030DEF0(u8 *, s32, vu0_v4 *, s32);
    vu0_v4 points[25];
    vu0_v4 first, second, jitter;
    s32 i;
    for (i = 0; i < 24; i++) {
        *(vu0_q *)&first = *(vu0_q *)arc;
        *(vu0_q *)&second = *(vu0_q *)(arc + 0x10);
        vec_add_ba(&first, &first, arc + 0x20);
        vec_add_ba(&second, &second, arc + 0x30);
        func_L01_0030D500((f32 *)&points[i], (f32 *)(arc + 0x20), (f32 *)(arc + 0x30), (f32 *)&first, (f32 *)&second, (f32)i / 23.0f);
        jitter.w = 0.0f;
        jitter.x = func_0037E250(-0.1f, 0.1f);
        jitter.y = func_0037E250(-0.1f, 0.1f);
        jitter.z = func_0037E250(-0.1f, 0.1f);
        func_00388830(&jitter, &jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (*(s32 *)(arc + 0x88) >= 10) {
        func_L01_0030DEF0(owner, func_0037E208(64, 128), points, 25);
    } else {
        func_L01_0030DEF0(owner, func_0037E208(0, 64), points, 25);
    }
}
/* localdecomp:end func_L01_0030DCE0 */
