#ifndef STRUCTS_MP_SIF_TYPES_H
#define STRUCTS_MP_SIF_TYPES_H

/* Types that several mp sif files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ char bytes[0xFC];
} ModuleArgumentBlock;

typedef struct {
    /* 0x00 */ void *packet;
    /* 0x04 */ s32 serial;
    /* 0x08 */ s32 semaphore;
    /* 0x0C */ u8 pad[0x8];
    /* 0x14 */ s32 buffer;
    /* 0x18 */ s32 globalPointer;
    /* 0x1C */ void *callback;
    /* 0x20 */ void *argument;
    /* 0x24 */ s32 server;
} RpcClient;

#endif
