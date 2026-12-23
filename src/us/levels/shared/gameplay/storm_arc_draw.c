#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0030AD10 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0030AA70 */
#include "vu0.h"
/* An arc of 16 points along the Bezier curve from state+0x20 to state+0x30 (controls state+0x00 and
   state+0x10, each relative to its end), each jittered by up to 0.075 * 0.5 u, drawn as a 17-point
   strip whose alpha is 64..128 at strength 8 and up (state+0x88), else 0..64. */
void storm_arc_draw(u8 *obj, u8 *state)
{
    extern void storm_arc_cubic(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(f32 *, f32 *, f32);
    extern s32 func_0037E208(s32, s32);
    extern void storm_bolt_ribbon(u8 *, s32, vu0_v4 *, s32);
    vu0_v4 points[17];
    vu0_v4 control0, control1, jitter;
    s32 i;
    for (i = 0; i < 16; i++) {
        *(vu0_q *)&control0 = *(vu0_q *)state;
        *(vu0_q *)&control1 = *(vu0_q *)(state + 0x10);
        vec_add_ba(&control0, &control0, state + 0x20);
        vec_add_ba(&control1, &control1, state + 0x30);
        storm_arc_cubic((f32 *)&points[i], (f32 *)(state + 0x20), (f32 *)(state + 0x30),
                          (f32 *)&control0, (f32 *)&control1, (f32)i / 15.0f);
        jitter.w = 0;
        jitter.x = func_0037E250(-0.5f, 0.5f);
        jitter.y = func_0037E250(-0.5f, 0.5f);
        jitter.z = func_0037E250(-0.5f, 0.5f);
        func_00388830((f32 *)&jitter, (f32 *)&jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (*(s32 *)(state + 0x88) >= 10)
        storm_bolt_ribbon(obj, func_0037E208(64, 128), points, 17);
    else
        storm_bolt_ribbon(obj, func_0037E208(0, 64), points, 17);
}
/* localdecomp:end func_L01_0030AA70 */
