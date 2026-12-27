#ifndef STRUCTS_KERNEL_TYPES_H
#define STRUCTS_KERNEL_TYPES_H

/* Types that several kernel files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 count;
    /* 0x08 */ u8 *rd;
    /* 0x0C */ u8 *wr;
    /* 0x10 */ u8 buf[1];
} ByteRing;

typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 fc;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ void *unk_14;
} FsCallSemaParams;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 fc;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} FsLockSemaParams;

typedef struct {
    /* 0x00 */ u32 d4madr;
    /* 0x04 */ u32 d4tadr;
    /* 0x08 */ u32 d4qwc;
    /* 0x0C */ u32 d4chcr;
    /* 0x10 */ u32 d3madr;
    /* 0x14 */ u32 d3qwc;
    /* 0x18 */ u32 d3chcr;
    /* 0x1C */ u32 ipubp;
} IpuSavedState;

typedef struct LinkedCounterTimes {
    /* 0x00 */ struct LinkedCounterTimes *next;
    /* 0x04 */ struct LinkedCounterTimes *prev;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ unsigned long unk_10;
    /* 0x18 */ unsigned long unk_18;
    /* 0x20 */ unsigned long unk_20;
} LinkedCounterTimes;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
} MpegArena;

typedef struct {
    /* 0x000 */ u8 pad0[0xEC];
    /* 0x0EC */ u32 unk_EC;
    /* 0x0F0 */ u8 unk_F0[4];
    /* 0x0F4 */ int unk_F4;
    /* 0x0F8 */ int unk_F8;
    /* 0x0FC */ u8 unk_FC[0x88];
    /* 0x184 */ int unk_184;
} MpegDestination;

typedef struct {
    /* 0x000 */ u8 pad0[0x108];
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ u8 unk_10C[0x54];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 unk_164[0x20];
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ u8 unk_188[0x40];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x8];
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ u8 pad1D8[0x0];
    /* 0x1D8 */ s32 unk_1D8;
    /* 0x1DC */ u8 unk_1DC[0x8];
    /* 0x1E4 */ s32 unk_1E4;
    /* 0x1E8 */ u8 pad1E8[0x0];
    /* 0x1E8 */ s32 unk_1E8;
    /* 0x1EC */ u8 unk_1EC[0x8];
    /* 0x1F4 */ s32 unk_1F4;
} MpegDisplayOrder;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
    /* 0x0C */ int unk_0C;
    /* 0x10 */ int unk_10;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ int unk_28;
    /* 0x2C */ int unk_2C;
    /* 0x30 */ int unk_30;
    /* 0x34 */ int unk_34;
    /* 0x38 */ int unk_38;
    /* 0x3C */ int unk_3C;
    /* 0x40 */ int unk_40;
    /* 0x44 */ int unk_44;
    /* 0x48 */ int unk_48;
    /* 0x4C */ int unk_4C;
    /* 0x50 */ int unk_50;
    /* 0x54 */ int unk_54;
    /* 0x58 */ int unk_58;
    /* 0x5C */ int unk_5C;
    /* 0x60 */ int unk_60;
} MpegField;

typedef struct {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ int unk_04;
    /* 0x008 */ int unk_08;
    /* 0x00C */ u8 unk_0C[0xB4];
    /* 0x0C0 */ int unk_C0;
    /* 0x0C4 */ u8 unk_C4[0x64];
    /* 0x128 */ int unk_128;
    /* 0x12C */ u8 unk_12C[0x4];
    /* 0x130 */ int unk_130;
    /* 0x134 */ u8 unk_134[0x50];
    /* 0x184 */ int unk_184;
    /* 0x188 */ u8 unk_188[0x44];
    /* 0x1CC */ int unk_1CC;
    /* 0x1D0 */ u8 unk_1D0[0xC];
    /* 0x1DC */ MpegField *unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0xC];
    /* 0x1EC */ MpegField *unk_1EC;
} MpegFlushState;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ int unk_08;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ MpegFlushState *unk_40;
} MpegFlushHandle;

typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ u8 *unk_40;
} MpegSuspendHandle;

typedef struct {
    /* 0x00 */ s32 attr;
    /* 0x04 */ s32 option;
    /* 0x08 */ s32 init_count;
    /* 0x0C */ s32 max_count;
    /* 0x10 */ s32 numWaitThreads;
    /* 0x14 */ void *name;
} SemaCreateParams;

typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 fc;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 f1c;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 f2c;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ void *unk_34;
} SemaParamPair;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ void *paddr;
    /* 0x18 */ s32 rpc_id;
    /* 0x1C */ void *client;
    /* 0x20 */ s32 rno;
} SifBindPacket;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ void *paddr;
    /* 0x18 */ s32 rpc_id;
    /* 0x1C */ void *client;
    /* 0x20 */ s32 fno;
    /* 0x24 */ s32 ssize;
    /* 0x28 */ s32 recv;
    /* 0x2C */ s32 rsize;
    /* 0x30 */ s32 rmode;
    /* 0x34 */ s32 server;
} SifCallPacket;

typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    /* 0x08 */ void *dest;
    /* 0x0C */ s32 cid;
    /* 0x10 */ u32 opt;
} SifCmdHeader;

typedef struct {
    /* 0x00 */ void *src;
    /* 0x04 */ u32 dest;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 attr;
} SifResetDmaTransfer;

typedef struct {
    /* 0x00 */ void *pkt;
    /* 0x04 */ s32 rpc_id;
    /* 0x08 */ s32 sema;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 buff;
    /* 0x18 */ s32 gp;
    /* 0x1C */ void *end_func;
    /* 0x20 */ void *end_param;
    /* 0x24 */ s32 server;
} SifRpcClient;

typedef struct SifRpcServer {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad[0x34];
    /* 0x38 */ struct SifRpcServer *unk_38;
} SifRpcServer;

typedef struct SifRpcQueue {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ SifRpcServer *unk_08;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ struct SifRpcQueue *unk_14;
} SifRpcQueue;

struct TimerCounterPool;

typedef struct {
    /* 0x00 */ u32 size;
    /* 0x04 */ u32 addr;
} IpuInputTransfer;

typedef struct {
    /* 0x00 */ u64 unk_00;
    /* 0x08 */ int handler_id;
    /* 0x0C */ int unk_0C;
    /* 0x10 */ int unk_10;
    /* 0x14 */ struct TimerCounterPool *free;
} RemoveTimerAlarmTimerSystemState;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ s32 unk_20;
} SceReadView;

typedef struct {
    /* 0x00 */ s8 d[12];
} SndCommitRingEntryScfMonthDays;

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ s32 unk_24;
} FsCallSemaWaitView;

#endif
