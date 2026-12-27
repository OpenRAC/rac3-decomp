#ifndef STRUCTS_MP_LIBC_FORMAT_H
#define STRUCTS_MP_LIBC_FORMAT_H

#include "common.h"

/* PAL mp_core declarations shared by src/mp_core/libc/vfprintf.c, src/mp_core/libc/vfiprintf.c. */

typedef struct {
    u8 *base;
    u32 length;
} OutputVector_118E78;

typedef struct {
    OutputVector_118E78 *vectors;
    s32 vectorCount;
    s32 remaining;
} OutputBatch_118E78;

typedef struct {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 descriptor;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    void *cookie;
    void *read;
    s32 (*write)(void *, u8 *, s32);
} OutputStream_118E78;

typedef struct StreamContext_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} StreamContext_00118720;

typedef struct {
    /* 0x00 */ u8 *current;
    /* 0x04 */ s32 available;
    /* 0x08 */ s32 writeSpace;
    /* 0x0C */ s16 flags;
    /* 0x0E */ s16 descriptor;
    /* 0x10 */ u8 *buffer;
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 lineSize;
    /* 0x1C */ void *cookie;
    /* 0x20 */ void *read;
    /* 0x24 */ void *write;
    /* 0x28 */ void *seek;
    /* 0x2C */ void *close;
    /* 0x30 */ u8 pad[0x24];
    /* 0x54 */ void *context;
} FormatFile_118838;

typedef struct FormatBuffer_0011CDC0 {
    u8 *start;
    int capacity;
} FormatBuffer_0011CDC0;

typedef struct FormatStream_0011CDC0 {
    u8 *cursor;
    int unread;
    int space;
    short mode;
    short descriptor;
    FormatBuffer_0011CDC0 buffer;
    int lineLimit;
    void *userData;
    int (*readFn)();
    int (*writeFn)();
    int (*seekFn)();
    int (*closeFn)();
    FormatBuffer_0011CDC0 pushback;
    u8 *savedPosition;
    int savedCount;
    u8 pushbackBytes[3];
    u8 singleByte[1];
    FormatBuffer_0011CDC0 lineBuffer;
    int blockSize;
    int position;
    StreamContext_00118720 *context;
} FormatStream_0011CDC0;

#endif
