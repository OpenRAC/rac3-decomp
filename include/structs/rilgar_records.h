#ifndef STRUCTS_RILGAR_RECORDS_H
#define STRUCTS_RILGAR_RECORDS_H

#include "common.h"
#include "vu0.h"

/* Used by aim_assist_pick_target_rilgar. */
struct AimAssistPickTargetRilgarPassedBlockers {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by rilgar_aim_assist_find_target. */
struct RilgarAimAssistFindTargetList {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

#endif
