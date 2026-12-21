#ifndef STRUCTS_MP_NET_REPORT_H
#define STRUCTS_MP_NET_REPORT_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/net/report.c. */

typedef struct {
    char key[20];
    s32 world;
    s32 players;
    char name[0x40];
    u8 stats[0x100];
    s32 options[8];
    s32 status;
} WorldReport;

typedef struct {
    u8 pad0[0x47C];
    u8 reportPlayer;
    u8 pad47D[3];
    s32 playerTime;
    u8 reportWorld;
    u8 pad485[3];
    s32 worldTime;
    WorldReport report;
} ReportSession;

#endif
