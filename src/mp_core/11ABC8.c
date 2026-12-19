#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0011ACE8(void *);
extern FileList *func_0011AB50(void *, u32);

/* localdecomp:start func_0011ABC8 */
StdioFile *func_0011ABC8(StdioState *r) {
    FileList *g;
    StdioFile *fp;
    s32 n;

    if (!r->initialized) {
        func_0011ACE8(r);
    }
    for (g = &r->glue; ; g = g->next) {
        for (n = g->capacity, fp = g->entries; --n >= 0; ++fp)
            if (!fp->flags)
                goto available;
        if (g->next == 0 && (g->next = func_0011AB50(r, 4)) == 0) {
            r->error = 12;
            return 0;
        }
    }
available:
    fp->flags = 1;
    fp->file = -1;
    fp->context = r;
    fp->current = 0;
    fp->available = fp->writeSpace = 0;
    fp->buffer = 0;
    fp->size = 0;
    fp->lineSize = 0;
    fp->ungetBuffer = 0;
    fp->ungetSize = 0;
    fp->lineBuffer = 0;
    fp->lineCapacity = 0;
    return fp;
}
/* localdecomp:end func_0011ABC8 */
