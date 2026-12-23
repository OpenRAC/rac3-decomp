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

/* localdecomp:start func_00116FD0 */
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
/* Registers fn to run at exit. Handlers are kept in blocks of 32, with a new block allocated
   when the current one is full. Returns 0, or -1 if the allocation fails. */
s32 libc_atexit(void (*fn)(void)) {
    AtexitBlock *block;
    if ((block = ((AtexitReent *)libc_impure_ptr[0])->atexit) == 0) {
        ((AtexitReent *)libc_impure_ptr[0])->atexit = block = &((AtexitReent *)libc_impure_ptr[0])->atexit0;
    }
    if (block->ind >= 0x20) {
        if ((block = (AtexitBlock *)libc_malloc(0x88)) == 0) {
            return -1;
        }
        block->ind = 0;
        block->next = ((AtexitReent *)libc_impure_ptr[0])->atexit;
        ((AtexitReent *)libc_impure_ptr[0])->atexit = block;
    }
    block->fns[block->ind++] = fn;
    return 0;
}
/* localdecomp:end func_00116FD0 */

/* localdecomp:start func_00117070 */
extern long libc_strtol(s32, s32, s32);
/* Parses str as a base-10 integer and returns the low 32 bits of the result. */
s32 libc_atoi(s32 str) {
    return libc_strtol(str, 0, 10);
}
/* localdecomp:end func_00117070 */

/* localdecomp:start func_00117098 */
extern s32 func_0011A160();
/* Copies from src to dst with overlap allowed. The length argument is not declared here and
   passes straight through to the move routine. */
s32 libc_bcopy(s32 src, s32 dst) {
    return func_0011A160(dst, src);
}
/* localdecomp:end func_00117098 */

/* localdecomp:start func_001170B8 */
typedef struct MallocChunk {
    u32 prev_size;
    u32 size;
    struct MallocChunk *fd;
    struct MallocChunk *bk;
} MallocChunk;

/* Allocates count elements of elem_size bytes and zeroes the whole usable size of the block.
   Returns the block, or 0 if the allocation fails. */
void *libc_calloc_r(void *reent, u32 count, u32 elem_size)
{
    extern void *libc_malloc_r();
    extern void *func_0011A264();
    MallocChunk *chunk;
    u32 chunk_size;
    u32 total_size = count * elem_size;
    void *mem;

    mem = libc_malloc_r(reent, total_size);

    if (mem == 0) {
        return 0;
    } else {
        chunk = (MallocChunk *)((char *)mem - 8);
        chunk_size = chunk->size & ~3;
        do {
            u32 clear_size = chunk_size - 4;
            /* Up to nine words are cleared inline; larger blocks go to memset. */
            if (clear_size <= 9 * sizeof(clear_size)) {
                u32 *word = (u32 *)mem;
                if (clear_size >= 5 * sizeof(clear_size)) {
                    *word++ = 0;
                    *word++ = 0;
                    if (clear_size >= 7 * sizeof(clear_size)) {
                        *word++ = 0;
                        *word++ = 0;
                        if (clear_size >= 9 * sizeof(clear_size)) {
                            *word++ = 0;
                            *word++ = 0;
                        }
                    }
                }
                *word++ = 0;
                *word++ = 0;
                *word = 0;
            } else {
                func_0011A264(mem, 0, clear_size);
            }
        } while (0);
        return mem;
    }
}
/* localdecomp:end func_001170B8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011716C);
