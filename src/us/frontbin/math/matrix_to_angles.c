#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003C4A40 (src/frontbin/3C2FE0.c): the count is the duration itself, no 5/6 scaling */
/* localdecomp:start func_U_003BF4F8 */
typedef struct MobyHitFlash {
    s16 count, pending;
    u8 r, g, b, pad[5];
    s16 duration, previous;
} MobyHitFlash;
extern void get_moby_color(s32, s32 *, s32 *, s32 *);
void moby_hit_flash_start_front_us(s32 arg, MobyHitFlash *st) {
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
