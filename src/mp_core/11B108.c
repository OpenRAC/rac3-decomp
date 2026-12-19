#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011B108(void *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011B108 */
typedef struct Chunk_001189B0 {
    u32 prev_size;
    u32 size;
    struct Chunk_001189B0 *fd;
    struct Chunk_001189B0 *bk;
} Chunk_001189B0;
extern Chunk_001189B0 *D_0019D888[];
extern unsigned long D_0019DC90;
extern unsigned long D_0019DC98;
extern void func_0011D5F8(void *);
extern void func_0011D678(void *);
extern s32 func_0011B400(void *, u32);

void func_0011B108(void *reent, void *mem)
{
    Chunk_001189B0 *p;
    u32 hd;
    u32 sz;
    s32 idx;
    Chunk_001189B0 *next;
    u32 nextsz;
    u32 prevsz;
    Chunk_001189B0 *bck;
    Chunk_001189B0 *fwd;
    s32 islr;

    if (mem == 0) {
        return;
    }
    func_0011D5F8(reent);
    p = (Chunk_001189B0 *)((char *)mem - 8);
    hd = p->size;
    sz = hd & ~1;
    next = (Chunk_001189B0 *)((char *)p + sz);
    nextsz = next->size & ~3;
    if (next == D_0019D888[2]) {
        sz += nextsz;
        if (!(hd & 1)) {
            prevsz = p->prev_size;
            p = (Chunk_001189B0 *)((char *)p - prevsz);
            sz += prevsz;
            bck = p->bk;
            fwd = p->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
        p->size = sz | 1;
        D_0019D888[2] = p;
        if ((unsigned long)sz >= D_0019DC90) {
            func_0011B400(reent, D_0019DC98);
        }
        func_0011D678(reent);
        return;
    }
    next->size = nextsz;
    islr = 0;
    if (!(hd & 1)) {
        prevsz = p->prev_size;
        p = (Chunk_001189B0 *)((char *)p - prevsz);
        sz += prevsz;
        if (p->fd == (Chunk_001189B0 *)((char *)&D_0019D888[4] - 8)) {
            islr = 1;
        } else {
            bck = p->bk;
            fwd = p->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    if (!(((Chunk_001189B0 *)((char *)next + nextsz))->size & 1)) {
        sz += nextsz;
        if (!islr && next->fd == (Chunk_001189B0 *)((char *)&D_0019D888[4] - 8)) {
            Chunk_001189B0 *lr = (Chunk_001189B0 *)((char *)&D_0019D888[4] - 8);
            islr = 1;
            lr->fd = lr->bk = p;
            p->fd = p->bk = lr;
        } else {
            bck = next->bk;
            fwd = next->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    p->size = sz | 1;
    ((Chunk_001189B0 *)((char *)p + sz))->prev_size = sz;
    if (!islr) {
        if (sz < 512) {
            idx = (unsigned long)sz >> 3;
            ((Chunk_001189B0 *)D_0019D888)->size |= (unsigned long)1 << (idx / 4);
            bck = (Chunk_001189B0 *)((char *)&D_0019D888[2 * idx + 2] - 8);
            fwd = bck->fd;
            p->bk = bck;
            p->fd = fwd;
            bck->fd = p;
            fwd->bk = p;
        } else {
            idx = ((unsigned long)sz >> 9) == 0 ? (unsigned long)sz >> 3
                : ((unsigned long)sz >> 9) <= 4 ? 56 + ((unsigned long)sz >> 6)
                : ((unsigned long)sz >> 9) <= 20 ? 91 + ((unsigned long)sz >> 9)
                : ((unsigned long)sz >> 9) <= 84 ? 110 + ((unsigned long)sz >> 12)
                : ((unsigned long)sz >> 9) <= 340 ? 119 + ((unsigned long)sz >> 15)
                : ((unsigned long)sz >> 9) <= 1364 ? 124 + ((unsigned long)sz >> 18)
                : 126;
            bck = (Chunk_001189B0 *)((char *)&D_0019D888[2 * idx + 2] - 8);
            fwd = bck->fd;
            if (fwd == bck) {
                ((Chunk_001189B0 *)D_0019D888)->size |= (unsigned long)1 << (idx / 4);
            } else {
                while (fwd != bck && sz < (fwd->size & ~3)) {
                    fwd = fwd->fd;
                }
                bck = fwd->bk;
            }
            p->bk = bck;
            p->fd = fwd;
            bck->fd = p;
            fwd->bk = p;
        }
    }
    func_0011D678(reent);
}
/* localdecomp:end func_0011B108 */

/* localdecomp:start func_0011B400 */

extern Chunk_001189B0 *D_0019D888[];
extern void func_0011D5F8(void *);
extern void func_0011D678(void *);
s32 func_0011B400(void *r, u32 pad)
{
    extern char *D_0019DCA0[];
    extern u32 D_0019DCB8[];
    extern void func_0011D5F8();
    extern void func_0011D678();
    extern s32 func_0011FC50();
    long top_size;
    long extra;
    char *current_brk;
    char *new_brk;
    unsigned long pagesz = 0x1000;

    func_0011D5F8(r);
    top_size = D_0019D888[2]->size & ~3;
    extra = ((top_size - pad - 0x10 + (pagesz - 1)) / pagesz - 1) * pagesz;
    if (extra < (long)pagesz) {
        func_0011D678(r);
        return 0;
    } else {
        current_brk = (char *)func_0011FC50(r, 0);
        if (current_brk != (char *)D_0019D888[2] + top_size) {
            func_0011D678(r);
            return 0;
        } else {
            new_brk = (char *)func_0011FC50(r, -(s32)extra);
            if (new_brk == (char *)-1) {
                current_brk = (char *)func_0011FC50(r, 0);
                top_size = current_brk - (char *)D_0019D888[2];
                if (top_size >= 0x10) {
                    D_0019DCB8[0] = current_brk - D_0019DCA0[0];
                    D_0019D888[2]->size = top_size | 1;
                }
                func_0011D678(r);
                return 0;
            } else {
                D_0019D888[2]->size = (top_size - extra) | 1;
                D_0019DCB8[0] -= extra;
                func_0011D678(r);
                return 1;
            }
        }
    }
}
/* localdecomp:end func_0011B400 */
TEXT_FILL(1);
