#include "common.h"
#include "structs/mp_heap.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0011C7B8(u32);
extern HeapChunk_001189B0 *mp_heap_bins[];
extern void *memalign_r(void *, u32, u32);
/* --- end of declarations from other files --- */

typedef struct HeapChunk {
    u32 prevSize;
    u32 size;
} HeapChunk;
extern void *malloc_r(void *, u32);
extern void heap_lock(void *);

extern void free_r(void *, void *);
extern void heap_unlock(void *);

/* localdecomp:start memalign_r */
/* memalign_r: Allocate bytes from heap with the requested alignment. Carve the aligned region
 * from a larger chunk and free the excess on both sides. Return the new pointer or null. */
void *memalign_r(void *heap, u32 alignment, u32 bytes) {
    extern u64 func_00130D30(u64, u64);
    void *memory;
    HeapChunk *chunk;
    u32 needed;
    u32 actual;
    s64 extra;

    if (alignment <= 16U) {
        return malloc_r(heap, bytes);
    }
    if (alignment < 16U)
        alignment = 16U;
    needed = bytes + 19U < 31U ? 16U : (bytes + 19U) & ~15U;
    memory = malloc_r(heap, needed + alignment + 16U);
    if (!memory) {
        return 0;
    }
    heap_lock(heap);
    chunk = (HeapChunk *)((u8 *)memory - 8);
    if (func_00130D30((u64)memory, alignment)) {
        HeapChunk *aligned;
        HeapChunk *next;
        u32 remaining;
        u32 lead;

        remaining = chunk->size & ~3U;
        aligned = (HeapChunk *)((u8 *)(((u32)memory + alignment - 1U) & (0U - alignment)) - 8);
        aligned = (HeapChunk *)((u8 *)aligned + ((u8 *)aligned - (u8 *)chunk < 16) * alignment);
        lead = (u8 *)aligned - (u8 *)chunk;
        remaining -= lead;
        aligned->size = remaining | 1U;
        next = (HeapChunk *)((u8 *)aligned + remaining);
        next->size |= 1U;
        chunk->size = (chunk->size & 1U) | lead;
        free_r(heap, memory);
        chunk = aligned;
    }
    actual = chunk->size & ~3U;
    extra = actual < needed ? -(s64)(needed - actual) : (s64)(actual - needed);
    if (extra >= 16) {
        HeapChunk *tail;

        tail = (HeapChunk *)((u8 *)chunk + needed);
        tail->size = extra | 1;
        chunk->size = (chunk->size & 1U) | needed;
        free_r(heap, (u8 *)tail + 8);
    }
    heap_unlock(heap);
    return (u8 *)chunk + 8;
}
/* localdecomp:end memalign_r */

extern HeapInfo mp_heap_info;
extern void heap_lock(void *);
extern void heap_unlock(void *);

/* localdecomp:start heap_update_info */
/* heap_update_info: Walk the free bins and the top chunk to refresh the block counts and
 * available, allocated and releasable byte totals. */
void heap_update_info(void) {
    HeapChunk_001189B0 *bin;
    HeapChunk_001189B0 *chunk;
    u32 freeBytes;
    u32 blocks;
    s32 index;

    freeBytes = mp_heap_bins[2]->size & ~3;
    blocks = freeBytes >= 16;
    for (index = 1; index < 128; ++index) {
        bin = (HeapChunk_001189B0 *)&mp_heap_bins[index * 2];
        for (chunk = bin->previousFree; chunk != bin; chunk = chunk->previousFree) {
            blocks++;
            freeBytes += chunk->size & ~3;
        }
    }
    mp_heap_info.freeBlocks = blocks;
    mp_heap_info.allocated = mp_heap_info.arena - freeBytes;
    mp_heap_info.freeBytes = freeBytes;
    mp_heap_info.releasable = mp_heap_bins[2]->size & ~3;
}
/* localdecomp:end heap_update_info */

/* localdecomp:start mallinfo_r */
/* mallinfo_r: Update heap statistics under the lock for context and return a copy. */
HeapInfo mallinfo_r(void *context) {
    HeapInfo snapshot;

    heap_lock(context);
    heap_update_info();
    snapshot = mp_heap_info;
    heap_unlock(context);
    return snapshot;
}
/* localdecomp:end mallinfo_r */

/* localdecomp:start func_0011C7B8 */
extern void *mp_libc_context[];
extern void heap_lock(void *);
extern void *malloc_r(void *, u32);
extern void heap_unlock(void *);
/* malloc: Allocate bytes under the current heap lock. Return a pointer to the payload or null
 * on failure. */
void *func_0011C7B8(u32 bytes) {
    void *memory;
    heap_lock(mp_libc_context[0]);
    memory = malloc_r(mp_libc_context[0], bytes);
    heap_unlock(mp_libc_context[0]);
    return memory;
}
/* localdecomp:end func_0011C7B8 */

/* localdecomp:start func_0011C810 */
extern void *mp_libc_context[];
extern void heap_lock();
extern void free_r();
extern void heap_unlock();

/* free: Release memory through the current heap under its recursive lock. */
void func_0011C810(void *memory)
{
    heap_lock(mp_libc_context[0]);
    free_r(mp_libc_context[0], memory);
    heap_unlock(mp_libc_context[0]);
}
/* localdecomp:end func_0011C810 */

/* localdecomp:start heap_extend_top */
extern HeapChunk_001189B0 *mp_heap_bins[];
extern unsigned long mp_heap_top_padding;
extern void free_r();
extern char *mp_heap_initial_break;
extern unsigned long mp_heap_peak_arena;
extern unsigned long mp_heap_peak_total;

extern HeapInfo mp_heap_info;
/* heap_extend_top: Ask the system for enough space to satisfy required bytes in context.
 * Extend the top chunk or start a new one after a gap. Leave the allocation decision to the
 * caller. */
void heap_extend_top(void *context, u32 required)
{
    extern s32 sbrk_r(s32 *p, s32 a);
    char *firstBreak;
    u32 misalignment;
    u32 correction;
    char *adjustedBreak;
    u32 topSize;
    HeapChunk_001189B0 *oldTop;
    u32 oldSize;
    char *oldEnd;
    u32 growth;
    unsigned long pageSize;

    oldTop = ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2] - 8))->nextFree;
    oldSize = oldTop->size & ~3;
    oldEnd = (char *)oldTop + oldSize;
    growth = required + mp_heap_top_padding + 16;
    pageSize = 4096;
    /* After the initial request, round growth to whole pages. */
    if (mp_heap_initial_break != (char *)-1) {
        growth = (growth + (pageSize - 1)) & ~(pageSize - 1);
    }
    firstBreak = (char *)sbrk_r(context, growth);
    if (firstBreak == (char *)-1 || (firstBreak < oldEnd && oldTop != (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2] - 8))) {
        return;
    }
    mp_heap_info.arena += growth;
    if (firstBreak == oldEnd) {
        topSize = growth + oldSize;
        ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2] - 8))->nextFree->size = topSize | 1;
    } else {
        if (mp_heap_initial_break == (char *)-1) {
            mp_heap_initial_break = firstBreak;
        } else {
            mp_heap_info.arena += firstBreak - oldEnd;
        }
        misalignment = (u32)(firstBreak + 8) & 15;
        if (misalignment > 0) {
            correction = 16 - misalignment;
            firstBreak += correction;
        } else {
            correction = 0;
        }
        correction += pageSize - ((u32)(firstBreak + growth) & (pageSize - 1));
        adjustedBreak = (char *)sbrk_r(context, correction);
        if (adjustedBreak == (char *)-1) {
            return;
        }
        mp_heap_info.arena += correction;
        ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2] - 8))->nextFree = (HeapChunk_001189B0 *)firstBreak;
        topSize = adjustedBreak - firstBreak + correction;
        ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2] - 8))->nextFree->size = topSize | 1;
        if (oldTop != (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2] - 8)) {
            if (oldSize < 16) {
                ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2] - 8))->nextFree->size = 1;
                return;
            }
            oldSize = (oldSize - 12) & ~15;
            oldTop->size = (oldTop->size & 1) | oldSize;
            ((HeapChunk_001189B0 *)((char *)oldTop + oldSize))->size = 5;
            ((HeapChunk_001189B0 *)((char *)oldTop + oldSize + 4))->size = 5;
            if (oldSize >= 16) {
                free_r(context, (char *)oldTop + 8);
            }
        }
    }
    if ((unsigned long)mp_heap_info.arena > mp_heap_peak_arena) {
        mp_heap_peak_arena = mp_heap_info.arena;
    }
    if ((unsigned long)mp_heap_info.arena > mp_heap_peak_total) {
        mp_heap_peak_total = mp_heap_info.arena;
    }
}
/* localdecomp:end heap_extend_top */

/* localdecomp:start malloc_r */
extern void heap_lock(void *);
extern void heap_unlock(void *);
extern void heap_lock();
extern void heap_unlock();
/* malloc_r: Find space for bytes in context. Try the free lists and the most recent split
 * before growing the heap. Return the payload after the header or null. */
void *malloc_r(void *context, u32 bytes)
{
    extern void heap_lock();
    extern void heap_unlock();
    extern void heap_extend_top();
    HeapChunk_001189B0 *chunk;
    u32 chunkSize;
    s32 binIndex;
    HeapChunk_001189B0 *bin;
    HeapChunk_001189B0 *remainder;
    long remainderSize;
    s32 remainderBin;
    unsigned long groupBit;
    s32 groupStart;
    HeapChunk_001189B0 *after;
    HeapChunk_001189B0 *before;
    HeapChunk_001189B0 *smallBin;
    u32 required = ((unsigned long)(bytes + 19) < (unsigned long)31) ? 16 : ((bytes + 19) & ~15);

    heap_lock(context);

    /* Small requests can use an exact fit or the next bin without splitting. */
    if (required < 504) {
        binIndex = (unsigned long)required >> 3;
        smallBin = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * binIndex + 2] - 8);
        chunk = smallBin->previousFree;
        if (chunk != smallBin) {
            chunkSize = chunk->size & ~3;
            before = chunk->previousFree;
            after = chunk->nextFree;
            after->previousFree = before;
            before->nextFree = after;
            ((HeapChunk_001189B0 *)((char *)chunk + chunkSize))->size |= 1;
            heap_unlock(context);
            return (char *)chunk + 8;
        }
        binIndex += 2;
    } else {
        binIndex = ((unsigned long)required >> 9) == 0 ? (unsigned long)required >> 3
            : ((unsigned long)required >> 9) <= 4 ? 56 + ((unsigned long)required >> 6)
            : ((unsigned long)required >> 9) <= 20 ? 91 + ((unsigned long)required >> 9)
            : ((unsigned long)required >> 9) <= 84 ? 110 + ((unsigned long)required >> 12)
            : ((unsigned long)required >> 9) <= 340 ? 119 + ((unsigned long)required >> 15)
            : ((unsigned long)required >> 9) <= 1364 ? 124 + ((unsigned long)required >> 18)
            : 126;
        bin = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * binIndex + 2] - 8);
        for (chunk = bin->previousFree; chunk != bin; chunk = chunk->previousFree) {
            chunkSize = chunk->size & ~3;
            remainderSize = chunkSize < required ? -(long)(required - chunkSize) : (long)(chunkSize - required);
            if (remainderSize >= (long)16) {
                --binIndex;
                break;
            } else if (remainderSize >= 0) {
                before = chunk->previousFree;
                after = chunk->nextFree;
                after->previousFree = before;
                before->nextFree = after;
                ((HeapChunk_001189B0 *)((char *)chunk + chunkSize))->size |= 1;
                heap_unlock(context);
                return (char *)chunk + 8;
            }
        }
        ++binIndex;
    }

    if ((chunk = ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8))->nextFree) != (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8)) {
        chunkSize = chunk->size & ~3;
        remainderSize = chunkSize < required ? -(long)(required - chunkSize) : (long)(chunkSize - required);
        if (remainderSize >= (long)16) {
            remainder = (HeapChunk_001189B0 *)((char *)chunk + required);
            chunk->size = required | 1;
            ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8))->nextFree = ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8))->previousFree = remainder;
            remainder->nextFree = remainder->previousFree = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8);
            remainder->size = remainderSize | 1;
            ((HeapChunk_001189B0 *)((char *)remainder + remainderSize))->previousSize = remainderSize;
            heap_unlock(context);
            return (char *)chunk + 8;
        }
        ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8))->nextFree = ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8))->previousFree = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8);
        if (remainderSize >= 0) {
            ((HeapChunk_001189B0 *)((char *)chunk + chunkSize))->size |= 1;
            heap_unlock(context);
            return (char *)chunk + 8;
        }
        if (chunkSize < 512) {
            remainderBin = (unsigned long)chunkSize >> 3;
            ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainderBin / 4);
            before = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * remainderBin + 2] - 8);
            after = before->nextFree;
            chunk->previousFree = before;
            chunk->nextFree = after;
            after->previousFree = before->nextFree = chunk;
        } else {
            remainderBin = ((unsigned long)chunkSize >> 9) == 0 ? (unsigned long)chunkSize >> 3
                : ((unsigned long)chunkSize >> 9) <= 4 ? 56 + ((unsigned long)chunkSize >> 6)
                : ((unsigned long)chunkSize >> 9) <= 20 ? 91 + ((unsigned long)chunkSize >> 9)
                : ((unsigned long)chunkSize >> 9) <= 84 ? 110 + ((unsigned long)chunkSize >> 12)
                : ((unsigned long)chunkSize >> 9) <= 340 ? 119 + ((unsigned long)chunkSize >> 15)
                : ((unsigned long)chunkSize >> 9) <= 1364 ? 124 + ((unsigned long)chunkSize >> 18)
                : 126;
            before = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * remainderBin + 2] - 8);
            after = before->nextFree;
            if (after == before) {
                ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size |= (unsigned long)1 << (remainderBin / 4);
            } else {
                while (after != before && chunkSize < (after->size & ~3)) {
                    after = after->nextFree;
                }
                before = after->previousFree;
            }
            chunk->previousFree = before;
            chunk->nextFree = after;
            after->previousFree = before->nextFree = chunk;
        }
    }

    /* One bitmap bit covers four consecutive size bins. */
    if ((groupBit = (unsigned long)1 << (binIndex / 4)) <= ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size) {
        if ((groupBit & ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size) == 0) {
            binIndex = (binIndex & ~3) + 4;
            groupBit <<= 1;
            while ((groupBit & ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size) == 0) {
                binIndex += 4;
                groupBit <<= 1;
            }
        }
        for (;;) {
            groupStart = binIndex;
            smallBin = bin = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * binIndex + 2] - 8);
            do {
                for (chunk = bin->previousFree; chunk != bin; chunk = chunk->previousFree) {
                    chunkSize = chunk->size & ~3;
                    remainderSize = chunkSize < required ? -(long)(required - chunkSize) : (long)(chunkSize - required);
                    if (remainderSize >= (long)16) {
                        remainder = (HeapChunk_001189B0 *)((char *)chunk + required);
                        chunk->size = required | 1;
                        before = chunk->previousFree;
                        after = chunk->nextFree;
                        after->previousFree = before;
                        before->nextFree = after;
                        ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8))->nextFree = ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8))->previousFree = remainder;
                        remainder->nextFree = remainder->previousFree = (HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 1 + 2] - 8);
                        remainder->size = remainderSize | 1;
                        ((HeapChunk_001189B0 *)((char *)remainder + remainderSize))->previousSize = remainderSize;
                        heap_unlock(context);
                        return (char *)chunk + 8;
                    } else if (remainderSize >= 0) {
                        ((HeapChunk_001189B0 *)((char *)chunk + chunkSize))->size |= 1;
                        before = chunk->previousFree;
                        after = chunk->nextFree;
                        after->previousFree = before;
                        before->nextFree = after;
                        heap_unlock(context);
                        return (char *)chunk + 8;
                    }
                }
                bin = (HeapChunk_001189B0 *)((char *)bin + 8);
                if (binIndex < 63) {
                    bin = (HeapChunk_001189B0 *)((char *)bin + 8);
                    ++binIndex;
                }
            } while ((++binIndex & 3) != 0);
            do {
                if ((groupStart & 3) == 0) {
                    ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size &= ~groupBit;
                    break;
                }
                --groupStart;
                smallBin = (HeapChunk_001189B0 *)((char *)smallBin - 8);
            } while (smallBin->nextFree == smallBin);
            if ((groupBit <<= 1) <= ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size && groupBit != 0) {
                while ((groupBit & ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->size) == 0) {
                    binIndex += 4;
                    groupBit <<= 1;
                }
            } else {
                break;
            }
        }
    }

    remainderSize = (((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3) < required
        ? -(long)(required - (((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3))
        : (long)((((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3) - required);
    if ((((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3) < required || remainderSize < (long)16) {
        heap_extend_top(context, required);
        remainderSize = (((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3) < required
            ? -(long)(required - (((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3))
            : (long)((((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3) - required);
        if ((((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size & ~3) < required || remainderSize < (long)16) {
            heap_unlock(context);
            return 0;
        }
    }

    chunk = ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree;
    chunk->size = required | 1;
    ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree = (HeapChunk_001189B0 *)((char *)chunk + required);
    ((HeapChunk_001189B0 *)((char *)&mp_heap_bins[2 * 0 + 2] - 8))->nextFree->size = remainderSize | 1;
    heap_unlock(context);
    return (char *)chunk + 8;
}
/* localdecomp:end malloc_r */
