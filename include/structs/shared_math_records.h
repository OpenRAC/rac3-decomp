#ifndef STRUCTS_SHARED_MATH_RECORDS_H
#define STRUCTS_SHARED_MATH_RECORDS_H

/* Records that the shared math code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by func_L39_00524380. */
struct SpawnRandomTaperedRecord {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 unk_68[0xc];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C[8];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 unk_88[0xc];
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
};

/* Used by func_L39_00524380. */
struct SpawnRandomTaperedRecord2 {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20[0x4f0];
    /* 0x510 */ s32 unk_510;
    /* 0x514 */ s32 unk_514;
    /* 0x518 */ s32 unk_518;
    /* 0x51C */ s32 unk_51C;
};

/* Used by lava_splats_update. */
struct LavaSplatsRecord {
    /* 0x000 */ u8 unk_00[0x510];
    /* 0x510 */ f32 unk_510;
    /* 0x514 */ s32 unk_514;
    /* 0x518 */ s32 unk_518;
    /* 0x51C */ u8 unk_51C[4];
    /* 0x520 */ s32 timer;
};

/* Used by math_fill_blend_weights. */
struct MathFillBlendWeightsOut {
    /* 0x00 */ f32 factor;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
};

/* Used by squad_promote_next_leader and unit_take_damage_common. */
struct SquadPromoteNextLeaderVars2 {
    /* 0x000 */ u8 unk_00[0x2c];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x234];
    /* 0x264 */ s32 unk_264;
};

#endif
