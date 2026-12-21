#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *realloc_r(void *, void *, u32);
/* --- end of declarations from other files --- */

typedef struct HeapChunk_11F240 {
    u32 previousSize;
    u32 size;
    struct HeapChunk_11F240 *nextFree;
    struct HeapChunk_11F240 *previousFree;
} HeapChunk_11F240;
extern HeapChunk_11F240 *mp_heap_bins[];
extern void *malloc_r(void *, u32);
extern void free_r();
extern void heap_lock();
extern void heap_unlock();
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start realloc_r */
/* realloc_r: Resize memory in context, preserving its contents. Try adjacent free chunks
 * before allocating and copying. Return the resized payload or null on failure. */
void *realloc_r(void *context, void *memory, u32 bytes)
{
    u32 required;
    HeapChunk_11F240 *oldChunk;
    u32 oldSize;
    HeapChunk_11F240 *chunk;
    u32 size;
    void *replacement;
    HeapChunk_11F240 *next;
    u32 nextSize;
    HeapChunk_11F240 *previous;
    u32 previousSize;
    HeapChunk_11F240 *tail;
    u32 tailSize;
    HeapChunk_11F240 *before;
    HeapChunk_11F240 *after;

    if (memory == 0) {
        return malloc_r(context, bytes);
    }

    heap_lock(context);

    chunk = oldChunk = (HeapChunk_11F240 *)((char *)memory - 8);
    size = oldSize = oldChunk->size & ~3;

    required = (bytes + 4 + 15 < 16 + 15) ? 16 : (bytes + 4 + 15) & ~15;

    if ((long)oldSize < (long)required) {
        next = (HeapChunk_11F240 *)((char *)oldChunk + oldSize);
        if (next == ((HeapChunk_11F240 *)((char *)&mp_heap_bins[2] - 8))->nextFree || !(((HeapChunk_11F240 *)((char *)next + (next->size & ~1)))->size & 1)) {
            nextSize = next->size & ~3;
            if (next == ((HeapChunk_11F240 *)((char *)&mp_heap_bins[2] - 8))->nextFree) {
                if ((long)(nextSize + size) >= (long)(required + 16)) {
                    size += nextSize;
                    ((HeapChunk_11F240 *)((char *)&mp_heap_bins[2] - 8))->nextFree = (HeapChunk_11F240 *)((char *)oldChunk + required);
                    ((HeapChunk_11F240 *)((char *)&mp_heap_bins[2] - 8))->nextFree->size = (size - required) | 1;
                    oldChunk->size = (oldChunk->size & 1) | required;
                    heap_unlock(context);
                    return (char *)oldChunk + 8;
                }
            } else if ((long)(nextSize + size) >= (long)required) {
                before = next->previousFree;
                after = next->nextFree;
                after->previousFree = before;
                before->nextFree = after;
                size += nextSize;
                goto split;
            }
        } else {
            next = 0;
            nextSize = 0;
        }

        if (!(oldChunk->size & 1)) {
            previous = (HeapChunk_11F240 *)((char *)oldChunk - oldChunk->previousSize);
            previousSize = previous->size & ~3;

            if (next != 0) {
                if (next == ((HeapChunk_11F240 *)((char *)&mp_heap_bins[2] - 8))->nextFree) {
                    if ((long)(nextSize + previousSize + size) >= (long)(required + 16)) {
                        before = previous->previousFree;
                        after = previous->nextFree;
                        after->previousFree = before;
                        before->nextFree = after;
                        chunk = previous;
                        size += previousSize + nextSize;
                        replacement = (char *)chunk + 8;
                        do {
                            u32 copyBytes = (oldSize - 4);
                            if (copyBytes <= 9 * sizeof(copyBytes)) {
                                u32 *source = (u32 *)(memory);
                                u32 *destination = (u32 *)(replacement);
                                if (copyBytes >= 5 * sizeof(copyBytes)) {
                                    *destination++ = *source++;
                                    *destination++ = *source++;
                                    if (copyBytes >= 7 * sizeof(copyBytes)) {
                                        *destination++ = *source++;
                                        *destination++ = *source++;
                                        if (copyBytes >= 9 * sizeof(copyBytes)) {
                                            *destination++ = *source++;
                                            *destination++ = *source++;
                                        }
                                    }
                                }
                                *destination++ = *source++;
                                *destination++ = *source++;
                                *destination = *source;
                            } else
                                func_0011D380(replacement, memory, copyBytes);
                        } while (0);
                        ((HeapChunk_11F240 *)((char *)&mp_heap_bins[2] - 8))->nextFree = (HeapChunk_11F240 *)((char *)chunk + required);
                        ((HeapChunk_11F240 *)((char *)&mp_heap_bins[2] - 8))->nextFree->size = (size - required) | 1;
                        chunk->size = (chunk->size & 1) | required;
                        heap_unlock(context);
                        return replacement;
                    }
                } else if ((long)(nextSize + previousSize + size) >= (long)required) {
                    before = next->previousFree;
                    after = next->nextFree;
                    after->previousFree = before;
                    before->nextFree = after;
                    before = previous->previousFree;
                    after = previous->nextFree;
                    after->previousFree = before;
                    before->nextFree = after;
                    chunk = previous;
                    size += nextSize + previousSize;
                    replacement = (char *)chunk + 8;
                    do {
                        u32 copyBytes = (oldSize - 4);
                        if (copyBytes <= 9 * sizeof(copyBytes)) {
                            u32 *source = (u32 *)(memory);
                            u32 *destination = (u32 *)(replacement);
                            if (copyBytes >= 5 * sizeof(copyBytes)) {
                                *destination++ = *source++;
                                *destination++ = *source++;
                                if (copyBytes >= 7 * sizeof(copyBytes)) {
                                    *destination++ = *source++;
                                    *destination++ = *source++;
                                    if (copyBytes >= 9 * sizeof(copyBytes)) {
                                        *destination++ = *source++;
                                        *destination++ = *source++;
                                    }
                                }
                            }
                            *destination++ = *source++;
                            *destination++ = *source++;
                            *destination = *source;
                        } else
                            func_0011D380(replacement, memory, copyBytes);
                    } while (0);
                    goto split;
                }
            }

            if (previous != 0 && (long)(previousSize + size) >= (long)required) {
                before = previous->previousFree;
                after = previous->nextFree;
                after->previousFree = before;
                before->nextFree = after;
                chunk = previous;
                size += previousSize;
                replacement = (char *)chunk + 8;
                do {
                    u32 copyBytes = (oldSize - 4);
                    if (copyBytes <= 9 * sizeof(copyBytes)) {
                        u32 *source = (u32 *)(memory);
                        u32 *destination = (u32 *)(replacement);
                        if (copyBytes >= 5 * sizeof(copyBytes)) {
                            *destination++ = *source++;
                            *destination++ = *source++;
                            if (copyBytes >= 7 * sizeof(copyBytes)) {
                                *destination++ = *source++;
                                *destination++ = *source++;
                                if (copyBytes >= 9 * sizeof(copyBytes)) {
                                    *destination++ = *source++;
                                    *destination++ = *source++;
                                }
                            }
                        }
                        *destination++ = *source++;
                        *destination++ = *source++;
                        *destination = *source;
                    } else
                        func_0011D380(replacement, memory, copyBytes);
                } while (0);
                goto split;
            }
        }

        replacement = malloc_r(context, bytes);

        if (replacement == 0) {
            heap_unlock(context);
            return 0;
        }

        if ((chunk = (HeapChunk_11F240 *)((char *)replacement - 8)) == (HeapChunk_11F240 *)((char *)oldChunk + (oldChunk->size & ~1))) {
            size += chunk->size & ~3;
            chunk = oldChunk;
            goto split;
        }

        do {
            u32 copyBytes = (oldSize - 4);
            if (copyBytes <= 9 * sizeof(copyBytes)) {
                u32 *source = (u32 *)(memory);
                u32 *destination = (u32 *)(replacement);
                if (copyBytes >= 5 * sizeof(copyBytes)) {
                    *destination++ = *source++;
                    *destination++ = *source++;
                    if (copyBytes >= 7 * sizeof(copyBytes)) {
                        *destination++ = *source++;
                        *destination++ = *source++;
                        if (copyBytes >= 9 * sizeof(copyBytes)) {
                            *destination++ = *source++;
                            *destination++ = *source++;
                        }
                    }
                }
                *destination++ = *source++;
                *destination++ = *source++;
                *destination = *source;
            } else
                func_0011D380(replacement, memory, copyBytes);
        } while (0);
        free_r(context, memory);
        heap_unlock(context);
        return replacement;
    }

split:
    tailSize = (long)(size - required);

    /* Only split off a tail large enough to hold a free chunk. */
    if (tailSize >= (long)16) {
        tail = (HeapChunk_11F240 *)((char *)chunk + required);
        chunk->size = (chunk->size & 1) | required;
        tail->size = tailSize | 1;
        ((HeapChunk_11F240 *)((char *)tail + tailSize))->size |= 1;
        free_r(context, (char *)tail + 8);
    } else {
        chunk->size = (chunk->size & 1) | size;
        ((HeapChunk_11F240 *)((char *)chunk + size))->size |= 1;
    }

    heap_unlock(context);
    return (char *)chunk + 8;
}
/* localdecomp:end realloc_r */
