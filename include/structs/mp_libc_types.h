#ifndef STRUCTS_MP_LIBC_TYPES_H
#define STRUCTS_MP_LIBC_TYPES_H

/* Types that several mp libc files use. */

#include "common.h"
#include "structs/mp_libc_format.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ void *cleanup;
} StdioCleanupContext;

struct AtexitBlock;

typedef struct AtexitBlock {
    /* 0x00 */ struct AtexitBlock *next;
    /* 0x04 */ s32 count;
    /* 0x08 */ void (*handlers[32])(void);
} AtexitBlock;

typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ void *cleanup;
} StdioCleanupReent;

typedef struct {
    /* 0x00 */ u8 *current;
    /* 0x04 */ s32 available;
    /* 0x08 */ s32 writeSpace;
    /* 0x0C */ u16 flags;
    /* 0x0E */ s16 descriptor;
    /* 0x10 */ u8 *buffer;
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 lineSize;
    /* 0x1C */ void *cookie;
    /* 0x20 */ void *read;
    /* 0x24 */ void *write;
    /* 0x28 */ void *seek;
    /* 0x2C */ void *close;
    /* 0x30 */ u8 pad30[0x40 - 0x30];
    /* 0x40 */ u8 ungetStorage[3];
    /* 0x43 */ u8 singleByte[1];
    /* 0x44 */ u8 pad44[0x4C - 0x44];
    /* 0x4C */ s32 blockSize;
    /* 0x50 */ s32 offset;
    /* 0x54 */ StdioCleanupReent *context;
} BufferFile;

typedef union {
    double value;
    struct {
        u32 low;
        u32 high;
    } parts;
} DoubleBits;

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
    /* 0x24 */ s32 (*write)(void *, u8 *, s32);
    /* 0x28 */ void *seek;
    /* 0x2C */ void *close;
    /* 0x30 */ u8 pad30[0x24];
    /* 0x54 */ StdioCleanupContext *context;
} FlushStreamFile;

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
} OutputStream;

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
    /* 0x24 */ s32 (*write)(void *, u8 *, s32);
} StdioWriteFile;

typedef struct {
    /* 0x00 */ u8 *current;
    /* 0x04 */ s32 available;
    /* 0x08 */ s32 writeSpace;
    /* 0x0C */ s16 flags;
    /* 0x0E */ s16 descriptor;
    /* 0x10 */ u8 *buffer;
    /* 0x14 */ s32 size;
    /* 0x18 */ u8 pad18[0x54 - 0x18];
    /* 0x54 */ void *context;
} StringOutputStream;

#endif
