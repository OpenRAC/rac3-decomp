#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029ACA0 */
#include "vu0.h"
typedef struct State_003C4DF8 {
    s16 count, pending;
    u8 r,g,b,pad[5];
    s16 duration, previous;
} State_003C4DF8;
void func_0029ACA0(void *arg, State_003C4DF8 *st) {
    extern void func_0029C6B8(void *, s32 *, s32 *, s32 *);
    s32 r,g,b;
    s32 old=st->count;
    if (old && !st->pending) return;
    st->pending=0;
    st->count=(st->duration*5+2)/6;
    if (old) {
        st->count=(s16)((f32)((st->duration*5+2)/6)*((f32)old/(f32)((st->previous*5+2)/6)));
        if (st->count<=0) st->count=1;
    } else {
        func_0029C6B8(arg,&r,&g,&b);
        st->r=r;
        st->g=g;
        st->b=b;
    }
}
/* localdecomp:end func_0029ACA0 */
