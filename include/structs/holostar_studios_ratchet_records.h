#ifndef STRUCTS_HOLOSTAR_STUDIOS_RATCHET_RECORDS_H
#define STRUCTS_HOLOSTAR_STUDIOS_RATCHET_RECORDS_H

#include "common.h"
#include "vu0.h"

/* Used by aim_target_find_holostar. */
struct AimTargetFindHolostarList {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by gun_aim_target_holostar. */
struct GunAimTargetHolostarPassedBlockers {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

#endif
