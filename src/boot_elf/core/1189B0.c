#include "common.h"
#include "names/boot_elf.h"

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

typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;
extern s32 libc_bigint_compare(Bigint *, Bigint *);

/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */

extern void *libc_impure_ptr[];

typedef struct CleanupReent {
    u8 pad0[0x38];
    void *cleanup;
} CleanupReent;
typedef struct FflushFile {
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
} FflushFile;
extern void *libc_impure_ptr[];
extern void sinit(CleanupReent *);
extern s32 libc_fwalk(void *, void *);

typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } StdStream;
extern s32 sread();
extern s32 swrite();
extern long sseek();
extern s32 sclose();

extern s32 libc_fflush(FflushFile *);

extern s32 libc_vfiprintf();

/* localdecomp:start func_001189B0 */
typedef struct MallocChunk {
    u32 prev_size;
    u32 size;
    struct MallocChunk *fd;
    struct MallocChunk *bk;
} MallocChunk;
extern MallocChunk *libc_malloc_bins[];
extern unsigned long libc_malloc_trim_threshold;
extern unsigned long libc_malloc_top_pad;
extern void malloc_lock(void *);
extern void malloc_unlock(void *);
extern s32 libc_malloc_trim_r(void *, u32);

/* Frees the heap block at mem, merging it with free neighbors and filing the result in the
   matching free list. When the top block grows past the trim threshold, memory is handed back to
   the system. */
void libc_free_r(void *reent, void *mem)
{
    MallocChunk *chunk;
    u32 header;
    u32 size;
    s32 idx;
    MallocChunk *next;
    u32 next_size;
    u32 prev_size;
    MallocChunk *bck;
    MallocChunk *fwd;
    s32 is_last_remainder;

    if (mem == 0) {
        return;
    }
    malloc_lock(reent);
    chunk = (MallocChunk *)((char *)mem - 8);
    header = chunk->size;
    size = header & ~1;
    next = (MallocChunk *)((char *)chunk + size);
    next_size = next->size & ~3;
    if (next == libc_malloc_bins[2]) {
        size += next_size;
        if (!(header & 1)) {
            prev_size = chunk->prev_size;
            chunk = (MallocChunk *)((char *)chunk - prev_size);
            size += prev_size;
            bck = chunk->bk;
            fwd = chunk->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
        chunk->size = size | 1;
        libc_malloc_bins[2] = chunk;
        if ((unsigned long)size >= libc_malloc_trim_threshold) {
            libc_malloc_trim_r(reent, libc_malloc_top_pad);
        }
        malloc_unlock(reent);
        return;
    }
    next->size = next_size;
    is_last_remainder = 0;
    if (!(header & 1)) {
        prev_size = chunk->prev_size;
        chunk = (MallocChunk *)((char *)chunk - prev_size);
        size += prev_size;
        if (chunk->fd == (MallocChunk *)((char *)&libc_malloc_bins[4] - 8)) {
            is_last_remainder = 1;
        } else {
            bck = chunk->bk;
            fwd = chunk->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    if (!(((MallocChunk *)((char *)next + next_size))->size & 1)) {
        size += next_size;
        if (!is_last_remainder && next->fd == (MallocChunk *)((char *)&libc_malloc_bins[4] - 8)) {
            MallocChunk *lr = (MallocChunk *)((char *)&libc_malloc_bins[4] - 8);
            is_last_remainder = 1;
            lr->fd = lr->bk = chunk;
            chunk->fd = chunk->bk = lr;
        } else {
            bck = next->bk;
            fwd = next->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    chunk->size = size | 1;
    ((MallocChunk *)((char *)chunk + size))->prev_size = size;
    if (!is_last_remainder) {
        if (size < 512) {
            idx = (unsigned long)size >> 3;
            ((MallocChunk *)libc_malloc_bins)->size |= (unsigned long)1 << (idx / 4);
            bck = (MallocChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
            fwd = bck->fd;
            chunk->bk = bck;
            chunk->fd = fwd;
            bck->fd = chunk;
            fwd->bk = chunk;
        } else {
            idx = ((unsigned long)size >> 9) == 0 ? (unsigned long)size >> 3
                : ((unsigned long)size >> 9) <= 4 ? 56 + ((unsigned long)size >> 6)
                : ((unsigned long)size >> 9) <= 20 ? 91 + ((unsigned long)size >> 9)
                : ((unsigned long)size >> 9) <= 84 ? 110 + ((unsigned long)size >> 12)
                : ((unsigned long)size >> 9) <= 340 ? 119 + ((unsigned long)size >> 15)
                : ((unsigned long)size >> 9) <= 1364 ? 124 + ((unsigned long)size >> 18)
                : 126;
            bck = (MallocChunk *)((char *)&libc_malloc_bins[2 * idx + 2] - 8);
            fwd = bck->fd;
            if (fwd == bck) {
                ((MallocChunk *)libc_malloc_bins)->size |= (unsigned long)1 << (idx / 4);
            } else {
                while (fwd != bck && size < (fwd->size & ~3)) {
                    fwd = fwd->fd;
                }
                bck = fwd->bk;
            }
            chunk->bk = bck;
            chunk->fd = fwd;
            bck->fd = chunk;
            fwd->bk = chunk;
        }
    }
    malloc_unlock(reent);
}
/* localdecomp:end func_001189B0 */

/* localdecomp:start func_00118CA8 */

/* Returns whole 4 KB pages from the end of the heap to the system, keeping at least pad bytes
   free in the top block. Returns 1 if memory was released, otherwise 0. */
s32 libc_malloc_trim_r(void *reent, u32 pad)
{
    extern char *libc_malloc_sbrk_base[];
    extern u32 libc_malloc_mallinfo[];
    extern void malloc_lock();
    extern void malloc_unlock();
    extern s32 libc_sbrk_r();
    long top_size;
    long release_size;
    char *current_brk;
    char *new_brk;
    unsigned long pagesz = 0x1000;

    malloc_lock(reent);
    top_size = libc_malloc_bins[2]->size & ~3;
    release_size = ((top_size - pad - 0x10 + (pagesz - 1)) / pagesz - 1) * pagesz;
    if (release_size < (long)pagesz) {
        malloc_unlock(reent);
        return 0;
    } else {
        current_brk = (char *)libc_sbrk_r(reent, 0);
        if (current_brk != (char *)libc_malloc_bins[2] + top_size) {
            malloc_unlock(reent);
            return 0;
        } else {
            new_brk = (char *)libc_sbrk_r(reent, -(s32)release_size);
            if (new_brk == (char *)-1) {
                current_brk = (char *)libc_sbrk_r(reent, 0);
                top_size = current_brk - (char *)libc_malloc_bins[2];
                if (top_size >= 0x10) {
                    libc_malloc_mallinfo[0] = current_brk - libc_malloc_sbrk_base[0];
                    libc_malloc_bins[2]->size = top_size | 1;
                }
                malloc_unlock(reent);
                return 0;
            } else {
                libc_malloc_bins[2]->size = (top_size - release_size) | 1;
                libc_malloc_mallinfo[0] -= release_size;
                malloc_unlock(reent);
                return 1;
            }
        }
    }
}
/* localdecomp:end func_00118CA8 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00118E14);
