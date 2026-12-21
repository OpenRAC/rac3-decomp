#ifndef STRUCTS_MP_NET_LADDER_H
#define STRUCTS_MP_NET_LADDER_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/net/ladder.c. */

typedef struct {
    u8 pad0[0x60C];
    u8 pending;
    u8 pad60D[3];
    s32 status;
} LadderStatsSession;

typedef struct {
    s32 values[100];
} LadderStats;

typedef struct {
    u8 pad0[0x18];
    s32 status;
} StatsResponse;

#endif
