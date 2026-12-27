#include "common.h"
#include "names/us/mp_core.h"
#include "structs/mp_moby_types.h"

/* NTSC-U version of func_0029ACA0 (src/mp_core/moby/state.c): the count is the duration itself, and a restart scales it by old / previous, where PAL takes five sixths of each */

/* localdecomp:start func_U_0029AC50 */
#include "vu0.h"
/* Start a timed colour effect on the moby and save its original RGB. A pending duration change
   preserves the fraction of time remaining in the supplied state. */
void mp_start_moby_colour_timer_us(void *arg, MobyHitFlash *st) {
    extern void func_U_0029C650(void *, s32 *, s32 *, s32 *);
    s32 r,g,b;
    s32 old=st->count;
    if (old && !st->pending) return;
    st->pending=0;
    st->count=st->duration;
    if (old) {
        st->count=(s16)((f32)st->count*((f32)old/(f32)st->previous));
        if (st->count<=0) st->count=1;
    } else {
        func_U_0029C650(arg,&r,&g,&b);
        st->r=r;
        st->g=g;
        st->b=b;
    }
}
/* localdecomp:end func_U_0029AC50 */
