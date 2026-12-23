#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */
extern void func_0011B240(s32);
extern void func_0013AFE8(s32) __attribute__((noreturn));

typedef struct Reent_116F98 {
    u8 pad0[0xC];
    void *err;
} Reent_116F98;
extern void *D_0013D770[];
extern char D_00150080[];
extern s32 func_00118950(void *, char *, ...);
extern void func_00116F80(void);

typedef struct At_116FD0 {
    struct At_116FD0 *next;
    s32 ind;
    void (*fns[32])(void);
} At_116FD0;
typedef struct {
    u8 pad148[0x148];
    At_116FD0 *atexit;
    At_116FD0 atexit0;
} Reent_116FD0;
extern void *D_0013D770[];
extern void *func_001194E8(u32);

extern long func_0011BFD8(s32, s32, s32);

extern s32 func_0011A160();

typedef struct Bigint_1171C8 {
    struct Bigint_1171C8 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_1171C8;
extern s32 func_0011ABB8(Bigint_1171C8 *, Bigint_1171C8 *);

/* func_00118660: returns the global pointer stored at D_0013D770.
   Retail reaches D_0013D770 through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */

extern void *D_0013D770[];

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
extern void *D_0013D770[];
extern void func_001188C0(Reent_00118720 *);
extern s32 func_00119258(void *, void *);

typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
extern s32 func_0011B378();
extern s32 func_0011B3E0();
extern long func_0011B460();
extern s32 func_0011B4C8();

extern s32 func_00118720(File_00118720 *);

extern s32 func_0011C108();

/* localdecomp:start func_001189B0 */
typedef struct Chunk_001189B0 {
    u32 prev_size;
    u32 size;
    struct Chunk_001189B0 *fd;
    struct Chunk_001189B0 *bk;
} Chunk_001189B0;
extern Chunk_001189B0 *D_0013D778[];
extern unsigned long D_0013DB80;
extern unsigned long D_0013DB88;
extern void func_0011A328(void *);
extern void func_0011A3A8(void *);
extern s32 func_00118CA8(void *, u32);

/* Frees the heap block at mem, merging it with free neighbors and filing the result in the
   matching free list. When the top block grows past the trim threshold, memory is handed back to
   the system. */
void func_001189B0(void *reent, void *mem)
{
    Chunk_001189B0 *chunk;
    u32 header;
    u32 size;
    s32 idx;
    Chunk_001189B0 *next;
    u32 next_size;
    u32 prev_size;
    Chunk_001189B0 *bck;
    Chunk_001189B0 *fwd;
    s32 is_last_remainder;

    if (mem == 0) {
        return;
    }
    func_0011A328(reent);
    chunk = (Chunk_001189B0 *)((char *)mem - 8);
    header = chunk->size;
    size = header & ~1;
    next = (Chunk_001189B0 *)((char *)chunk + size);
    next_size = next->size & ~3;
    if (next == D_0013D778[2]) {
        size += next_size;
        if (!(header & 1)) {
            prev_size = chunk->prev_size;
            chunk = (Chunk_001189B0 *)((char *)chunk - prev_size);
            size += prev_size;
            bck = chunk->bk;
            fwd = chunk->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
        chunk->size = size | 1;
        D_0013D778[2] = chunk;
        if ((unsigned long)size >= D_0013DB80) {
            func_00118CA8(reent, D_0013DB88);
        }
        func_0011A3A8(reent);
        return;
    }
    next->size = next_size;
    is_last_remainder = 0;
    if (!(header & 1)) {
        prev_size = chunk->prev_size;
        chunk = (Chunk_001189B0 *)((char *)chunk - prev_size);
        size += prev_size;
        if (chunk->fd == (Chunk_001189B0 *)((char *)&D_0013D778[4] - 8)) {
            is_last_remainder = 1;
        } else {
            bck = chunk->bk;
            fwd = chunk->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    if (!(((Chunk_001189B0 *)((char *)next + next_size))->size & 1)) {
        size += next_size;
        if (!is_last_remainder && next->fd == (Chunk_001189B0 *)((char *)&D_0013D778[4] - 8)) {
            Chunk_001189B0 *lr = (Chunk_001189B0 *)((char *)&D_0013D778[4] - 8);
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
    ((Chunk_001189B0 *)((char *)chunk + size))->prev_size = size;
    if (!is_last_remainder) {
        if (size < 512) {
            idx = (unsigned long)size >> 3;
            ((Chunk_001189B0 *)D_0013D778)->size |= (unsigned long)1 << (idx / 4);
            bck = (Chunk_001189B0 *)((char *)&D_0013D778[2 * idx + 2] - 8);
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
            bck = (Chunk_001189B0 *)((char *)&D_0013D778[2 * idx + 2] - 8);
            fwd = bck->fd;
            if (fwd == bck) {
                ((Chunk_001189B0 *)D_0013D778)->size |= (unsigned long)1 << (idx / 4);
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
    func_0011A3A8(reent);
}
/* localdecomp:end func_001189B0 */

/* localdecomp:start func_00118CA8 */

/* Returns whole 4 KB pages from the end of the heap to the system, keeping at least pad bytes
   free in the top block. Returns 1 if memory was released, otherwise 0. */
s32 func_00118CA8(void *reent, u32 pad)
{
    extern char *D_0013DB90[];
    extern u32 D_0013DBA8[];
    extern void func_0011A328();
    extern void func_0011A3A8();
    extern s32 func_0011B0A0();
    long top_size;
    long release_size;
    char *current_brk;
    char *new_brk;
    unsigned long pagesz = 0x1000;

    func_0011A328(reent);
    top_size = D_0013D778[2]->size & ~3;
    release_size = ((top_size - pad - 0x10 + (pagesz - 1)) / pagesz - 1) * pagesz;
    if (release_size < (long)pagesz) {
        func_0011A3A8(reent);
        return 0;
    } else {
        current_brk = (char *)func_0011B0A0(reent, 0);
        if (current_brk != (char *)D_0013D778[2] + top_size) {
            func_0011A3A8(reent);
            return 0;
        } else {
            new_brk = (char *)func_0011B0A0(reent, -(s32)release_size);
            if (new_brk == (char *)-1) {
                current_brk = (char *)func_0011B0A0(reent, 0);
                top_size = current_brk - (char *)D_0013D778[2];
                if (top_size >= 0x10) {
                    D_0013DBA8[0] = current_brk - D_0013DB90[0];
                    D_0013D778[2]->size = top_size | 1;
                }
                func_0011A3A8(reent);
                return 0;
            } else {
                D_0013D778[2]->size = (top_size - release_size) | 1;
                D_0013DBA8[0] -= release_size;
                func_0011A3A8(reent);
                return 1;
            }
        }
    }
}
/* localdecomp:end func_00118CA8 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00118E14);
