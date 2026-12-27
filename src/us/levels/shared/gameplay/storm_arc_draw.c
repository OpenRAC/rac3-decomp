#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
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
void storm_arc_draw_us(u8 *obj, struct StormArcRecord *state)
{
    extern void storm_arc_cubic(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern s32 rand_int_us(s32, s32);
    extern void storm_bolt_ribbon(u8 *, s32, vu0_v4 *, s32);
    vu0_v4 points[17];
    vu0_v4 control0, control1, jitter;
    s32 i;
    for (i = 0; i < 16; i++) {
        control0 = state->control;
        control1 = state->control2;
        vec_add_ba(&control0, &control0, &state->unk_20);
        vec_add_ba(&control1, &control1, &state->unk_30);
        storm_arc_cubic((f32 *)&points[i], &state->unk_20.x, &state->unk_30.x,
                          (f32 *)&control0, (f32 *)&control1, (f32)i / 15.0f);
        jitter.w = 0;
        jitter.x = rand_range_us(-0.5f, 0.5f);
        jitter.y = rand_range_us(-0.5f, 0.5f);
        jitter.z = rand_range_us(-0.5f, 0.5f);
        vec_set_length_us((f32 *)&jitter, (f32 *)&jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (state->unk_88 >= 10)
        storm_bolt_ribbon(obj, rand_int_us(64, 128), points, 17);
    else
        storm_bolt_ribbon(obj, rand_int_us(0, 64), points, 17);
}
/* localdecomp:end func_L01_0030AA70 */
