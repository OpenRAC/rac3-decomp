#ifndef STRUCTS_MP_SIF_RPC_H
#define STRUCTS_MP_SIF_RPC_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/sif/rpc.c. */

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 replies;
    /* 0x18 */ s32 capacity;
    /* 0x1C */ u8 pad2[8];
    /* 0x24 */ s32 nextReply;
} ReplyPool_122278;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ u8 *clients;
    /* 0x20 */ s32 clientCount;
} ClientPool_1222A8;

typedef struct RpcServer_1224D0 {
    /* 0x00 */ s32 service;
    /* 0x04 */ u8 pad[0x34];
    /* 0x38 */ struct RpcServer_1224D0 *next;
} RpcServer_1224D0;

typedef struct ServerQueue_1224D0 {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ RpcServer_1224D0 *servers;
    /* 0x0C */ u8 pad2[8];
    /* 0x14 */ struct ServerQueue_1224D0 *nextQueue;
} ServerQueue_1224D0;

typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ ServerQueue_1224D0 *queues;
} RpcRegistry_1224D0;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u32 flags;
    /* 0x14 */ s32 self;
    /* 0x18 */ s32 serial;
} PacketHeader_122258;

#endif
