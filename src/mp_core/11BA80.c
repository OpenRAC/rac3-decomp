#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011ACE8(void *);
extern s32 func_0011A8A0(StdioFile *);

/* localdecomp:start func_0011BA80 */
long func_0011BA80(StdioFile *fp) {
    long pos;

    do {
        if (!fp->context)
            fp->context = D_0019D880[0];
        if (!fp->context->initialized) {
            func_0011ACE8(fp->context);
        }
    } while (0);

    if (fp->seek == 0) {
        fp->context->error = 29;
        return -1L;
    }
    (void)func_0011A8A0(fp);

    if (fp->flags & 0x1000) {
        pos = fp->offset;
        goto adjust;
    }
    pos = (*fp->seek)(fp->cookie, 0L, 1);
    if (pos == -1L) {
        return -1L;
    }

adjust:
    if (fp->flags & 4) {
        pos -= fp->available;
        if (fp->ungetBuffer != 0)
            pos -= fp->savedUnread;
    } else if ((fp->flags & 8) != 0 && fp->current != 0) {
        pos += fp->current - fp->buffer;
    }
    return pos;
}
/* localdecomp:end func_0011BA80 */
TEXT_FILL(1);
