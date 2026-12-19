#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011F818(StdioFile *);
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011ACE8(void *);
extern s32 func_0011A8A0(StdioFile *);
extern void func_0011B108(void *, void *);
extern void func_0011C2A8(void *);
extern s32 func_0011BF68(void *, void *);
extern s32 func_0011F7E0(StdioFile *);

/* localdecomp:start func_0011F818 */
s32 func_0011F818(StdioFile *fp) {
    do {
        if (fp->context == 0)
            fp->context = D_0019D880[0];
        if (!fp->context->initialized)
            func_0011ACE8(fp->context);
    } while (0);
    fp->available = 0;
    if (fp->flags & 0x20)
        return -1;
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
    } else {
        if (fp->ungetBuffer != 0) {
            if (fp->ungetBuffer != fp->ungetStorage)
                func_0011B108(fp->context, fp->ungetBuffer);
            fp->ungetBuffer = 0;
            if ((fp->available = fp->savedUnread) != 0) {
                fp->current = fp->savedCursor;
                return 0;
            }
        }
    }
    if (fp->buffer == 0)
        func_0011C2A8(fp);
    if (fp->flags & 3)
        func_0011BF68(fp->context, func_0011F7E0);
    fp->current = fp->buffer;
    fp->available = fp->read(fp->cookie, fp->current, fp->size);
    fp->flags &= ~0x2000;
    if (fp->available <= 0) {
        if (fp->available == 0)
            fp->flags |= 0x20;
        else {
            fp->available = 0;
            fp->flags |= 0x40;
        }
        return -1;
    }
    return 0;
}
/* localdecomp:end func_0011F818 */
TEXT_FILL(1);
/* localdecomp:start func_0011F998 */
typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} Dbl_11F998;

double func_0011F998(double x, double y) {
    u32 hx, hy;
    do {
        Dbl_11F998 gh_u;
        gh_u.value = x;
        hx = gh_u.parts.msw;
    } while (0);
    do {
        Dbl_11F998 gh_u;
        gh_u.value = y;
        hy = gh_u.parts.msw;
    } while (0);
    do {
        Dbl_11F998 sh_u;
        sh_u.value = x;
        sh_u.parts.msw = (hx & 0x7fffffff) | (hy & 0x80000000);
        x = sh_u.value;
    } while (0);
    return x;
}
/* localdecomp:end func_0011F998 */
TEXT_FILL(1);
