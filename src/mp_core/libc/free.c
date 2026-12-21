#include "structs/mp_heap.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void free_r(void *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start free_r */
extern HeapChunk_001189B0 *mp_heap_bins[];
extern unsigned long mp_heap_trim_threshold;
extern unsigned long mp_heap_top_padding;
extern void heap_lock(void *);
extern void heap_unlock(void *);
extern s32 malloc_trim_r(void *, u32);

/* free_r: Return memory to the heap for context. Merge free neighbours and put the result in
 * a size bin or trim the top chunk. Ignore null. */
void free_r(void *context, void *memory)
{
    HeapChunk_001189B0 *chunk;
    u32 header;
    u32 size;
    s32 binIndex;
    HeapChunk_001189B0 *next;
    u32 nextSize;
    u32 previousSize;
    HeapChunk_001189B0 *before;
    HeapChunk_001189B0 *after;
    s32 isRemainder;

    if (memory == 0) {
        return;
    }
    heap_lock(context);
    chunk = (HeapChunk_001189B0 *)((char *)memory - 8);
    header = chunk->size;
    size = header & ~1;
    next = (HeapChunk_001189B0 *)((char *)chunk + size);
    nextSize = next->size & ~3;
    /* Slot 2 holds the free chunk at the program break. */
    if (next == mp_heap_bins[2]) {
        size += nextSize;
        if (!(header & 1)) {
            previousSize = chunk->previousSize;
            chunk = (HeapChunk_001189B0 *)((char *)chunk - previousSize);
            size += previousSize;
            before = chunk->previousFree;
            after = chunk->nextFree;
            after->previousFree = before;
            before->nextFree = after;
        }
        chunk->size = size | 1;
        mp_heap_bins[2] = chunk;
        if ((unsigned long)size >= mp_heap_trim_threshold) {
            malloc_trim_r(context, mp_heap_top_padding);
        }
        heap_unlock(context);
        return;
    }
    next->size = nextSize;
    isRemainder = 0;
    if (!(header & 1)) {
        previousSize = chunk->previousSize;
        chunk = (HeapChunk_001189B0 *)((char *)chunk - previousSize);
        size += previousSize;
        if (chunk->nextFree == (HeapChunk_001189B0 *)((char *)&mp_heap_bins[4] - 8)) {
            isRemainder = 1;
        } else {
            before = chunk->previousFree;
            after = chunk->nextFree;
            after->previousFree = before;
            before->nextFree = after;
        }
    }
    if (!(((HeapChunk_001189B0 *)((char *)next + nextSize))->size & 1)) {
        size += nextSize;
        if (!isRemainder && next->nextFree == (HeapChunk_001189B0 *)((char *)&mp_heap_bins[4] - 8)) {
            HeapChunk_001189B0 *remainderBin = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[4] - 8);
            isRemainder = 1;
            remainderBin->nextFree = remainderBin->previousFree = chunk;
            chunk->nextFree = chunk->previousFree = remainderBin;
        } else {
            before = next->previousFree;
            after = next->nextFree;
            after->previousFree = before;
            before->nextFree = after;
        }
    }
    chunk->size = size | 1;
    ((HeapChunk_001189B0 *)((char *)chunk + size))->previousSize = size;
    /* Keep the last split remainder separate so the next allocation can try it first. */
    if (!isRemainder) {
        /* Small bins use eight byte steps. Larger bins keep chunks ordered by size. */
        if (size < 512) {
            binIndex = (unsigned long)size >> 3;
            ((HeapChunk_001189B0 *)mp_heap_bins)->size |= (unsigned long)1 << (binIndex / 4);
            before = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * binIndex + 2] - 8);
            after = before->nextFree;
            chunk->previousFree = before;
            chunk->nextFree = after;
            before->nextFree = chunk;
            after->previousFree = chunk;
        } else {
            binIndex = ((unsigned long)size >> 9) == 0 ? (unsigned long)size >> 3
                : ((unsigned long)size >> 9) <= 4 ? 56 + ((unsigned long)size >> 6)
                : ((unsigned long)size >> 9) <= 20 ? 91 + ((unsigned long)size >> 9)
                : ((unsigned long)size >> 9) <= 84 ? 110 + ((unsigned long)size >> 12)
                : ((unsigned long)size >> 9) <= 340 ? 119 + ((unsigned long)size >> 15)
                : ((unsigned long)size >> 9) <= 1364 ? 124 + ((unsigned long)size >> 18)
                : 126;
            before = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * binIndex + 2] - 8);
            after = before->nextFree;
            if (after == before) {
                ((HeapChunk_001189B0 *)mp_heap_bins)->size |= (unsigned long)1 << (binIndex / 4);
            } else {
                while (after != before && size < (after->size & ~3)) {
                    after = after->nextFree;
                }
                before = after->previousFree;
            }
            chunk->previousFree = before;
            chunk->nextFree = after;
            before->nextFree = chunk;
            after->previousFree = chunk;
        }
    }
    heap_unlock(context);
}
/* localdecomp:end free_r */

/* localdecomp:start malloc_trim_r */

extern HeapChunk_001189B0 *mp_heap_bins[];
extern void heap_lock(void *);
extern void heap_unlock(void *);
/* malloc_trim_r: Give whole pages back through the break in context, leaving padding and room
 * for a minimum chunk. Return one if the break shrank, zero otherwise. */
s32 malloc_trim_r(void *context, u32 padding)
{
    extern char *mp_heap_initial_break[];
    extern u32 mp_heap_info[];
    extern void heap_lock();
    extern void heap_unlock();
    extern s32 sbrk_r();
    long topSize;
    long releaseBytes;
    char *currentBreak;
    char *newBreak;
    unsigned long pageSize = 0x1000;

    heap_lock(context);
    topSize = mp_heap_bins[2]->size & ~3;
    releaseBytes = ((topSize - padding - 0x10 + (pageSize - 1)) / pageSize - 1) * pageSize;
    if (releaseBytes < (long)pageSize) {
        heap_unlock(context);
        return 0;
    } else {
        currentBreak = (char *)sbrk_r(context, 0);
        if (currentBreak != (char *)mp_heap_bins[2] + topSize) {
            heap_unlock(context);
            return 0;
        } else {
            newBreak = (char *)sbrk_r(context, -(s32)releaseBytes);
            if (newBreak == (char *)-1) {
                currentBreak = (char *)sbrk_r(context, 0);
                topSize = currentBreak - (char *)mp_heap_bins[2];
                if (topSize >= 0x10) {
                    mp_heap_info[0] = currentBreak - mp_heap_initial_break[0];
                    mp_heap_bins[2]->size = topSize | 1;
                }
                heap_unlock(context);
                return 0;
            } else {
                mp_heap_bins[2]->size = (topSize - releaseBytes) | 1;
                mp_heap_info[0] -= releaseBytes;
                heap_unlock(context);
                return 1;
            }
        }
    }
}
/* localdecomp:end malloc_trim_r */
TEXT_FILL(1);
