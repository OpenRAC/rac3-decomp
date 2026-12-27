#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"

/* localdecomp:start func_L01_0030DCE0 */
#include "vu0.h"
/* Builds 24 points along one coil arc's cubic, moves each 0.075 units in a random direction and
   draws them as a 25-point strip, with alpha 64 to 128 when arc+0x88 is at least 10, else 0 to
   64. */
void coil_arc_strip_draw_us(u8 *owner, struct CoilArc *arc) {

    extern void coil_arc_cubic(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern void coil_arc_draw(u8 *, s32, vu0_v4 *, s32);
    vu0_v4 points[25];
    vu0_v4 first, second, jitter;
    s32 i;
    for (i = 0; i < 24; i++) {
        first = arc->arc;
        second = arc->control;
        vec_add_ba(&first, &first, &arc->unk_20);
        vec_add_ba(&second, &second, &arc->position);
        coil_arc_cubic((f32 *)&points[i], &arc->unk_20.x, &arc->position.x, (f32 *)&first, (f32 *)&second, (f32)i / 23.0f);
        jitter.w = 0.0f;
        jitter.x = rand_range_us(-0.1f, 0.1f);
        jitter.y = rand_range_us(-0.1f, 0.1f);
        jitter.z = rand_range_us(-0.1f, 0.1f);
        vec_set_length_us(&jitter, &jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (arc->unk_88 >= 10) {
        coil_arc_draw(owner, rand_int_us(64, 128), points, 25);
    } else {
        coil_arc_draw(owner, rand_int_us(0, 64), points, 25);
    }
}
/* localdecomp:end func_L01_0030DCE0 */
