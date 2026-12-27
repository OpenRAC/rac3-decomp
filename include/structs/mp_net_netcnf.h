#ifndef STRUCTS_MP_NET_NETCNF_H
#define STRUCTS_MP_NET_NETCNF_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/net/netcnf.c, src/mp_core/net/status.c. */

typedef struct {
    /* 0x00 */ u8 bytes[0x38];
} NetStatusRecord;

typedef struct {
    /* 0x000 */ s32 result;
    /* 0x004 */ u8 pad04[0x0C];
    /* 0x010 */ u8 payload[0x100];
    /* 0x110 */ NetStatusRecord status;
    /* 0x148 */ u8 pad148[0x38];
} NetControlReply;

typedef union {
    u8 *buffer;
    s32 result;
    NetControlReply reply;
} NetControlPacket;

#endif
