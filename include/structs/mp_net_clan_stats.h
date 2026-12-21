#ifndef STRUCTS_MP_NET_CLAN_STATS_H
#define STRUCTS_MP_NET_CLAN_STATS_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/net/clan_stats.c. */

typedef struct {
    u8 pad0[0x620];
    u8 pending;
    u8 pad621[3];
    s32 status;
} ClanStatsSession;

#endif
