#ifndef STRUCTS_LIBC_TYPES_H
#define STRUCTS_LIBC_TYPES_H

/* Types that several libc files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ void *err;
} AssertReent;

typedef struct Bigint {
    /* 0x00 */ struct Bigint *next;
    /* 0x04 */ s32 k;
    /* 0x08 */ s32 maxwds;
    /* 0x0C */ s32 sign;
    /* 0x10 */ s32 wds;
    /* 0x14 */ u32 x[1];
} Bigint;

typedef struct BigintFreeNode {
    /* 0x00 */ struct BigintFreeNode *next;
    /* 0x04 */ s32 idx;
} BigintFreeNode;

typedef struct {
    /* 0x00 */ u8 pad[0x4C];
    /* 0x4C */ BigintFreeNode **tab;
} BigintFreeReent;

typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ void *cleanup;
} CleanupReent;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s16 flags;
    /* 0x0E */ u8 unk_0E[0x4A];
} FwalkFile;

typedef struct StreamGlue {
    /* 0x00 */ struct StreamGlue *next;
    /* 0x04 */ s32 niobs;
    /* 0x08 */ FwalkFile *iobs;
} StreamGlue;

typedef struct {
    /* 0x000 */ u8 pad0[0x1D8];
    /* 0x1D8 */ StreamGlue glue;
} FwalkReent;

typedef struct LibcBigint {
    /* 0x00 */ struct LibcBigint *next;
    /* 0x04 */ s32 result_k;
    /* 0x08 */ s32 maxwds;
    /* 0x0C */ s32 sign;
    /* 0x10 */ s32 wds;
    /* 0x14 */ u32 x[1];
} LibcBigint;

typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ void *cleanup;
} SmakebufReent;

typedef struct MallocChunk {
    /* 0x00 */ u32 prev_size;
    /* 0x04 */ u32 size;
    /* 0x08 */ struct MallocChunk *fwd;
    /* 0x0C */ struct MallocChunk *bck;
} MallocChunk;

typedef struct {
    /* 0x000 */ u8 pad0[0x1D4];
    /* 0x1D4 */ u32 *freelist;
} SignalTableReent;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 r;
    /* 0x08 */ s32 w;
    /* 0x0C */ u16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 *base;
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 lbfsize;
    /* 0x1C */ void *cookie;
    /* 0x20 */ void *read;
    /* 0x24 */ void *write;
    /* 0x28 */ void *seek;
    /* 0x2C */ void *close;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ u8 ubuf[3];
    /* 0x43 */ u8 nbuf[1];
    /* 0x44 */ u8 unk_44[0x8];
    /* 0x4C */ s32 blksize;
    /* 0x50 */ s32 offset;
    /* 0x54 */ SmakebufReent *data;
} SmakebufFile;

typedef struct {
    /* 0x00 */ s16 st_dev;
    /* 0x02 */ u16 st_ino;
    /* 0x04 */ u32 st_mode;
    /* 0x08 */ u8 rest[0x68];
} SmakebufStat;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 r;
    /* 0x08 */ s32 w;
    /* 0x0C */ s16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 *base;
    /* 0x14 */ s32 size;
    /* 0x18 */ u8 unk_18[0x3C];
    /* 0x54 */ void *data;
} SprintfFile;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 pad10[0x40];
    /* 0x50 */ s32 off;
    /* 0x54 */ void *reent;
} SreadFile;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 r;
    /* 0x08 */ s32 w;
    /* 0x0C */ s16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 *base;
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 lbfsize;
    /* 0x1C */ void *cookie;
    /* 0x20 */ void *read;
    /* 0x24 */ void *write;
    /* 0x28 */ void *seek;
    /* 0x2C */ void *close;
    /* 0x30 */ u8 pad[0x24];
    /* 0x54 */ void *data;
} StdStream;

typedef struct StdioGlue {
    /* 0x00 */ struct StdioGlue *next;
    /* 0x04 */ s32 niobs;
    /* 0x08 */ FwalkFile *iobs;
} StdioGlue;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 pad10[0x44];
    /* 0x54 */ void *reent;
} SwriteFile;

typedef struct {
    /* 0x00 */ u8 *base;
    /* 0x04 */ u32 len;
} WriteIovec;

typedef struct {
    /* 0x00 */ WriteIovec *iov;
    /* 0x04 */ s32 iovcnt;
    /* 0x08 */ s32 resid;
} WriteUio;

struct LibcExitAtexitBlock;

typedef struct {
    /* 0x00 */ u8 *data_start;
    /* 0x04 */ s32 r;
    /* 0x08 */ s32 w;
    /* 0x0C */ s16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 *base;
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 lbfsize;
    /* 0x1C */ void *cookie;
    /* 0x20 */ void *read;
    /* 0x24 */ s32 (*write)(void *, u8 *, s32);
    /* 0x28 */ void *seek;
    /* 0x2C */ void *close;
    /* 0x30 */ u8 pad30[0x24];
    /* 0x54 */ CleanupReent *data;
} FflushFile;

typedef struct LibcExitAtexitBlock {
    /* 0x00 */ struct LibcExitAtexitBlock *next;
    /* 0x04 */ s32 ind;
    /* 0x08 */ void (*fns[32])(void);
} LibcExitAtexitBlock;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 r;
    /* 0x08 */ s32 w;
    /* 0x0C */ s16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 *base;
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 lbfsize;
    /* 0x1C */ void *cookie;
    /* 0x20 */ void *read;
    /* 0x24 */ s32 (*write)(void *, u8 *, s32);
} SfvwriteFile;

struct LibcSprintMallocChunk;

typedef struct LibcSprintMallocChunk {
    /* 0x00 */ u32 prev_size;
    /* 0x04 */ u32 size;
    /* 0x08 */ struct LibcSprintMallocChunk *fd;
    /* 0x0C */ struct LibcSprintMallocChunk *bk;
} LibcSprintMallocChunk;

#endif
