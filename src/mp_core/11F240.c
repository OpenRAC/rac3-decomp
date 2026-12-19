#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0011F240(void *, void *, u32);
/* --- end of declarations from other files --- */

typedef struct Chunk_11F240 {
    u32 prev_size;
    u32 size;
    struct Chunk_11F240 *fd;
    struct Chunk_11F240 *bk;
} Chunk_11F240;
extern Chunk_11F240 *D_0019D888[];
extern void *func_0011CAB0(void *, u32);
extern void func_0011B108();
extern void func_0011D5F8();
extern void func_0011D678();
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_0011F240 */
void *func_0011F240(void *reent, void *oldmem, u32 bytes)
{
    u32 nb;
    Chunk_11F240 *oldp;
    u32 oldsize;
    Chunk_11F240 *newp;
    u32 newsize;
    void *newmem;
    Chunk_11F240 *next;
    u32 nextsize;
    Chunk_11F240 *prev;
    u32 prevsize;
    Chunk_11F240 *remainder;
    u32 remainder_size;
    Chunk_11F240 *bck;
    Chunk_11F240 *fwd;

    if (oldmem == 0) {
        return func_0011CAB0(reent, bytes);
    }

    func_0011D5F8(reent);

    newp = oldp = (Chunk_11F240 *)((char *)oldmem - 8);
    newsize = oldsize = oldp->size & ~3;

    nb = (bytes + 4 + 15 < 16 + 15) ? 16 : (bytes + 4 + 15) & ~15;

    if ((long)oldsize < (long)nb) {
        next = (Chunk_11F240 *)((char *)oldp + oldsize);
        if (next == ((Chunk_11F240 *)((char *)&D_0019D888[2] - 8))->fd || !(((Chunk_11F240 *)((char *)next + (next->size & ~1)))->size & 1)) {
            nextsize = next->size & ~3;
            if (next == ((Chunk_11F240 *)((char *)&D_0019D888[2] - 8))->fd) {
                if ((long)(nextsize + newsize) >= (long)(nb + 16)) {
                    newsize += nextsize;
                    ((Chunk_11F240 *)((char *)&D_0019D888[2] - 8))->fd = (Chunk_11F240 *)((char *)oldp + nb);
                    ((Chunk_11F240 *)((char *)&D_0019D888[2] - 8))->fd->size = (newsize - nb) | 1;
                    oldp->size = (oldp->size & 1) | nb;
                    func_0011D678(reent);
                    return (char *)oldp + 8;
                }
            } else if ((long)(nextsize + newsize) >= (long)nb) {
                bck = next->bk;
                fwd = next->fd;
                fwd->bk = bck;
                bck->fd = fwd;
                newsize += nextsize;
                goto split;
            }
        } else {
            next = 0;
            nextsize = 0;
        }

        if (!(oldp->size & 1)) {
            prev = (Chunk_11F240 *)((char *)oldp - oldp->prev_size);
            prevsize = prev->size & ~3;

            if (next != 0) {
                if (next == ((Chunk_11F240 *)((char *)&D_0019D888[2] - 8))->fd) {
                    if ((long)(nextsize + prevsize + newsize) >= (long)(nb + 16)) {
                        bck = prev->bk;
                        fwd = prev->fd;
                        fwd->bk = bck;
                        bck->fd = fwd;
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = (char *)newp + 8;
                        do {
                            u32 mcsz = (oldsize - 4);
                            if (mcsz <= 9 * sizeof(mcsz)) {
                                u32 *mcsrc = (u32 *)(oldmem);
                                u32 *mcdst = (u32 *)(newmem);
                                if (mcsz >= 5 * sizeof(mcsz)) {
                                    *mcdst++ = *mcsrc++;
                                    *mcdst++ = *mcsrc++;
                                    if (mcsz >= 7 * sizeof(mcsz)) {
                                        *mcdst++ = *mcsrc++;
                                        *mcdst++ = *mcsrc++;
                                        if (mcsz >= 9 * sizeof(mcsz)) {
                                            *mcdst++ = *mcsrc++;
                                            *mcdst++ = *mcsrc++;
                                        }
                                    }
                                }
                                *mcdst++ = *mcsrc++;
                                *mcdst++ = *mcsrc++;
                                *mcdst = *mcsrc;
                            } else
                                func_0011D380(newmem, oldmem, mcsz);
                        } while (0);
                        ((Chunk_11F240 *)((char *)&D_0019D888[2] - 8))->fd = (Chunk_11F240 *)((char *)newp + nb);
                        ((Chunk_11F240 *)((char *)&D_0019D888[2] - 8))->fd->size = (newsize - nb) | 1;
                        newp->size = (newp->size & 1) | nb;
                        func_0011D678(reent);
                        return newmem;
                    }
                } else if ((long)(nextsize + prevsize + newsize) >= (long)nb) {
                    bck = next->bk;
                    fwd = next->fd;
                    fwd->bk = bck;
                    bck->fd = fwd;
                    bck = prev->bk;
                    fwd = prev->fd;
                    fwd->bk = bck;
                    bck->fd = fwd;
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = (char *)newp + 8;
                    do {
                        u32 mcsz = (oldsize - 4);
                        if (mcsz <= 9 * sizeof(mcsz)) {
                            u32 *mcsrc = (u32 *)(oldmem);
                            u32 *mcdst = (u32 *)(newmem);
                            if (mcsz >= 5 * sizeof(mcsz)) {
                                *mcdst++ = *mcsrc++;
                                *mcdst++ = *mcsrc++;
                                if (mcsz >= 7 * sizeof(mcsz)) {
                                    *mcdst++ = *mcsrc++;
                                    *mcdst++ = *mcsrc++;
                                    if (mcsz >= 9 * sizeof(mcsz)) {
                                        *mcdst++ = *mcsrc++;
                                        *mcdst++ = *mcsrc++;
                                    }
                                }
                            }
                            *mcdst++ = *mcsrc++;
                            *mcdst++ = *mcsrc++;
                            *mcdst = *mcsrc;
                        } else
                            func_0011D380(newmem, oldmem, mcsz);
                    } while (0);
                    goto split;
                }
            }

            if (prev != 0 && (long)(prevsize + newsize) >= (long)nb) {
                bck = prev->bk;
                fwd = prev->fd;
                fwd->bk = bck;
                bck->fd = fwd;
                newp = prev;
                newsize += prevsize;
                newmem = (char *)newp + 8;
                do {
                    u32 mcsz = (oldsize - 4);
                    if (mcsz <= 9 * sizeof(mcsz)) {
                        u32 *mcsrc = (u32 *)(oldmem);
                        u32 *mcdst = (u32 *)(newmem);
                        if (mcsz >= 5 * sizeof(mcsz)) {
                            *mcdst++ = *mcsrc++;
                            *mcdst++ = *mcsrc++;
                            if (mcsz >= 7 * sizeof(mcsz)) {
                                *mcdst++ = *mcsrc++;
                                *mcdst++ = *mcsrc++;
                                if (mcsz >= 9 * sizeof(mcsz)) {
                                    *mcdst++ = *mcsrc++;
                                    *mcdst++ = *mcsrc++;
                                }
                            }
                        }
                        *mcdst++ = *mcsrc++;
                        *mcdst++ = *mcsrc++;
                        *mcdst = *mcsrc;
                    } else
                        func_0011D380(newmem, oldmem, mcsz);
                } while (0);
                goto split;
            }
        }

        newmem = func_0011CAB0(reent, bytes);

        if (newmem == 0) {
            func_0011D678(reent);
            return 0;
        }

        if ((newp = (Chunk_11F240 *)((char *)newmem - 8)) == (Chunk_11F240 *)((char *)oldp + (oldp->size & ~1))) {
            newsize += newp->size & ~3;
            newp = oldp;
            goto split;
        }

        do {
            u32 mcsz = (oldsize - 4);
            if (mcsz <= 9 * sizeof(mcsz)) {
                u32 *mcsrc = (u32 *)(oldmem);
                u32 *mcdst = (u32 *)(newmem);
                if (mcsz >= 5 * sizeof(mcsz)) {
                    *mcdst++ = *mcsrc++;
                    *mcdst++ = *mcsrc++;
                    if (mcsz >= 7 * sizeof(mcsz)) {
                        *mcdst++ = *mcsrc++;
                        *mcdst++ = *mcsrc++;
                        if (mcsz >= 9 * sizeof(mcsz)) {
                            *mcdst++ = *mcsrc++;
                            *mcdst++ = *mcsrc++;
                        }
                    }
                }
                *mcdst++ = *mcsrc++;
                *mcdst++ = *mcsrc++;
                *mcdst = *mcsrc;
            } else
                func_0011D380(newmem, oldmem, mcsz);
        } while (0);
        func_0011B108(reent, oldmem);
        func_0011D678(reent);
        return newmem;
    }

split:
    remainder_size = (long)(newsize - nb);

    if (remainder_size >= (long)16) {
        remainder = (Chunk_11F240 *)((char *)newp + nb);
        newp->size = (newp->size & 1) | nb;
        remainder->size = remainder_size | 1;
        ((Chunk_11F240 *)((char *)remainder + remainder_size))->size |= 1;
        func_0011B108(reent, (char *)remainder + 8);
    } else {
        newp->size = (newp->size & 1) | newsize;
        ((Chunk_11F240 *)((char *)newp + newsize))->size |= 1;
    }

    func_0011D678(reent);
    return (char *)newp + 8;
}
/* localdecomp:end func_0011F240 */
