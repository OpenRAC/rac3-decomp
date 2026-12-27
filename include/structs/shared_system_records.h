#ifndef STRUCTS_SHARED_SYSTEM_RECORDS_H
#define STRUCTS_SHARED_SYSTEM_RECORDS_H

/* Records that the shared system code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by droid_spawner_find_free_slot. */
struct DroidSpawnerFindRecord {
    /* 0x00 */ u8 bsphere[0x1c];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 state[0x11];
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u8 draw_dist[0x78];
    /* 0xAA */ s16 oclass;
};

/* Used by net_msg_header. */
struct NetMsgHeaderBody {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 second;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 class_id;
};

/* Used by pad_history_clear. */
struct PadHistoryClearHistory {
    /* 0x000 */ u8 unk_00[0x18e];
    /* 0x18E */ s16 unk_18E;
    /* 0x190 */ s32 unk_190;
};

#endif
