#ifndef STRUCTS_ARIDIA_RECORDS_H
#define STRUCTS_ARIDIA_RECORDS_H

#include "common.h"
#include "vu0.h"

/* Used by aim_l18_cone_target_search. */
struct AimL18ConeTargetSearchSeeThrough {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by aridia_aim_assist_find_target. */
struct AridiaAimAssistFindTargetList {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

#endif
