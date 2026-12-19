#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00120188();
extern s32 func_001201F0();
extern long func_00120270();
extern s32 func_00120188(void *, void *, s32);
extern s32 func_001201F0(void *, char *, s32);
extern long func_00120270(void *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00120188 */
typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x40];
    s32 off;
    void *reent;
} F_11B378;
extern long func_0011F178(void *, s32, void *, s32);
s32 func_00120188(void *cookie, void *buf, s32 n) {
    F_11B378 *fp = cookie;
    s32 ret = func_0011F178(fp->reent, fp->file, buf, n);
    if (ret >= 0) {
        fp->off += ret;
    } else {
        fp->flags &= ~0x1000;
    }
    return ret;
}
/* localdecomp:end func_00120188 */

/* localdecomp:start func_001201F0 */
typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x44];
    void *reent;
} F_11B3E0;
extern long func_0011C248(void *, s32, s32, s32);
extern long func_00125CB8_001201F0(void *, s32, char *, s32);
s32 func_001201F0(void *cookie, char *buf, s32 n) {
    register F_11B3E0 *fp = cookie;
    if (fp->flags & 0x100)
        func_0011C248(fp->reent, fp->file, 0, 2);
    fp->flags &= ~0x1000;
    return func_00125CB8_001201F0(fp->reent, fp->file, buf, n);
}
/* localdecomp:end func_001201F0 */

/* localdecomp:start func_00120270 */
extern long func_0011C248(void *, s32, s32, s32);
typedef struct File_0011B460 {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x50 - 0x10];
    s32 offset;
    void *data;
} File_0011B460;

long func_00120270(void *cookie, s32 off, s32 whence)
{
    File_0011B460 *fp = cookie;
    extern long func_0011C248(void *, s32, s32, s32);
    long ret;

    ret = func_0011C248(fp->data, fp->file, off, whence);
    if (ret == -1) {
        fp->flags &= ~0x1000;
    } else {
        fp->flags |= 0x1000;
        fp->offset = ret;
    }
    return ret;
}
/* localdecomp:end func_00120270 */
