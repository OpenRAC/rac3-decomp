#include "structs/mp_heap.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0011C7B8(u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011C7B8 */
extern void *D_0019D880[];
extern void func_0011D5F8(void *);
extern void *func_0011CAB0(void *, u32);
extern void func_0011D678(void *);
void *func_0011C7B8(u32 n) {
    void *r;
    func_0011D5F8(D_0019D880[0]);
    r = func_0011CAB0(D_0019D880[0], n);
    func_0011D678(D_0019D880[0]);
    return r;
}
/* localdecomp:end func_0011C7B8 */

/* localdecomp:start func_0011C810 */
extern void *D_0019D880[];
extern void func_0011D5F8();
extern void func_0011B108();
extern void func_0011D678();

void func_0011C810(void *fp)
{
    func_0011D5F8(D_0019D880[0]);
    func_0011B108(D_0019D880[0], fp);
    func_0011D678(D_0019D880[0]);
}
/* localdecomp:end func_0011C810 */

/* localdecomp:start func_0011C858 */
typedef struct Chunk_001189B0 {
    u32 prev_size;
    u32 size;
    struct Chunk_001189B0 *fd;
    struct Chunk_001189B0 *bk;
} Chunk_001189B0;
extern Chunk_001189B0 *D_0019D888[];
extern unsigned long D_0019DC98;
extern void func_0011B108();
extern char *D_0019DCA0;
extern unsigned long D_0019DCA8;
extern unsigned long D_0019DCB0;

extern HeapInfo D_0019DCB8;
void func_0011C858(void *reent, u32 nb)
{
    extern s32 func_0011FC50(s32 *p, s32 a);
    char *brk;
    u32 front_misalign;
    u32 correction;
    char *new_brk;
    u32 top_size;
    Chunk_001189B0 *old_top;
    u32 old_top_size;
    char *old_end;
    u32 sbrk_size;
    unsigned long pagesz;

    old_top = ((Chunk_001189B0 *)((char *)&D_0019D888[2] - 8))->fd;
    old_top_size = old_top->size & ~3;
    old_end = (char *)old_top + old_top_size;
    sbrk_size = nb + D_0019DC98 + 16;
    pagesz = 4096;
    if (D_0019DCA0 != (char *)-1) {
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);
    }
    brk = (char *)func_0011FC50(reent, sbrk_size);
    if (brk == (char *)-1 || (brk < old_end && old_top != (Chunk_001189B0 *)((char *)&D_0019D888[2] - 8))) {
        return;
    }
    D_0019DCB8.arena += sbrk_size;
    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        ((Chunk_001189B0 *)((char *)&D_0019D888[2] - 8))->fd->size = top_size | 1;
    } else {
        if (D_0019DCA0 == (char *)-1) {
            D_0019DCA0 = brk;
        } else {
            D_0019DCB8.arena += brk - old_end;
        }
        front_misalign = (u32)(brk + 8) & 15;
        if (front_misalign > 0) {
            correction = 16 - front_misalign;
            brk += correction;
        } else {
            correction = 0;
        }
        correction += pagesz - ((u32)(brk + sbrk_size) & (pagesz - 1));
        new_brk = (char *)func_0011FC50(reent, correction);
        if (new_brk == (char *)-1) {
            return;
        }
        D_0019DCB8.arena += correction;
        ((Chunk_001189B0 *)((char *)&D_0019D888[2] - 8))->fd = (Chunk_001189B0 *)brk;
        top_size = new_brk - brk + correction;
        ((Chunk_001189B0 *)((char *)&D_0019D888[2] - 8))->fd->size = top_size | 1;
        if (old_top != (Chunk_001189B0 *)((char *)&D_0019D888[2] - 8)) {
            if (old_top_size < 16) {
                ((Chunk_001189B0 *)((char *)&D_0019D888[2] - 8))->fd->size = 1;
                return;
            }
            old_top_size = (old_top_size - 12) & ~15;
            old_top->size = (old_top->size & 1) | old_top_size;
            ((Chunk_001189B0 *)((char *)old_top + old_top_size))->size = 5;
            ((Chunk_001189B0 *)((char *)old_top + old_top_size + 4))->size = 5;
            if (old_top_size >= 16) {
                func_0011B108(reent, (char *)old_top + 8);
            }
        }
    }
    if ((unsigned long)D_0019DCB8.arena > D_0019DCA8) {
        D_0019DCA8 = D_0019DCB8.arena;
    }
    if ((unsigned long)D_0019DCB8.arena > D_0019DCB0) {
        D_0019DCB0 = D_0019DCB8.arena;
    }
}
/* localdecomp:end func_0011C858 */

/* localdecomp:start func_0011CAB0 */
extern void func_0011D5F8(void *);
extern void func_0011D678(void *);
extern void func_0011D5F8();
extern void func_0011D678();
void *func_0011CAB0(void *reent, u32 bytes)
{
    extern void func_0011D5F8();
    extern void func_0011D678();
    extern void func_0011C858();
    Chunk_001189B0 *victim;
    u32 victim_size;
    s32 idx;
    Chunk_001189B0 *bin;
    Chunk_001189B0 *remainder;
    long remainder_size;
    s32 remainder_index;
    unsigned long block;
    s32 startidx;
    Chunk_001189B0 *fwd;
    Chunk_001189B0 *bck;
    Chunk_001189B0 *q;
    u32 nb = ((unsigned long)(bytes + 19) < (unsigned long)31) ? 16 : ((bytes + 19) & ~15);

    func_0011D5F8(reent);

    if (nb < 504) {
        idx = (unsigned long)nb >> 3;
        q = (Chunk_001189B0 *)((char *)&D_0019D888[2 * idx + 2] - 8);
        victim = q->bk;
        if (victim != q) {
            victim_size = victim->size & ~3;
            bck = victim->bk;
            fwd = victim->fd;
            fwd->bk = bck;
            bck->fd = fwd;
            ((Chunk_001189B0 *)((char *)victim + victim_size))->size |= 1;
            func_0011D678(reent);
            return (char *)victim + 8;
        }
        idx += 2;
    } else {
        idx = ((unsigned long)nb >> 9) == 0 ? (unsigned long)nb >> 3
            : ((unsigned long)nb >> 9) <= 4 ? 56 + ((unsigned long)nb >> 6)
            : ((unsigned long)nb >> 9) <= 20 ? 91 + ((unsigned long)nb >> 9)
            : ((unsigned long)nb >> 9) <= 84 ? 110 + ((unsigned long)nb >> 12)
            : ((unsigned long)nb >> 9) <= 340 ? 119 + ((unsigned long)nb >> 15)
            : ((unsigned long)nb >> 9) <= 1364 ? 124 + ((unsigned long)nb >> 18)
            : 126;
        bin = (Chunk_001189B0 *)((char *)&D_0019D888[2 * idx + 2] - 8);
        for (victim = bin->bk; victim != bin; victim = victim->bk) {
            victim_size = victim->size & ~3;
            remainder_size = victim_size < nb ? -(long)(nb - victim_size) : (long)(victim_size - nb);
            if (remainder_size >= (long)16) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                bck = victim->bk;
                fwd = victim->fd;
                fwd->bk = bck;
                bck->fd = fwd;
                ((Chunk_001189B0 *)((char *)victim + victim_size))->size |= 1;
                func_0011D678(reent);
                return (char *)victim + 8;
            }
        }
        ++idx;
    }

    if ((victim = ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8))->fd) != (Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8)) {
        victim_size = victim->size & ~3;
        remainder_size = victim_size < nb ? -(long)(nb - victim_size) : (long)(victim_size - nb);
        if (remainder_size >= (long)16) {
            remainder = (Chunk_001189B0 *)((char *)victim + nb);
            victim->size = nb | 1;
            ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8))->fd = ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8))->bk = remainder;
            remainder->fd = remainder->bk = (Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8);
            remainder->size = remainder_size | 1;
            ((Chunk_001189B0 *)((char *)remainder + remainder_size))->prev_size = remainder_size;
            func_0011D678(reent);
            return (char *)victim + 8;
        }
        ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8))->fd = ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8))->bk = (Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8);
        if (remainder_size >= 0) {
            ((Chunk_001189B0 *)((char *)victim + victim_size))->size |= 1;
            func_0011D678(reent);
            return (char *)victim + 8;
        }
        if (victim_size < 512) {
            remainder_index = (unsigned long)victim_size >> 3;
            ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainder_index / 4);
            bck = (Chunk_001189B0 *)((char *)&D_0019D888[2 * remainder_index + 2] - 8);
            fwd = bck->fd;
            victim->bk = bck;
            victim->fd = fwd;
            fwd->bk = bck->fd = victim;
        } else {
            remainder_index = ((unsigned long)victim_size >> 9) == 0 ? (unsigned long)victim_size >> 3
                : ((unsigned long)victim_size >> 9) <= 4 ? 56 + ((unsigned long)victim_size >> 6)
                : ((unsigned long)victim_size >> 9) <= 20 ? 91 + ((unsigned long)victim_size >> 9)
                : ((unsigned long)victim_size >> 9) <= 84 ? 110 + ((unsigned long)victim_size >> 12)
                : ((unsigned long)victim_size >> 9) <= 340 ? 119 + ((unsigned long)victim_size >> 15)
                : ((unsigned long)victim_size >> 9) <= 1364 ? 124 + ((unsigned long)victim_size >> 18)
                : 126;
            bck = (Chunk_001189B0 *)((char *)&D_0019D888[2 * remainder_index + 2] - 8);
            fwd = bck->fd;
            if (fwd == bck) {
                ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainder_index / 4);
            } else {
                while (fwd != bck && victim_size < (fwd->size & ~3)) {
                    fwd = fwd->fd;
                }
                bck = fwd->bk;
            }
            victim->bk = bck;
            victim->fd = fwd;
            fwd->bk = bck->fd = victim;
        }
    }

    if ((block = (unsigned long)1 << (idx / 4)) <= ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size) {
        if ((block & ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size) == 0) {
            idx = (idx & ~3) + 4;
            block <<= 1;
            while ((block & ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size) == 0) {
                idx += 4;
                block <<= 1;
            }
        }
        for (;;) {
            startidx = idx;
            q = bin = (Chunk_001189B0 *)((char *)&D_0019D888[2 * idx + 2] - 8);
            do {
                for (victim = bin->bk; victim != bin; victim = victim->bk) {
                    victim_size = victim->size & ~3;
                    remainder_size = victim_size < nb ? -(long)(nb - victim_size) : (long)(victim_size - nb);
                    if (remainder_size >= (long)16) {
                        remainder = (Chunk_001189B0 *)((char *)victim + nb);
                        victim->size = nb | 1;
                        bck = victim->bk;
                        fwd = victim->fd;
                        fwd->bk = bck;
                        bck->fd = fwd;
                        ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8))->fd = ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8))->bk = remainder;
                        remainder->fd = remainder->bk = (Chunk_001189B0 *)((char *)&D_0019D888[2 * 1 + 2] - 8);
                        remainder->size = remainder_size | 1;
                        ((Chunk_001189B0 *)((char *)remainder + remainder_size))->prev_size = remainder_size;
                        func_0011D678(reent);
                        return (char *)victim + 8;
                    } else if (remainder_size >= 0) {
                        ((Chunk_001189B0 *)((char *)victim + victim_size))->size |= 1;
                        bck = victim->bk;
                        fwd = victim->fd;
                        fwd->bk = bck;
                        bck->fd = fwd;
                        func_0011D678(reent);
                        return (char *)victim + 8;
                    }
                }
                bin = (Chunk_001189B0 *)((char *)bin + 8);
                if (idx < 63) {
                    bin = (Chunk_001189B0 *)((char *)bin + 8);
                    ++idx;
                }
            } while ((++idx & 3) != 0);
            do {
                if ((startidx & 3) == 0) {
                    ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size &= ~block;
                    break;
                }
                --startidx;
                q = (Chunk_001189B0 *)((char *)q - 8);
            } while (q->fd == q);
            if ((block <<= 1) <= ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size && block != 0) {
                while ((block & ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->size) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else {
                break;
            }
        }
    }

    remainder_size = (((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3) < nb
        ? -(long)(nb - (((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3))
        : (long)((((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3) - nb);
    if ((((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3) < nb || remainder_size < (long)16) {
        func_0011C858(reent, nb);
        remainder_size = (((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3) < nb
            ? -(long)(nb - (((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3))
            : (long)((((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3) - nb);
        if ((((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size & ~3) < nb || remainder_size < (long)16) {
            func_0011D678(reent);
            return 0;
        }
    }

    victim = ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd;
    victim->size = nb | 1;
    ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd = (Chunk_001189B0 *)((char *)victim + nb);
    ((Chunk_001189B0 *)((char *)&D_0019D888[2 * 0 + 2] - 8))->fd->size = remainder_size | 1;
    func_0011D678(reent);
    return (char *)victim + 8;
}
/* localdecomp:end func_0011CAB0 */
