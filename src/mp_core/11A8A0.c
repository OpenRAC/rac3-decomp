#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011A8A0(StdioFile *);
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011ACE8(void *);
extern s32 func_0011BF68(void *, void *);

/* localdecomp:start func_0011A8A0 */
s32 func_0011A8A0(StdioFile *fp) {
    u8 *p;
    s32 n;
    s32 t;

    if (fp == 0) {
        return func_0011BF68(D_0019D880[0], func_0011A8A0);
    }
    do {
        if (fp->context == 0)
            fp->context = D_0019D880[0];
        if (!fp->context->initialized)
            func_0011ACE8(fp->context);
    } while (0);
    t = fp->flags;
    if ((t & 8) == 0 || (p = fp->buffer) == 0) {
        return 0;
    }
    n = fp->current - p;
    fp->current = p;
    fp->writeSpace = (t & 3) ? 0 : fp->size;
    while (n > 0) {
        t = fp->write(fp->cookie, (char *)p, n);
        if (t <= 0) {
            fp->flags |= 0x40;
            return -1;
        }
        p += t;
        n -= t;
    }
    return 0;
}
/* localdecomp:end func_0011A8A0 */
TEXT_FILL(1);
