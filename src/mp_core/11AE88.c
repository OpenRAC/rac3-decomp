#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_0011ADD0(StdioState *, const char *, s32 *);
extern StdioFile *func_0011ABC8(StdioState *);
extern s32 func_0011E6B0(void *, const char *, s32, s32);
extern s32 func_00120188(void *, void *, s32);
extern s32 func_001201F0(void *, char *, s32);
extern long func_00120270(void *, s32, s32);
extern s32 func_001202D8(void *);
extern s32 func_0011B570(StdioFile *, s32, s32);

/* localdecomp:start func_0011AE88 */
StdioFile *func_0011AE88(StdioState *reent, const char *path, const char *mode) {
    StdioFile *fp;
    s32 flags;
    s32 openFlags;
    s32 fd;

    if ((flags = func_0011ADD0(reent, mode, &openFlags)) == 0) {
        return 0;
    }
    if ((fp = func_0011ABC8(reent)) == 0) {
        return 0;
    }
    if ((fd = func_0011E6B0(fp->context, path, openFlags, 0666)) < 0) {
        fp->flags = 0;
        return 0;
    }
    fp->file = fd;
    fp->flags = flags;
    fp->cookie = fp;
    fp->read = func_00120188;
    fp->write = func_001201F0;
    fp->seek = func_00120270;
    fp->close = func_001202D8;
    if (flags & 0x100) {
        func_0011B570(fp, 0, 2);
    }
    return fp;
}
/* localdecomp:end func_0011AE88 */
