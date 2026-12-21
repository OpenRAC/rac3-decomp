#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *calloc_r(void *, u32, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start calloc_r */
typedef struct HeapChunk_1170B8 {
    u32 previousSize;
    u32 size;
    struct HeapChunk_1170B8 *nextFree;
    struct HeapChunk_1170B8 *previousFree;
} HeapChunk_1170B8;

/* calloc_r: Use context to allocate count elements of elementSize bytes. Return null on
 * failure. Clear the whole usable area before returning it. */
void *calloc_r(void *context, u32 count, u32 elementSize)
{
    extern void *malloc_r();
    extern void *func_0011D534();
    HeapChunk_1170B8 *chunk;
    u32 chunkSize;
    u32 bytes = count * elementSize;
    void *memory;

    memory = malloc_r(context, bytes);

    if (memory == 0) {
        return 0;
    } else {
        chunk = (HeapChunk_1170B8 *)((char *)memory - 8);
        chunkSize = chunk->size & ~3;
        do {
            u32 clearBytes = chunkSize - 4;
            /* Small chunks have an odd number of usable words. Clear the final three in every
             * case. */
            if (clearBytes <= 9 * sizeof(clearBytes)) {
                u32 *cursor = (u32 *)memory;
                if (clearBytes >= 5 * sizeof(clearBytes)) {
                    *cursor++ = 0;
                    *cursor++ = 0;
                    if (clearBytes >= 7 * sizeof(clearBytes)) {
                        *cursor++ = 0;
                        *cursor++ = 0;
                        if (clearBytes >= 9 * sizeof(clearBytes)) {
                            *cursor++ = 0;
                            *cursor++ = 0;
                        }
                    }
                }
                *cursor++ = 0;
                *cursor++ = 0;
                *cursor = 0;
            } else {
                func_0011D534(memory, 0, clearBytes);
            }
        } while (0);
        return memory;
    }
}
/* localdecomp:end calloc_r */
TEXT_FILL(1);
