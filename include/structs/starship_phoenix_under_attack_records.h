#ifndef STRUCTS_STARSHIP_PHOENIX_UNDER_ATTACK_RECORDS_H
#define STRUCTS_STARSHIP_PHOENIX_UNDER_ATTACK_RECORDS_H

#include "common.h"
#include "vu0.h"

/* Used by laser_l06_beam_trace. */
struct LaserL06BeamTraceRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ s16 unk_1C;
};

#endif
