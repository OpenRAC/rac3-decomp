#include "common.h"
#include "names/us/frontbin.h"
#include "structs/math_types.h"

/*
 * NTSC-U version of `moby_hit_flash_start_front`: the count is the duration itself, no 5/6
 * scaling.
 */
/* localdecomp:start func_U_003BF4F8 */
extern void get_moby_color(s32, s32 *, s32 *, s32 *);
/*
 * Starts or restarts a frame timer on a moby: the duration is converted from 60 Hz to 50 Hz
 * frames. A running timer is left alone unless a restart is pending, and then keeps its fraction;
 * a new one saves the moby's color. Probably a hit flash.
 */
void moby_hit_flash_start_front_us(s32 arg, MatrixToAnglesMobyHitFlash *st) {
    s32 r, g, b;
    s32 old = st->count;
    if (old && !st->pending) return;
    st->pending = 0;
    st->count = st->duration;
    if (old) {
        st->count = (s16)((f32)st->duration * ((f32)old / (f32)st->previous));
        if (st->count <= 0) st->count = 1;
    } else {
        get_moby_color(arg, &r, &g, &b);
        st->r = r;
        st->g = g;
        st->b = b;
    }
}
/* localdecomp:end func_U_003BF4F8 */
