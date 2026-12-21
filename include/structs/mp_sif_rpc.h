#ifndef STRUCTS_MP_SIF_RPC_H
#define STRUCTS_MP_SIF_RPC_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/sif/rpc.c. */

typedef struct { u8 pad[0x14]; s32 replies; s32 capacity; u8 pad2[8]; s32 nextReply; } ReplyPool_122278;

typedef struct { u8 pad[0x1C]; u8 *clients; s32 clientCount; } ClientPool_1222A8;

typedef struct RpcServer_1224D0 { s32 service; u8 pad[0x34]; struct RpcServer_1224D0 *next; } RpcServer_1224D0;

typedef struct ServerQueue_1224D0 { u8 pad[8]; RpcServer_1224D0 *servers; u8 pad2[8]; struct ServerQueue_1224D0 *nextQueue; } ServerQueue_1224D0;

typedef struct { u8 pad[0x28]; ServerQueue_1224D0 *queues; } RpcRegistry_1224D0;

typedef struct { u8 pad[0x10]; u32 flags; s32 self; s32 serial; } PacketHeader_122258;

#endif
