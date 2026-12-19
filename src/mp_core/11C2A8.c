#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011C2A8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011C2A8 */
extern long func_00120270();
typedef struct {
    u8 pad0[0x3C];
    void *cleanup;
} R_119390;
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    u16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    void *cookie;
    void *read;
    void *write;
    void *seek;
    void *close;
    u8 pad30[0x40 - 0x30];
    u8 ubuf[3];
    u8 nbuf[1];
    u8 pad44[0x4C - 0x44];
    s32 blksize;
    s32 offset;
    R_119390 *data;
} F_119390;
typedef struct {
    s16 st_dev;
    u16 st_ino;
    u32 st_mode;
    u8 rest[0x70 - 8];
} St_119390;
extern s32 func_0011BA20();
extern void *func_0011CAB0();
extern void func_0011ACC0();
extern s32 func_00126A08();

void func_0011C2A8(F_119390 *fp)
{
    St_119390 st;
    s32 size;
    s32 couldbetty;
    u8 *p;

    if (fp->flags & 2) {
        fp->base = fp->p = fp->nbuf;
        fp->size = 1;
        return;
    }
    if (fp->file < 0 || func_0011BA20(fp->data, fp->file, &st) < 0) {
        couldbetty = 0;
        size = 0x400;
        fp->flags |= 0x800;
    } else {
        couldbetty = (st.st_mode & 0xF000) == 0x2000;
        size = 0x400;
        if ((st.st_mode & 0xF000) == 0x8000 && fp->seek == (void *)func_00120270) {
            fp->flags |= 0x400;
            fp->blksize = size;
        } else {
            fp->flags |= 0x800;
        }
    }
    p = func_0011CAB0(fp->data, size);
    if (p == 0) {
        fp->flags |= 2;
        fp->base = fp->p = fp->nbuf;
        fp->size = 1;
    } else {
        fp->data->cleanup = func_0011ACC0;
        fp->flags |= 0x80;
        fp->base = fp->p = p;
        fp->size = size;
        if (couldbetty && func_00126A08(fp->file)) {
            fp->flags |= 1;
        }
    }
}
/* localdecomp:end func_0011C2A8 */
TEXT_FILL(1);
