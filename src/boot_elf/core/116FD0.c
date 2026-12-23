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

/* localdecomp:start func_00116FD0 */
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
/* Registers fn to run at exit. Handlers are kept in blocks of 32, with a new block allocated
   when the current one is full. Returns 0, or -1 if the allocation fails. */
s32 func_00116FD0(void (*fn)(void)) {
    At_116FD0 *block;
    if ((block = ((Reent_116FD0 *)D_0013D770[0])->atexit) == 0) {
        ((Reent_116FD0 *)D_0013D770[0])->atexit = block = &((Reent_116FD0 *)D_0013D770[0])->atexit0;
    }
    if (block->ind >= 0x20) {
        if ((block = (At_116FD0 *)func_001194E8(0x88)) == 0) {
            return -1;
        }
        block->ind = 0;
        block->next = ((Reent_116FD0 *)D_0013D770[0])->atexit;
        ((Reent_116FD0 *)D_0013D770[0])->atexit = block;
    }
    block->fns[block->ind++] = fn;
    return 0;
}
/* localdecomp:end func_00116FD0 */

/* localdecomp:start func_00117070 */
extern long func_0011BFD8(s32, s32, s32);
/* Parses str as a base-10 integer and returns the low 32 bits of the result. */
s32 func_00117070(s32 str) {
    return func_0011BFD8(str, 0, 10);
}
/* localdecomp:end func_00117070 */

/* localdecomp:start func_00117098 */
extern s32 func_0011A160();
/* Copies from src to dst with overlap allowed. The length argument is not declared here and
   passes straight through to the move routine. */
s32 func_00117098(s32 src, s32 dst) {
    return func_0011A160(dst, src);
}
/* localdecomp:end func_00117098 */

/* localdecomp:start func_001170B8 */
typedef struct Chunk_1170B8 {
    u32 prev_size;
    u32 size;
    struct Chunk_1170B8 *fd;
    struct Chunk_1170B8 *bk;
} Chunk_1170B8;

/* Allocates count elements of elem_size bytes and zeroes the whole usable size of the block.
   Returns the block, or 0 if the allocation fails. */
void *func_001170B8(void *reent, u32 count, u32 elem_size)
{
    extern void *func_001197E0();
    extern void *func_0011A264();
    Chunk_1170B8 *chunk;
    u32 chunk_size;
    u32 total_size = count * elem_size;
    void *mem;

    mem = func_001197E0(reent, total_size);

    if (mem == 0) {
        return 0;
    } else {
        chunk = (Chunk_1170B8 *)((char *)mem - 8);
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
