#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011BB88(void *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00123440 */
typedef struct {
    u8 *base;
    u32 len;
} Iov_118E78;
typedef struct {
    Iov_118E78 *iov;
    s32 iovcnt;
    s32 resid;
} Uio_118E78;
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    void *cookie;
    void *read;
    s32 (*write)(void *, u8 *, s32);
} F_118E78;
s32 func_00123440(F_118E78 *a, Uio_118E78 *p) {
    s32 r;
    if (p->resid == 0) {
        p->iovcnt = 0;
        return 0;
    }
    r = func_0011BB88(a, p);
    p->resid = 0;
    p->iovcnt = 0;
    return r;
}
/* localdecomp:end func_00123440 */

/* localdecomp:start func_00123488 */
typedef struct Reent_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} Reent_00118720;
typedef struct File_00118720 {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    void *cookie;
    void *read;
    s32 (*write)(void *, u8 *, s32);
    void *seek;
    void *close;
    u8 pad30[0x24];
    Reent_00118720 *data;
} File_00118720;
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
extern s32 func_0011A8A0(File_00118720 *);
typedef __builtin_va_list va_list_00123440;
extern s32 func_00123540_00123488(F_118838 *, const char *, va_list_00123440);
extern s32 func_00123540_00123488();
typedef struct Sbuf_0011CDC0 {
    u8 *_base;
    int _size;
} Sbuf_0011CDC0;
typedef struct File_0011CDC0 {
    u8 *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    Sbuf_0011CDC0 _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)();
    int (*_write)();
    int (*_seek)();
    int (*_close)();
    Sbuf_0011CDC0 _ub;
    u8 *_up;
    int _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    Sbuf_0011CDC0 _lb;
    int _blksize;
    int _offset;
    Reent_00118720 *_data;
} File_0011CDC0;

s32 func_00123488(File_0011CDC0 *fp, const char *fmt, va_list_00123440 ap)
{
    s32 ret;
    File_0011CDC0 fake;
    u8 buf[1024];

    fake._data = fp->_data;
    fake._flags = fp->_flags & ~2;
    fake._file = fp->_file;
    fake._cookie = fp->_cookie;
    fake._write = fp->_write;
    fake._bf._base = fake._p = buf;
    fake._bf._size = fake._w = sizeof(buf);
    fake._lbfsize = 0;
    ret = func_00123540_00123488((F_118838 *)&fake, fmt, ap);
    if (ret >= 0 && func_0011A8A0((File_00118720 *)&fake)) {
        ret = -1;
    }
    if (fake._flags & 0x40) {
        fp->_flags |= 0x40;
    }
    return ret;
}
/* localdecomp:end func_00123488 */
