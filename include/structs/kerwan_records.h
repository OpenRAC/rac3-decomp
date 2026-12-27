#ifndef STRUCTS_KERWAN_RECORDS_H
#define STRUCTS_KERWAN_RECORDS_H

/* Records that the kerwan code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by attached_moby_update. */
struct AttachedMobyParent {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x20];
    /* 0xF0 */ f32 angle;
    /* 0xF4 */ f32 angle2;
    /* 0xF8 */ f32 angle3;
};

/* Used by kerwan_boss_lead_target. */
struct KerwanBossLeadNodeVars {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s32 path_index;
    /* 0x7C */ u8 unk_7C[8];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 position;
    /* 0x8C */ f32 side_offset;
};

/* Used by kerwan_boss_shot_spawn. */
struct KerwanBossShotOwner {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0x80];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by kerwan_boss_upkeep. */
struct KerwanBossUpkeepRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ struct Moby *moby;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x90];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by kerwan_cinematic_arc_set. */
struct KerwanCinematicArcRecord {
    /* 0x00 */ vu0_v4 curve;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by kerwan_cinematic_arcs_init. */
struct KerwanCinematicArcsArc {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x80];
    /* 0xB0 */ u8 unk_B0[0x10];
};

/* Used by kerwan_breakable_parts_update. */
struct KerwanBreakablePartsVars {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0x30];
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u8 unk_38[0x8];
    /* 0x40 */ u16 unk_40;
};

/* Used by kerwan_energy_ball_update. */
struct KerwanEnergyBallRatchet {
    /* 0x0000 */ u8 unk_00[0x88];
    /* 0x0088 */ f32 unk_88;
    /* 0x008C */ u8 unk_8C[0x2534];
    /* 0x25C0 */ s32 unk_25C0;
};

/* Used by laser_l16_beam_trace. */
struct LaserL16BeamTraceB68 {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *unk_12C;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 unk_13C;
};

#endif
