#ifndef STRUCTS_MP_NET_REPLY_H
#define STRUCTS_MP_NET_REPLY_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/net/reply.c. */

typedef struct SocketNode {
    u32 command;
    s32 requestId;
    s32 status;
    s32 ready;
    u32 id;
    s32 value;
    u8 pad18[0x18];
    struct SocketNode *next;
} SocketNode;

#endif
