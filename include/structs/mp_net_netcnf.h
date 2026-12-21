#ifndef STRUCTS_MP_NET_NETCNF_H
#define STRUCTS_MP_NET_NETCNF_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/net/netcnf.c, src/mp_core/net/status.c. */

typedef struct { u8 bytes[0x38]; } NetStatusRecord;

typedef struct { s32 result; u8 pad04[0x0C]; u8 payload[0x100]; NetStatusRecord status; u8 pad148[0x38]; } NetControlReply;

typedef union {
    u8 *buffer;
    s32 result;
    NetControlReply reply;
} NetControlPacket;

#endif
