#include "structs/mp_heap.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct Chunk_001189B0 {
    u32 prev_size;
    u32 size;
    struct Chunk_001189B0 *fd;
    struct Chunk_001189B0 *bk;
} Chunk_001189B0;
extern Chunk_001189B0 *D_0019D888[];
/* --- end of declarations from other files --- */

extern HeapInfo D_0019DCB8;
extern void func_0011D5F8(void *);
extern void func_0011D678(void *);

/* localdecomp:start func_0011C630 */
void func_0011C630(void) {
    Chunk_001189B0 *bin;
    Chunk_001189B0 *chunk;
    u32 freeBytes;
    u32 blocks;
    s32 index;

    freeBytes = D_0019D888[2]->size & ~3;
    blocks = freeBytes >= 16;
    for (index = 1; index < 128; ++index) {
        bin = (Chunk_001189B0 *)&D_0019D888[index * 2];
        for (chunk = bin->bk; chunk != bin; chunk = chunk->bk) {
            blocks++;
            freeBytes += chunk->size & ~3;
        }
    }
    D_0019DCB8.freeBlocks = blocks;
    D_0019DCB8.allocated = D_0019DCB8.arena - freeBytes;
    D_0019DCB8.freeBytes = freeBytes;
    D_0019DCB8.releasable = D_0019D888[2]->size & ~3;
}
/* localdecomp:end func_0011C630 */

/* localdecomp:start func_0011C6C8 */
HeapInfo func_0011C6C8(void *reent) {
    HeapInfo info;

    func_0011D5F8(reent);
    func_0011C630();
    info = D_0019DCB8;
    func_0011D678(reent);
    return info;
}
/* localdecomp:end func_0011C6C8 */
