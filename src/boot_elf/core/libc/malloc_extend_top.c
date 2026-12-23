#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/malloc_extend_top.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */
extern void libc_raise(s32);
extern void program_terminate(s32) __attribute__((noreturn));

typedef struct AssertReent {
    u8 pad0[0xC];
    void *err;
} AssertReent;
extern void *libc_impure_ptr[];
extern char libc_assert_format[];
extern s32 libc_fprintf(void *, char *, ...);
extern void libc_abort(void);

typedef struct AtexitBlock {
    struct AtexitBlock *next;
    s32 ind;
    void (*fns[32])(void);
} AtexitBlock;
typedef struct {
    u8 pad148[0x148];
    AtexitBlock *atexit;
    AtexitBlock atexit0;
} AtexitReent;
extern void *libc_impure_ptr[];
extern void *libc_malloc(u32);

extern long libc_strtol(s32, s32, s32);

extern s32 func_0011A160();

typedef struct LibcBigint {
    struct LibcBigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} LibcBigint;
extern s32 libc_bigint_compare(LibcBigint *, LibcBigint *);

/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */

extern void *libc_impure_ptr[];

typedef struct CleanupReent {
    u8 pad0[0x38];
    void *cleanup;
} CleanupReent;
typedef struct LibcStream {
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
    CleanupReent *data;
} LibcStream;
extern void *libc_impure_ptr[];
extern void sinit(CleanupReent *);
extern s32 libc_fwalk(void *, void *);

typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } StdStream;
extern s32 sread();
extern s32 swrite();
extern long sseek();
extern s32 sclose();

extern s32 libc_fflush(LibcStream *);

extern s32 libc_vfiprintf();

typedef struct HeapChunk {
    u32 prev_size;
    u32 size;
    struct HeapChunk *fd;
    struct HeapChunk *bk;
} HeapChunk;
extern HeapChunk *libc_malloc_bins[];
extern unsigned long libc_malloc_trim_threshold;
extern unsigned long libc_malloc_top_pad;
extern void malloc_lock(void *);
extern void malloc_unlock(void *);
extern s32 libc_malloc_trim_r(void *, u32);

extern s32 libc_glue_fstat();
extern s32 libc_errno[];

typedef struct {
    u8 *base;
    u32 len;
} LibcIoVec;
typedef struct {
    LibcIoVec *iov;
    s32 iovcnt;
    s32 resid;
} LibcUio;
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
} SfvwriteFile;
extern s32 libc_swsetup(SfvwriteFile *);
extern u8 *libc_memchr(u8 *, s32, u32);

typedef struct {
    u8 pad0[0xC];
    s16 flags;
    u8 padE[0x58 - 0xE];
} FwalkFile;
typedef struct StdioGlue {
    struct StdioGlue *next;
    s32 niobs;
    FwalkFile *iobs;
} StdioGlue;
typedef struct {
    u8 pad0[0x1D8];
    StdioGlue glue;
} StdioReent;

extern void *libc_impure_ptr[];
extern void *localeconv_r(void *);

extern long sseek();
typedef struct {
    u8 pad0[0x3C];
    void *cleanup;
} SmakebufReent;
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
    SmakebufReent *data;
} LibcFile;
typedef struct {
    s16 st_dev;
    u16 st_ino;
    u32 st_mode;
    u8 rest[0x70 - 8];
} LibcStat;
extern s32 libc_fstat_r();
extern void *libc_malloc_r();
extern void cleanup_r();
extern s32 libc_glue_isatty();

/* localdecomp:start func_001194E8 */
extern void *libc_impure_ptr[];
extern void malloc_lock(void *);
extern void *libc_malloc_r(void *, u32);
extern void malloc_unlock(void *);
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
    HeapChunk *old_top;
    u32 old_top_size;
    char *old_end;
    u32 grow_size;
    unsigned long pagesz;

    old_top = ((HeapChunk *)((char *)&libc_malloc_bins[2] - 8))->fd;
    old_top_size = old_top->size & ~3;
    old_end = (char *)old_top + old_top_size;
    grow_size = nb + libc_malloc_top_pad + 16;
    pagesz = 4096;
    if (libc_malloc_sbrk_base != (char *)-1) {
        grow_size = (grow_size + (pagesz - 1)) & ~(pagesz - 1);
    }
    new_region = (char *)libc_sbrk_r(reent, grow_size);
    if (new_region == (char *)-1 || (new_region < old_end && old_top != (HeapChunk *)((char *)&libc_malloc_bins[2] - 8))) {
        return;
    }
    libc_malloc_mallinfo.arena += grow_size;
    if (new_region == old_end) {
        top_size = grow_size + old_top_size;
        ((HeapChunk *)((char *)&libc_malloc_bins[2] - 8))->fd->size = top_size | 1;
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
        ((HeapChunk *)((char *)&libc_malloc_bins[2] - 8))->fd = (HeapChunk *)new_region;
        top_size = new_brk - new_region + correction;
        ((HeapChunk *)((char *)&libc_malloc_bins[2] - 8))->fd->size = top_size | 1;
        if (old_top != (HeapChunk *)((char *)&libc_malloc_bins[2] - 8)) {
            if (old_top_size < 16) {
                ((HeapChunk *)((char *)&libc_malloc_bins[2] - 8))->fd->size = 1;
                return;
            }
            old_top_size = (old_top_size - 12) & ~15;
            old_top->size = (old_top->size & 1) | old_top_size;
            ((HeapChunk *)((char *)old_top + old_top_size))->size = 5;
            ((HeapChunk *)((char *)old_top + old_top_size + 4))->size = 5;
            if (old_top_size >= 16) {
                libc_free_r(reent, (char *)old_top + 8);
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
    HeapChunk *victim;
    u32 victim_size;
    s32 idx;
    HeapChunk *bin;
    HeapChunk *remainder;
    long remainder_size;
    s32 remainder_index;
    unsigned long block;
    s32 startidx;
    HeapChunk *fwd;
    HeapChunk *bck;
    HeapChunk *q;
    u32 request_size = ((unsigned long)(bytes + 19) < (unsigned long)31) ? 16 : ((bytes + 19) & ~15);

    malloc_lock(reent);

    if (request_size < 504) {
        idx = (unsigned long)request_size >> 3;
        q = (HeapChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
        victim = q->bk;
        if (victim != q) {
            victim_size = victim->size & ~3;
            bck = victim->bk;
            fwd = victim->fd;
            fwd->bk = bck;
            bck->fd = fwd;
            ((HeapChunk *)((char *)victim + victim_size))->size |= 1;
            malloc_unlock(reent);
            return (char *)victim + 8;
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
        bin = (HeapChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
        for (victim = bin->bk; victim != bin; victim = victim->bk) {
            victim_size = victim->size & ~3;
            remainder_size = victim_size < request_size ? -(long)(request_size - victim_size) : (long)(victim_size - request_size);
            if (remainder_size >= (long)16) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                bck = victim->bk;
                fwd = victim->fd;
                fwd->bk = bck;
                bck->fd = fwd;
                ((HeapChunk *)((char *)victim + victim_size))->size |= 1;
                malloc_unlock(reent);
                return (char *)victim + 8;
            }
        }
        ++idx;
    }

    if ((victim = ((HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fd) != (HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8)) {
        victim_size = victim->size & ~3;
        remainder_size = victim_size < request_size ? -(long)(request_size - victim_size) : (long)(victim_size - request_size);
        if (remainder_size >= (long)16) {
            remainder = (HeapChunk *)((char *)victim + request_size);
            victim->size = request_size | 1;
            ((HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fd = ((HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->bk = remainder;
            remainder->fd = remainder->bk = (HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8);
            remainder->size = remainder_size | 1;
            ((HeapChunk *)((char *)remainder + remainder_size))->prev_size = remainder_size;
            malloc_unlock(reent);
            return (char *)victim + 8;
        }
        ((HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fd = ((HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->bk = (HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8);
        if (remainder_size >= 0) {
            ((HeapChunk *)((char *)victim + victim_size))->size |= 1;
            malloc_unlock(reent);
            return (char *)victim + 8;
        }
        if (victim_size < 512) {
            remainder_index = (unsigned long)victim_size >> 3;
            ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainder_index / 4);
            bck = (HeapChunk *)((char *)&libc_malloc_bins[2 * remainder_index + 2] - 8);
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
            bck = (HeapChunk *)((char *)&libc_malloc_bins[2 * remainder_index + 2] - 8);
            fwd = bck->fd;
            if (fwd == bck) {
                ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainder_index / 4);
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

    if ((block = (unsigned long)1 << (idx / 4)) <= ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) {
        if ((block & ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) == 0) {
            idx = (idx & ~3) + 4;
            block <<= 1;
            while ((block & ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) == 0) {
                idx += 4;
                block <<= 1;
            }
        }
        for (;;) {
            startidx = idx;
            q = bin = (HeapChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
            do {
                for (victim = bin->bk; victim != bin; victim = victim->bk) {
                    victim_size = victim->size & ~3;
                    remainder_size = victim_size < request_size ? -(long)(request_size - victim_size) : (long)(victim_size - request_size);
                    if (remainder_size >= (long)16) {
                        remainder = (HeapChunk *)((char *)victim + request_size);
                        victim->size = request_size | 1;
                        bck = victim->bk;
                        fwd = victim->fd;
                        fwd->bk = bck;
                        bck->fd = fwd;
                        ((HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->fd = ((HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8))->bk = remainder;
                        remainder->fd = remainder->bk = (HeapChunk *)((char *)&libc_malloc_bins[2 * 1 + 2] - 8);
                        remainder->size = remainder_size | 1;
                        ((HeapChunk *)((char *)remainder + remainder_size))->prev_size = remainder_size;
                        malloc_unlock(reent);
                        return (char *)victim + 8;
                    } else if (remainder_size >= 0) {
                        ((HeapChunk *)((char *)victim + victim_size))->size |= 1;
                        bck = victim->bk;
                        fwd = victim->fd;
                        fwd->bk = bck;
                        bck->fd = fwd;
                        malloc_unlock(reent);
                        return (char *)victim + 8;
                    }
                }
                bin = (HeapChunk *)((char *)bin + 8);
                if (idx < 63) {
                    bin = (HeapChunk *)((char *)bin + 8);
                    ++idx;
                }
            } while ((++idx & 3) != 0);
            do {
                if ((startidx & 3) == 0) {
                    ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size &= ~block;
                    break;
                }
                --startidx;
                q = (HeapChunk *)((char *)q - 8);
            } while (q->fd == q);
            if ((block <<= 1) <= ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size && block != 0) {
                while ((block & ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->size) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else {
                break;
            }
        }
    }

    remainder_size = (((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3) < request_size
        ? -(long)(request_size - (((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3))
        : (long)((((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3) - request_size);
    if ((((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3) < request_size || remainder_size < (long)16) {
        malloc_extend_top(reent, request_size);
        remainder_size = (((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3) < request_size
            ? -(long)(request_size - (((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3))
            : (long)((((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3) - request_size);
        if ((((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size & ~3) < request_size || remainder_size < (long)16) {
            malloc_unlock(reent);
            return 0;
        }
    }

    victim = ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd;
    victim->size = request_size | 1;
    ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd = (HeapChunk *)((char *)victim + request_size);
    ((HeapChunk *)((char *)&libc_malloc_bins[2 * 0 + 2] - 8))->fd->size = remainder_size | 1;
    malloc_unlock(reent);
    return (char *)victim + 8;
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
