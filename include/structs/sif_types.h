#ifndef STRUCTS_SIF_TYPES_H
#define STRUCTS_SIF_TYPES_H

/* Types that several sif files use. */

#include "common.h"
#include "structs/kernel_types.h"

typedef struct {
    /* 0x00 */ char b[0xFC];
} ModuleArgsBlock;

typedef struct {
    /* 0x00 */ u8 b[4];
} ModuleLoaderVersion;

typedef struct {
    /* 0x00 */ u8 data[0x58];
    /* 0x58 */ s32 frame;
    /* 0x5C */ u8 pad5C[0x4];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[0x1C];
} PadDmaData;

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ volatile int unk_04;
    /* 0x08 */ u8 *unk_08;
} Ring;

typedef struct {
    /* 0x00 */ u8 pad[0x8];
    /* 0x08 */ s32 unk_08;
} SifAddrCmdData;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 unk_10;
} SifChangeAddrPacket;

typedef struct {
    /* 0x00 */ void (*sif_cmd_change)(void *, void *);
    /* 0x04 */ void *arg;
    /* 0x08 */ s32 pad;
} SifCmdHandler;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
} SifCmdHandlerEntry;

typedef struct {
    /* 0x00 */ u32 src;
    /* 0x04 */ u32 dest;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 attr;
} SifDmaTransfer;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ s32 unk_20;
} SifRpcClientTableView;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ s32 unk_24;
} SifRpcData;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} SifSetSregPacket;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 *unk_1C;
} SifSregCmdData;

typedef struct {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 remote_address;
    /* 0x0C */ void *table;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 table2;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 *unk_1C;
} FsNewIobSifCmdData;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *unk_10;
} FsNewIobSifCmdInitPacket;

typedef struct {
    /* 0x000 */ s32 port;
    /* 0x004 */ s32 slot;
    /* 0x008 */ s32 mode;
    /* 0x00C */ u8 unk_0C[0x8];
    /* 0x014 */ char name[0x400];
} PadSifCommandHandlerMcNameRequest;

typedef struct {
    /* 0x00 */ s32 res;
    /* 0x04 */ s32 flags;
} SceOpenView;

typedef struct {
    /* 0x00 */ void *pkt;
    /* 0x04 */ s32 rpc_id;
    /* 0x08 */ s32 sema;
    /* 0x0C */ u8 pad[0x8];
    /* 0x14 */ s32 buff;
    /* 0x18 */ s32 gp;
    /* 0x1C */ void *end_func;
    /* 0x20 */ void *end_param;
    /* 0x24 */ s32 server;
} SifCallRpcView;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 max;
    /* 0x08 */ s32 init;
    /* 0x0C */ s32 wait;
    /* 0x10 */ u32 attr;
    /* 0x14 */ void *option;
} SceSifLoadModuleBufferView;

#endif
