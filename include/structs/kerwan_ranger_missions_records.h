#ifndef STRUCTS_KERWAN_RANGER_MISSIONS_RECORDS_H
#define STRUCTS_KERWAN_RANGER_MISSIONS_RECORDS_H

#include "common.h"
#include "vu0.h"

/* Used by aim_cone_target_search_l26. */
struct AimConeTargetSearchL26List {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by aim_cone_target_search_l26. */
struct AimConeTargetSearchL26Skipped {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

#endif
