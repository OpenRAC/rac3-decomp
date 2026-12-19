#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011ACE8(void *);
extern s32 func_0011A8A0(StdioFile *);
extern s32 func_00122460(StdioFile *);

/* localdecomp:start func_00122548 */
s32 func_00122548(s32 c, StdioFile *fp) {
    if (c == -1)
        return -1;

    do {
        if (fp->context == 0)
            fp->context = D_0019D880[0];
        if (!fp->context->initialized)
            func_0011ACE8(fp->context);
    } while (0);

    fp->flags &= ~0x20;

    if ((fp->flags & 4) == 0) {
        if ((fp->flags & 0x10) == 0)
            return -1;
        if (fp->flags & 8) {
            if (func_0011A8A0(fp))
                return -1;
            fp->flags &= ~8;
            fp->writeSpace = 0;
            fp->lineSize = 0;
        }
        fp->flags |= 4;
    }
    c = (u8)c;

    if (fp->ungetBuffer != 0) {
        if (fp->available >= fp->ungetSize && func_00122460(fp))
            return -1;
        *--fp->current = c;
        fp->available++;
        return c;
    }

    if (fp->buffer != 0 && fp->current > fp->buffer && fp->current[-1] == c) {
        fp->current--;
        fp->available++;
        return c;
    }

    fp->savedUnread = fp->available;
    fp->savedCursor = fp->current;
    fp->ungetBuffer = fp->ungetStorage;
    fp->ungetSize = 3;
    fp->ungetStorage[3 - 1] = c;
    fp->current = &fp->ungetStorage[3 - 1];
    fp->available = 1;
    return c;
}
/* localdecomp:end func_00122548 */
