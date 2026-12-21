#ifndef STRUCTS_MP_HEAP_H
#define STRUCTS_MP_HEAP_H

#include "common.h"

/* The ten-word heap summary returned by the multiplayer runtime. */
typedef struct {
    s32 arena;
    s32 freeBlocks;
    s32 smallBlocks;
    s32 mappedBlocks;
    s32 mappedBytes;
    s32 maxAllocated;
    s32 smallFree;
    s32 allocated;
    s32 freeBytes;
    s32 releasable;
} HeapInfo;

/* Free list links used by free_r and heap_extend_top. */
typedef struct HeapChunk_001189B0 {
    u32 previousSize;
    u32 size;
    struct HeapChunk_001189B0 *nextFree;
    struct HeapChunk_001189B0 *previousFree;
} HeapChunk_001189B0;

#endif
