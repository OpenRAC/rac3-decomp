#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011B570(StdioFile *, s32, s32);
/* --- end of declarations from other files --- */

typedef long (*SeekFn_11B570)(void *, long, s32);
typedef struct {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 file;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    void *cookie;
    void *read;
    void *write;
    SeekFn_11B570 seek;
    void *close;
    u8 *ungetBuffer;
    s32 ungetSize;
    u8 *savedCursor;
    s32 savedUnread;
    u8 ungetStorage[4];
    u8 *lineBuffer;
    s32 lineSize2;
    s32 blksize;
    s32 offset;
    StdioState *context;
} File_11B570;
typedef struct {
    s32 dev;
    u32 mode;
    s32 pad08[2];
    long size;
    u8 pad18[0x58];
} Stat_11B570;
extern void *D_0019D880[];
extern void func_0011ACE8(void *);
extern s32 func_0011A8A0(StdioFile *);
extern void func_0011B108(void *, void *);
extern void func_0011C2A8();
extern s32 func_0011BA20(s32 *, s32, void *);
extern long func_00120270(void *, s32, s32);
extern s32 func_0011F818(StdioFile *);

/* localdecomp:start func_0011B570 */
s32 func_0011B570(StdioFile *fp, s32 offset_, s32 whence) {
    StdioState *ptr;
    SeekFn_11B570 seekfn;
    long offset;
    long target, curoff;
    u32 n;
    Stat_11B570 st;
    s32 havepos;

    offset = offset_;
    do {
        if (fp->context == 0)
            fp->context = D_0019D880[0];
        if (!fp->context->initialized)
            func_0011ACE8(fp->context);
    } while (0);
    ptr = fp->context;

    if (fp->flags & 0x100 && fp->flags & 8) {
        func_0011A8A0(fp);
    }

    if ((seekfn = (SeekFn_11B570)fp->seek) == 0) {
        ptr->error = 29;
        return -1;
    }

    switch (whence) {
    case 1:
        func_0011A8A0(fp);
        if (fp->flags & 0x1000)
            curoff = fp->offset;
        else {
            curoff = seekfn(fp->cookie, 0, 1);
            if (curoff == -1L)
                return -1;
        }
        if (fp->flags & 4) {
            curoff -= fp->available;
            if (fp->ungetBuffer != 0)
                curoff -= fp->savedUnread;
        } else if (fp->flags & 8 && fp->current != 0)
            curoff += fp->current - fp->buffer;

        offset += curoff;
        whence = 0;
        havepos = 1;
        break;

    case 0:
    case 2:
        havepos = 0;
        break;

    default:
        ptr->error = 22;
        return -1;
    }

    if (fp->buffer == 0)
        func_0011C2A8(fp);
    if (fp->flags & (8 | 0x10 | 2 | 0x800))
        goto dumb;
    if ((fp->flags & 0x400) == 0) {
        if ((void *)seekfn != (void *)func_00120270
            || fp->file < 0
            || func_0011BA20((s32 *)ptr, fp->file, &st)
            || (st.mode & 0xF000) != 0x8000) {
            fp->flags |= 0x800;
            goto dumb;
        }
        ((File_11B570 *)fp)->blksize = 1024;
        fp->flags |= 0x400;
    }

    if (whence == 0)
        target = offset;
    else {
        if (func_0011BA20((s32 *)ptr, fp->file, &st))
            goto dumb;
        target = st.size + offset;
    }

    if (!havepos) {
        if (fp->flags & 0x1000)
            curoff = fp->offset;
        else {
            curoff = seekfn(fp->cookie, 0L, 1);
            if (curoff == -1L)
                goto dumb;
        }
        curoff -= fp->available;
        if (fp->ungetBuffer != 0)
            curoff -= fp->savedUnread;
    }

    if (fp->ungetBuffer != 0) {
        curoff += fp->available;
        n = fp->savedCursor - fp->buffer;
        curoff -= n;
        n += fp->savedUnread;
    } else {
        n = fp->current - fp->buffer;
        curoff -= n;
        n += fp->available;
    }

    if ((fp->flags & 0x2000) == 0 && target >= curoff && target < curoff + n) {
        s32 o = target - curoff;

        fp->current = fp->buffer + o;
        fp->available = n - o;
        if (fp->ungetBuffer != 0) {
            if (fp->ungetBuffer != fp->ungetStorage)
                func_0011B108(fp->context, fp->ungetBuffer);
            fp->ungetBuffer = 0;
        }
        fp->flags &= ~0x20;
        return 0;
    }

    curoff = target & ~(((File_11B570 *)fp)->blksize - 1);
    if (seekfn(fp->cookie, curoff, 0) == -1L)
        goto dumb;
    fp->available = 0;
    if (fp->ungetBuffer != 0) {
        if (fp->ungetBuffer != fp->ungetStorage)
            func_0011B108(fp->context, fp->ungetBuffer);
        fp->ungetBuffer = 0;
    }
    fp->flags &= ~0x20;
    n = target - curoff;
    if (n) {
        if (func_0011F818(fp) || fp->available < n)
            goto dumb;
        fp->available -= n;
        fp->current += n;
    }
    return 0;

dumb:
    if (func_0011A8A0(fp) || seekfn(fp->cookie, offset, whence) == -1L)
        return -1;
    if (fp->ungetBuffer != 0) {
        if (fp->ungetBuffer != fp->ungetStorage)
            func_0011B108(fp->context, fp->ungetBuffer);
        fp->ungetBuffer = 0;
    }
    fp->current = fp->buffer;
    fp->available = 0;
    fp->flags &= ~0x20;
    return 0;
}
/* localdecomp:end func_0011B570 */
TEXT_FILL(1);
