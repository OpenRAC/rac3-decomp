#include "common.h"
#include "names/boot_elf.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];

extern void *libc_malloc(u32);


extern s32 mem_move();


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


extern MallocChunk *libc_malloc_bins[];
extern unsigned long libc_malloc_top_pad;
extern void malloc_lock(void *);
extern void malloc_unlock(void *);


extern u8 *libc_memchr(u8 *, s32, u32);


extern void *libc_malloc_r();

/* localdecomp:start func_001194E8 */
extern void *libc_malloc_r(void *, u32);
/* Allocates size bytes from the heap under the allocator lock. Returns the block, or 0 on
   failure. */
void *libc_malloc(u32 size) {
    void *mem;
    malloc_lock(libc_impure_ptr[0]);
    mem = libc_malloc_r(libc_impure_ptr[0], size);
    malloc_unlock(libc_impure_ptr[0]);
    return mem;
}
/* localdecomp:end func_001194E8 */

/* localdecomp:start func_00119540 */
extern void malloc_lock();
extern void libc_free_r();
extern void malloc_unlock();

/* Frees a heap block under the allocator lock. */
void libc_free(void *mem)
{
    malloc_lock(libc_impure_ptr[0]);
    libc_free_r(libc_impure_ptr[0], mem);
    malloc_unlock(libc_impure_ptr[0]);
}
/* localdecomp:end func_00119540 */

/* localdecomp:start func_00119588 */
extern char *libc_malloc_sbrk_base;
extern unsigned long libc_heap_peak_arena;
extern unsigned long libc_heap_peak_total;
typedef struct {
    int arena;
    int ordblks;
    int smblks;
    int hblks;
    int hblkhd;
    int usmblks;
    int fsmblks;
    int uordblks;
    int fordblks;
    int keepcost;
} HeapMallinfo;
extern HeapMallinfo libc_malloc_mallinfo;
/* Grows the heap so the top block can satisfy a request of nb bytes, turning any discontiguous
   old top into a free block. Does nothing if the system refuses more memory. */
void malloc_extend_top(void *reent, u32 nb)
{
    extern s32 libc_sbrk_r(s32 *p, s32 a);
    char *new_region;
    u32 misalign;
    u32 correction;
    char *new_brk;
    u32 top_size;
    MallocChunk *old_top;
    u32 old_top_size;
    char *old_end;
    u32 grow_size;
    unsigned long pagesz;

    old_top = ((MallocChunk *)((char *)&libc_malloc_bins[2] - 8))->fwd;
    old_top_size = old_top->size & ~3;
    old_end = (char *)old_top + old_top_size;
    grow_size = nb + libc_malloc_top_pad + 16;
    pagesz = 4096;
    if (libc_malloc_sbrk_base != (char *)-1) {
        grow_size = (grow_size + (pagesz - 1)) & ~(pagesz - 1);
    }
    new_region = (char *)libc_sbrk_r(reent, grow_size);
    if (new_region == (char *)-1 || (new_region < old_end && old_top != (MallocChunk *)((char *)&libc_malloc_bins[2] - 8))) {
        return;
    }
    libc_malloc_mallinfo.arena += grow_size;
    if (new_region == old_end) {
        top_size = grow_size + old_top_size;
        ((MallocChunk *)((char *)&libc_malloc_bins[2] - 8))->fwd->size = top_size | 1;
    } else {
        if (libc_malloc_sbrk_base == (char *)-1) {
            libc_malloc_sbrk_base = new_region;
        } else {
            libc_malloc_mallinfo.arena += new_region - old_end;
        }
        misalign = (unsigned long)(new_region + 8) & 15;
        if (misalign > 0) {
            correction = 16 - misalign;
            new_region += correction;
        } else {
            correction = 0;
        }
        correction += pagesz - ((unsigned long)(new_region + grow_size) & (pagesz - 1));
        new_brk = (char *)libc_sbrk_r(reent, correction);
        if (new_brk == (char *)-1) {
            return;
        }
        libc_malloc_mallinfo.arena += correction;
        ((MallocChunk *)((char *)&libc_malloc_bins[2] - 8))->fwd = (MallocChunk *)new_region;
        top_size = new_brk - new_region + correction;
        ((MallocChunk *)((char *)&libc_malloc_bins[2] - 8))->fwd->size = top_size | 1;
        if (old_top != (MallocChunk *)((char *)&libc_malloc_bins[2] - 8)) {
            if (old_top_size < 16) {
                ((MallocChunk *)((char *)&libc_malloc_bins[2] - 8))->fwd->size = 1;
                return;
            }
            old_top_size = (old_top_size - 12) & ~15;
            old_top->size = (old_top->size & 1) | old_top_size;
            ((MallocChunk *)((char *)old_top + old_top_size))->size = 5;
            ((MallocChunk *)((char *)old_top + old_top_size + 4))->size = 5;
            if (old_top_size >= 16) {
                libc_free_r(reent, &old_top->fwd);
            }
        }
    }
    if ((unsigned long)libc_malloc_mallinfo.arena > libc_heap_peak_arena) {
        libc_heap_peak_arena = libc_malloc_mallinfo.arena;
    }
    if ((unsigned long)libc_malloc_mallinfo.arena > libc_heap_peak_total) {
        libc_heap_peak_total = libc_malloc_mallinfo.arena;
    }
}
/* localdecomp:end func_00119588 */

/* localdecomp:start func_001197E0 */
/* Allocates at least bytes bytes from the heap: tries an exact-size bin, then the last split
   remainder, then larger bins, then the top block, growing the heap if needed. Returns the
   block, or 0 on failure. */
void *libc_malloc_r(void *reent, u32 bytes)
{
    extern void malloc_lock();
    extern void malloc_unlock();
    extern void malloc_extend_top();
    MallocChunk *victim;
    u32 victim_size;
    s32 idx;
    MallocChunk *bin;
    MallocChunk *remainder;
    long remainder_size;
    s32 remainder_index;
    unsigned long block;
    s32 startidx;
    MallocChunk *fwd;
    MallocChunk *bck;
    MallocChunk *q;
    u32 request_size = ((unsigned long)(bytes + 19) < (unsigned long)31) ? 16 : ((bytes + 19) & ~15);

    malloc_lock(reent);

    if (request_size < 504) {
        idx = (unsigned long)request_size >> 3;
        q = (MallocChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
        victim = q->bck;
        if (victim != q) {
            victim_size = victim->size & ~3;
            bck = victim->bck;
            fwd = victim->fwd;
            fwd->bck = bck;
            bck->fwd = fwd;
            ((MallocChunk *)((char *)victim + victim_size))->size |= 1;
            malloc_unlock(reent);
            return &victim->fwd;
        }
        idx += 2;
    } else {
        idx = ((unsigned long)request_size >> 9) == 0 ? (unsigned long)request_size >> 3
            : ((unsigned long)request_size >> 9) <= 4 ? 56 + ((unsigned long)request_size >> 6)
            : ((unsigned long)request_size >> 9) <= 20 ? 91 + ((unsigned long)request_size >> 9)
            : ((unsigned long)request_size >> 9) <= 84 ? 110 + ((unsigned long)request_size >> 12)
            : ((unsigned long)request_size >> 9) <= 340 ? 119 + ((unsigned long)request_size >> 15)
            : ((unsigned long)request_size >> 9) <= 1364 ? 124 + ((unsigned long)request_size >> 18)
            : 126;
        bin = (MallocChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
        for (victim = bin->bck; victim != bin; victim = victim->bck) {
            victim_size = victim->size & ~3;
            remainder_size = victim_size < request_size ? -(long)(request_size - victim_size) : (long)(victim_size - request_size);
            if (remainder_size >= (long)16) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                bck = victim->bck;
                fwd = victim->fwd;
                fwd->bck = bck;
                bck->fwd = fwd;
                ((MallocChunk *)((char *)victim + victim_size))->size |= 1;
                malloc_unlock(reent);
                return &victim->fwd;
            }
        }
        ++idx;
    }

    if ((victim = ((MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fwd) != (MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8)) {
        victim_size = victim->size & ~3;
        remainder_size = victim_size < request_size ? -(long)(request_size - victim_size) : (long)(victim_size - request_size);
        if (remainder_size >= (long)16) {
            remainder = (MallocChunk *)((char *)victim + request_size);
            victim->size = request_size | 1;
            ((MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fwd = ((MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->bck = remainder;
            remainder->fwd = remainder->bck = (MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8);
            remainder->size = remainder_size | 1;
            ((MallocChunk *)((char *)remainder + remainder_size))->prev_size = remainder_size;
            malloc_unlock(reent);
            return &victim->fwd;
        }
        ((MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fwd = ((MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->bck = (MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8);
        if (remainder_size >= 0) {
            ((MallocChunk *)((char *)victim + victim_size))->size |= 1;
            malloc_unlock(reent);
            return &victim->fwd;
        }
        if (victim_size < 512) {
            remainder_index = (unsigned long)victim_size >> 3;
            ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainder_index / 4);
            bck = (MallocChunk *)((char *)&libc_malloc_bins[2 * remainder_index + 2] - 8);
            fwd = bck->fwd;
            victim->bck = bck;
            victim->fwd = fwd;
            fwd->bck = bck->fwd = victim;
        } else {
            remainder_index = ((unsigned long)victim_size >> 9) == 0 ? (unsigned long)victim_size >> 3
                : ((unsigned long)victim_size >> 9) <= 4 ? 56 + ((unsigned long)victim_size >> 6)
                : ((unsigned long)victim_size >> 9) <= 20 ? 91 + ((unsigned long)victim_size >> 9)
                : ((unsigned long)victim_size >> 9) <= 84 ? 110 + ((unsigned long)victim_size >> 12)
                : ((unsigned long)victim_size >> 9) <= 340 ? 119 + ((unsigned long)victim_size >> 15)
                : ((unsigned long)victim_size >> 9) <= 1364 ? 124 + ((unsigned long)victim_size >> 18)
                : 126;
            bck = (MallocChunk *)((char *)&libc_malloc_bins[2 * remainder_index + 2] - 8);
            fwd = bck->fwd;
            if (fwd == bck) {
                ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainder_index / 4);
            } else {
                while (fwd != bck && victim_size < (fwd->size & ~3)) {
                    fwd = fwd->fwd;
                }
                bck = fwd->bck;
            }
            victim->bck = bck;
            victim->fwd = fwd;
            fwd->bck = bck->fwd = victim;
        }
    }

    if ((block = (unsigned long)1 << (idx / 4)) <= ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) {
        if ((block & ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) == 0) {
            idx = (idx & ~3) + 4;
            block <<= 1;
            while ((block & ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) == 0) {
                idx += 4;
                block <<= 1;
            }
        }
        for (;;) {
            startidx = idx;
            q = bin = (MallocChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
            do {
                for (victim = bin->bck; victim != bin; victim = victim->bck) {
                    victim_size = victim->size & ~3;
                    remainder_size = victim_size < request_size ? -(long)(request_size - victim_size) : (long)(victim_size - request_size);
                    if (remainder_size >= (long)16) {
                        remainder = (MallocChunk *)((char *)victim + request_size);
                        victim->size = request_size | 1;
                        bck = victim->bck;
                        fwd = victim->fwd;
                        fwd->bck = bck;
                        bck->fwd = fwd;
                        ((MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fwd = ((MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->bck = remainder;
                        remainder->fwd = remainder->bck = (MallocChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8);
                        remainder->size = remainder_size | 1;
                        ((MallocChunk *)((char *)remainder + remainder_size))->prev_size = remainder_size;
                        malloc_unlock(reent);
                        return &victim->fwd;
                    } else if (remainder_size >= 0) {
                        ((MallocChunk *)((char *)victim + victim_size))->size |= 1;
                        bck = victim->bck;
                        fwd = victim->fwd;
                        fwd->bck = bck;
                        bck->fwd = fwd;
                        malloc_unlock(reent);
                        return &victim->fwd;
                    }
                }
                bin = (MallocChunk *)&bin->fwd;
                if (idx < 63) {
                    bin = (MallocChunk *)&bin->fwd;
                    ++idx;
                }
            } while ((++idx & 3) != 0);
            do {
                if ((startidx & 3) == 0) {
                    ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size &= ~block;
                    break;
                }
                --startidx;
                q = (MallocChunk *)((char *)q - 8);
            } while (q->fwd == q);
            if ((block <<= 1) <= ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size && block != 0) {
                while ((block & ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else {
                break;
            }
        }
    }

    remainder_size = (((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3) < request_size
        ? -(long)(request_size - (((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3))
        : (long)((((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3) - request_size);
    if ((((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3) < request_size || remainder_size < (long)16) {
        malloc_extend_top(reent, request_size);
        remainder_size = (((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3) < request_size
            ? -(long)(request_size - (((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3))
            : (long)((((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3) - request_size);
        if ((((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size & ~3) < request_size || remainder_size < (long)16) {
            malloc_unlock(reent);
            return 0;
        }
    }

    victim = ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd;
    victim->size = request_size | 1;
    ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd = (MallocChunk *)((char *)victim + request_size);
    ((MallocChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fwd->size = remainder_size | 1;
    malloc_unlock(reent);
    return &victim->fwd;
}
/* localdecomp:end func_001197E0 */

/* localdecomp:start func_00119F08 */
/* Single-byte multibyte-to-wide conversion: stores the first byte of str in pwc and returns 1, 0
   for a zero byte or a null str, or -1 when max_bytes is 0. */
s32 libc_mbtowc_r(s32 reent, s32 *pwc, u8 *str, u32 max_bytes, s32 *state) {
    s32 dummy;
    s32 result = 0;
    if (pwc == 0) {
        pwc = &dummy;
    }
    if (str != 0) {
        result = -1;
        if (max_bytes != 0) {
            *pwc = *str;
            result = *str; result = result != 0;
        }
    }
    return result;
}
/* localdecomp:end func_00119F08 */

ASM_FUNC("asm/boot_elf/handwritten", func_00119F3C);

ASM_FUNC("asm/boot_elf/handwritten", func_0011A01C);

ASM_FUNC("asm/boot_elf/handwritten", func_0011A0B0);

ASM_FUNC("asm/boot_elf/handwritten", func_0011A160);

ASM_FUNC("asm/boot_elf/handwritten", func_0011A264);

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0011A324);
