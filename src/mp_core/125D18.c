#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011C2A8();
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
extern s32 func_00125D18(F_118E78 *);
extern void func_0011C2A8(void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00125D18 */
extern void *D_0019D880[];
typedef struct Reent_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} Reent_00118720;
extern void func_0011ACE8(void *);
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
extern void func_0011B108();

typedef struct Reent_11E8C0 {
    u8 pad0[0x38];
    s32 didinit;
} Reent_11E8C0;
typedef struct F_11E8C0 {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    u8 pad1C[0x30 - 0x1C];
    u8 *ub;
    u8 pad34[0x40 - 0x34];
    u8 ubuf[4];
    u8 pad44[0x54 - 0x44];
    Reent_11E8C0 *data;
} F_11E8C0;

s32 func_00125D18(F_118E78 *p) {
    F_11E8C0 *fp = (F_11E8C0 *)p;

    if (fp->data == 0) {
        fp->data = D_0019D880[0];
    }
    do {
        if (fp->data->didinit == 0) {
            func_0011ACE8((Reent_00118720 *)fp->data);
        }
    } while (0);
    if ((fp->flags & 8) == 0) {
        if ((fp->flags & 0x10) == 0) {
            return -1;
        }
        if (fp->flags & 4) {
            if (fp->ub != 0) {
                if (fp->ub != fp->ubuf) {
                    func_0011B108(fp->data, fp->ub);
                }
                fp->ub = 0;
            }
            fp->flags &= ~0x24;
            fp->r = 0;
            fp->p = fp->base;
        }
        fp->flags |= 8;
    }
    if (fp->base == 0) {
        func_0011C2A8((F_119390 *)fp);
    }
    if (fp->flags & 1) {
        fp->w = 0;
        fp->lbfsize = -fp->size;
    } else {
        fp->w = (fp->flags & 2) ? 0 : fp->size;
    }
    return 0;
}
/* localdecomp:end func_00125D18 */
TEXT_FILL(1);
