#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0011C468(void *, u32, u32);
/* --- end of declarations from other files --- */

typedef struct HeapChunk {
    u32 prevSize;
    u32 size;
} HeapChunk;
extern void *func_0011CAB0(void *, u32);
extern void func_0011D5F8(void *);

extern void func_0011B108(void *, void *);
extern void func_0011D678(void *);

/* localdecomp:start func_0011C468 */
void *func_0011C468(void *heap, u32 alignment, u32 bytes) {
    extern u64 func_00130D30(u64, u64);
    void *mem;
    HeapChunk *chunk;
    u32 needed;
    u32 actual;
    s64 extra;

    if (alignment <= 16U) {
        return func_0011CAB0(heap, bytes);
    }
    if (alignment < 16U)
        alignment = 16U;
    needed = bytes + 19U < 31U ? 16U : (bytes + 19U) & ~15U;
    mem = func_0011CAB0(heap, needed + alignment + 16U);
    if (!mem) {
        return 0;
    }
    func_0011D5F8(heap);
    chunk = (HeapChunk *)((u8 *)mem - 8);
    if (func_00130D30((u64)mem, alignment)) {
        HeapChunk *aligned;
        HeapChunk *next;
        u32 remaining;
        u32 lead;

        remaining = chunk->size & ~3U;
        aligned = (HeapChunk *)((u8 *)(((u32)mem + alignment - 1U) & (0U - alignment)) - 8);
        aligned = (HeapChunk *)((u8 *)aligned + ((u8 *)aligned - (u8 *)chunk < 16) * alignment);
        lead = (u8 *)aligned - (u8 *)chunk;
        remaining -= lead;
        aligned->size = remaining | 1U;
        next = (HeapChunk *)((u8 *)aligned + remaining);
        next->size |= 1U;
        chunk->size = (chunk->size & 1U) | lead;
        func_0011B108(heap, mem);
        chunk = aligned;
    }
    actual = chunk->size & ~3U;
    extra = actual < needed ? -(s64)(needed - actual) : (s64)(actual - needed);
    if (extra >= 16) {
        HeapChunk *tail;

        tail = (HeapChunk *)((u8 *)chunk + needed);
        tail->size = extra | 1;
        chunk->size = (chunk->size & 1U) | needed;
        func_0011B108(heap, (u8 *)tail + 8);
    }
    func_0011D678(heap);
    return (u8 *)chunk + 8;
}
/* localdecomp:end func_0011C468 */
